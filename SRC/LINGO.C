/* LINGO.C: Lingo 1.00 for The Major BBS 6.25 and Worldgroup 1.01/2.0, by WilderLand Software.
 *
 * Rebuilt from WLDLINGO.DLL. The names and comments are ours. Remarks that start with "Original:" mark
 * behaviour that looks like a mistake and is kept as it is. */
#include "gcomm.h"
#include "majorbbs.h"
#include "wldlingo.h"
#include "ligame.h"

void EXPORT init__ling(void);
int lingo_input(void);
void lingo_hangup(void);
void save_high_scores(void);
void delete_player(char *userid);
void lingo_shutdown(void);

struct module lingo_module = { /* BBS lifecycle and input callbacks. */
     "",                           /* the name comes from WLDLINGO.MDF         */
     NULL,
     lingo_input,
     NULL,
     NULL,
     NULL,
     lingo_hangup,
     save_high_scores,
     delete_player,
     lingo_shutdown
};

int word_start[WORDS_PER_LINE] = {0, 6, 12, 18, 24, 30, 36}; /* Byte offsets of the five-letter words in a comma-separated line. */

FILE *messages; /* Lingo message catalog. */
FILE *word_list; /* Plain-text dictionary used to populate the word database. */
int module_number; /* BBS state number assigned to Lingo. */
int activation; /* Registration mode used to limit play. */
BTVFILE *word_file; /* Btrieve dictionary indexed by line number. */
BTVFILE *score_file; /* Btrieve file holding the high-score table. */
BTVFILE *player_file; /* Btrieve file holding personal bests by user ID. */
char typed_letter[2]; /* Single guess letter formatted for the ANSI board. */
char word_letter[2]; /* Single puzzle letter formatted for comparison or display. */
struct wordline new_line; /* Dictionary record assembled during initial import. */
struct wordline *line; /* Dictionary record selected for the current caller. */
unsigned word_count; /* Number of dictionary words available for play. */
unsigned line_count; /* Number of numbered dictionary records. */
int high_changed; /* Whether the in-memory ranking needs saving. */
int save_interval; /* Seconds between ranking saves. */
struct player high[HIGH_SCORES+1]; /* the last one is a work record            */
struct player *player; /* Persistent score fields for the active caller. */
struct game *game; /* Per-channel game storage selected for the active caller. */
struct usracc *account; /* BBS account associated with the current game. */
char *guess; /* Current guess text. */
char *guess_letter; /* Position in the guess currently being checked. */

void save_periodically(void);

/* Load the dictionary, score tables and module options, then register Lingo with the BBS. */
void EXPORT init__ling(void)
{
     int i;

     stzcpy(lingo_module.descrp, gmdnam("WLDLINGO.MDF"), MNMSIZ);
     module_number = register_module(&lingo_module);
     messages = opnmsg("WLDLINGO.MCV");

     word_file = opnbtv("WLDLINGO.DAT", RECORD_SIZE);
     setbtv(word_file);
     if (slobtv(&new_line) != 1) {
          shocst("Loading LI DBA", "Initializing Lingo Dbase");
          if ((word_list = fopen("LWORD.DAT", "rt")) == NULL) {
               shocst("LI Load Failed", "Lingo KWLoad Failed");
               catastro("Unable to Open LWORD.DAT");
          }
          else {
               line_count = 0;
               while (fgets(new_line.words, sizeof(new_line.words), word_list) != NULL) {
                    line_count++;
                    itoa(line_count, new_line.number, 10);
                    insbtv(&new_line);
               }
               fclose(word_list);
          }
     }
     else {
          shibtv(&new_line);
          line_count = (unsigned)atol(new_line.number);
     }
     word_count = line_count * WORDS_PER_LINE;
     rstbtv();
     if (word_count > MAX_WORDS) {
          word_count = MAX_WORDS;
     }

     score_file = opnbtv("WLDLISCR.DAT", RECORD_SIZE);
     setbtv(score_file);
     if (slobtv(&high[0]) != 1) {
          stzcpy(high[HIGH_SCORES-1].name, "Nobody Yet!", NAME_SIZE);
          stzcpy(high[HIGH_SCORES-1].score, "0", SCORE_SIZE);
          stzcpy(high[HIGH_SCORES-1].spare, "0", sizeof(high[0].spare));
          for (i = 0 ; i < HIGH_SCORES-1 ; i++) {
               high[i] = high[HIGH_SCORES-1];
               insbtv(&high[HIGH_SCORES-1]);
          }
          insbtv(&high[0]);
          slobtv(&high[0]);
          stzcpy(high[0].name, "RALPH", NAME_SIZE);
          stzcpy(high[0].score, "3300", SCORE_SIZE);
          updbtv(&high[0]);
     }
     for (i = 1 ; i < HIGH_SCORES ; i++) {
          snxbtv(&high[i]);
     }
     rstbtv();

     player_file = opnbtv("WLDLIPLR.DAT", RECORD_SIZE);
     dclvda(sizeof(struct game));
     save_interval = SAVE_SECONDS;
     if (save_interval != 0) {
          rtkick(save_interval, save_periodically);
     }
     high_changed = 0;

     activation = activation_status(stgopt(ACTCOD), 169L, 7354L);
     switch (activation) {
     case CODE_NONE:
          shocst("Lingo! - Call for Activation code", "Call [414] 273-4580 for an activation code");
          break;
     case CODE_FULL:
          shocst("Lingo! - Registered", "Call [414] 273-4585 for Support");
          break;
     case CODE_TRIAL:
          shocst("Lingo! 30-Day Trial", spr("End: %s", expiry_date));
          activation = CODE_FULL;
          break;
     default:
          shocst("Module HACK ATTEMPT", "Lingo! HACK ATTEMPT");
          activation = CODE_NONE;
          break;
     }
}

/* Print the ten high scores from the in-memory ranking. */
void show_high_scores(void)
{
     int i;

     prfmsg(TOPTEN);
     for (i = 0 ; i < HIGH_SCORES ; i++) {
          prf("%s   %s\n", high[i].name, high[i].score);
     }
     outprf(usrnum);
}

/* Reset the caller's score and word history and show the first puzzle. */
void start_game(void)
{
     int i;

     game->played = 1;
     game->score = 0L;
     game->correct = 0;
     game->missed = 0;
     game->word_number = 0;
     game->word_index = 0;
     stzcpy(player->name, account->userid, NAME_SIZE);
     for (i = 0 ; i < MAX_WORDS ; i++) {
          game->seen[i] = 'n';
     }
     setbtv(player_file);
     if (acqbtv(player, account->userid, 0) != 1) {
          game->is_new = 'y';
          game->best = 0L;
     }
     else {
          game->best = atol(player->score);
          game->is_new = 'n';
     }
     srand((unsigned)time(NULL));
     rstbtv();
}

/* Position the ANSI cursor for the guessing board. */
void move_cursor(int column, int row)
{
     char sequence[16]; /* ANSI cursor-position sequence. */

     strcpy(sequence, spr("\033[%d;%dH", row, column));
     prf(sequence);
}

/* Display the caller's current score and the value remaining for this word. */
void show_status(void)
{
     move_cursor(54, 3);
     prf("%d", game->word_number);
     move_cursor(54, 4);
     prf("%d", game->correct);
     move_cursor(54, 5);
     prf("%d", game->missed);
     move_cursor(54, 6);
     prf("%s", l2as(game->score));
     move_cursor(54, 7);
     prf("%s", l2as(game->best));
     move_cursor(54, 8);
     prf("%s", high[0].score);
     outprf(usrnum);
}

/* Erase the previous guess from the ANSI input area. */
void clear_input_line(void)
{
     setmbk(messages);
     move_cursor(5, 16);
     prfmsg(EOLINE);
     move_cursor(5, 16);
     rstmbk();
}

/* Store the caller's personal best in the player database. */
void save_player(void)
{
     stzcpy(player->name, account->userid, NAME_SIZE);
     stzcpy(player->score, l2as(game->best), SCORE_SIZE);
     setbtv(player_file);
     if (game->is_new == 'y') {
          insbtv(player);
     }
     else {
          acqbtv(&high[HIGH_SCORES], account->userid, 0);
          updbtv(player);
     }
     rstbtv();
}

/* Take the player's old entry out of the list and put the new one in.
 * Original: the new entry replaces the one it beats, the list does not move down. */
void enter_high_score(void)
{
     int i;

     stzcpy(high[HIGH_SCORES].name, "nobody yet", NAME_SIZE);
     stzcpy(high[HIGH_SCORES].score, "0", SCORE_SIZE);
     for (i = 0 ; i < HIGH_SCORES ; i++) {
          if (sameas(high[i].name, account->userid)) {
               break;
          }
     }
     if (i < HIGH_SCORES) {
          for ( ; i < HIGH_SCORES ; i++) {
               high[i] = high[i+1];
          }
     }
     for (i = 0 ; i < HIGH_SCORES ; i++) {
          if (atol(high[i].score) < game->best) {
               break;
          }
     }
     if (i < HIGH_SCORES) {
          stzcpy(high[i].name, account->userid, NAME_SIZE);
          stzcpy(high[i].score, l2as(game->score), SCORE_SIZE);
     }
     high_changed = 1;
}

/* Write pending changes to the high-score database. */
void save_high_scores(void)
{
     int i;

     if (high_changed == 1) {
          setbtv(score_file);
          slobtv(&high[HIGH_SCORES]);
          updbtv(&high[0]);
          for (i = 1 ; i < HIGH_SCORES ; i++) {
               snxbtv(&high[HIGH_SCORES]);
               updbtv(&high[i]);
          }
          rstbtv();
          high_changed = 0;
     }
}

/* Save changed high scores and reschedule the periodic save. */
void save_periodically(void)
{
     save_high_scores();
     rtkick(save_interval, save_periodically);
}

/* Finish the current game and return the caller to the menu. */
void end_game(void)
{
     setmbk(messages);
     move_cursor(5, 17);
     prfmsg(FINSCOR);
     prf("%d\n", game->score);     /* Original: %d for a long */
     if (atol(high[HIGH_SCORES-1].score) < game->score) {
          prfmsg(MHIGH);
          enter_high_score();
          save_player();
     }
     else {
          prfmsg(NOHIGH);
     }
     prfmsg(ANYKEY);
     rstmbk();
}

/* Add the current word's value to the caller's game score. */
void add_points(void)
{
     game->score += game->points;
     if (game->score < 0L) {
          game->score = 0L;
     }
     if (game->score > game->best) {
          game->best = game->score;
     }
}

/* Select a word the caller has yet to see and reset the guessing board. */
void next_word(void)
{
     int i;
     int j;

     setmbk(messages);
     prfmsg(PLSCR);
     game->word_number++;
     show_status();

     i = random(word_count);
     for (j = 0 ; game->seen[i] == 'y' && j < word_count ; j++) {
          i = random(word_count);
     }
     if (j == word_count) {
          for (i = 0 ; i < word_count && game->seen[i] == 'y' ; i++) {
          }
          if (i == word_count) {
               prfmsg(DONEALL);
               end_game();
               usrptr->substt = STATE_TO_MENU;
          }
     }

     i++;                          /* Original: the last word of the list becomes one too many here */
     j = i / WORDS_PER_LINE;
     j++;
     setbtv(word_file);
     if (j > line_count) {
          prf("LIKW Range Error\n");
          j = line_count - 1;
     }
     itoa(j, line->number, 10);
     acqbtv(line, line->number, 0);
     game->word_index = i - (j - 1) * WORDS_PER_LINE;
     if (game->word_index > WORDS_PER_LINE-1) {
          prf("LIKW Word Range Error\n");
          game->word_index = 0;
     }
     i = word_start[game->word_index];
     game->seen[game->word_index] = 'y';     /* Original: marks the place in the line, not the word */
     for (j = 0 ; j < WORD_LENGTH ; j++) {
          game->word[j] = line->words[i++];
     }
     game->word[WORD_LENGTH] = '\0';

     move_cursor(6, 3);
     prf("%c", game->word[0]);
     game->guesses = 0;
     game->points = FIRST_POINTS;
     game->row = 4;
     clear_input_line();
     prf(" \b");
     rstmbk();
}

/* Show the guess, and below it '*' for a letter in its place and '^' for one that is elsewhere. */
void show_guess(void)
{
     int i;
     int column; /* Display column for the current letter. */
     int place; /* Position of the letter in the guess. */
     char mark; /* Feedback marker for the current letter. */

     column = 6;
     for (i = 0 ; i < WORD_LENGTH ; i++, column += 2) {
          move_cursor(column, game->row);
          prf("%c", margv[0][i]);
     }
     game->row++;
     guess_letter = margv[0];
     typed_letter[1] = '\0';
     word_letter[1] = '\0';
     for (i = 0, column = 6 ; i < WORD_LENGTH ; i++, column += 2) {
          typed_letter[0] = *guess_letter;
          move_cursor(column, game->row);
          for (place = 0 ; place < WORD_LENGTH ; place++) {
               word_letter[0] = game->word[place];
               if (sameas(typed_letter, word_letter)) {
                    break;
               }
          }
          if (place == i) {
               mark = '*';
          }
          else {
               mark = '^';
          }
          if (place == WORD_LENGTH) {
               mark = ' ';
          }
          prf("%c", mark);
          guess_letter++;
     }
     game->row++;
}

/* Dispatch the current caller's menu response or word guess. */
int lingo_input(void)
{
     int stay; /* Return value controlling whether the caller stays in the module. */

     setmbk(messages);
     if (activation == CODE_NONE) {
          prfmsg(REGISTER);
          outprf(usrnum);
          return 0;
     }
     stay = 1;
     game = (struct game *)vdaptr;
     line = &game->line;
     player = &game->player;
     account = uacoff(usrnum);
     switch (usrptr->substt) {
     case STATE_ENTER:
          prfmsg(TITLE);
          prf("\nThere are %d words\n", word_count);
          prfmsg(LIOPTS);
          usrptr->substt = STATE_MENU;
          game->played = 0;
          break;
     case STATE_MENU:
          if (margc == 0 || sameas(margv[0], "x")) {
               if (game->played != 0) {
                    prfmsg(TGABKS);
               }
               usrptr->substt = STATE_ENTER;
               stay = 0;
          }
          else if (sameas(margv[0], "p")) {
               start_game();
               usrptr->substt = STATE_GUESS;
               next_word();
          }
          else if (sameas(margv[0], "v")) {
               show_high_scores();
               prfmsg(ANYKEY);
               usrptr->substt = STATE_TO_MENU;
          }
          else if (sameas(margv[0], "i")) {
               prfmsg(LINSTR);
               prfmsg(ANYKEY);
               usrptr->substt = STATE_TO_MENU;
          }
          else {
               prfmsg(SAYWHAT);
               prfmsg(LIOPTS);
          }
          break;
     case STATE_GUESS:
          if (margc == 0) {
               end_game();
               usrptr->substt = STATE_TO_MENU;
               break;
          }
          guess = margv[0];
          typed_letter[0] = *guess;
          typed_letter[1] = '\0';
          word_letter[1] = '\0';
          word_letter[0] = game->word[0];
          if (!sameas(typed_letter, word_letter) || strlen(margv[0]) != WORD_LENGTH) {
               clear_input_line();
               prf(" \b");
          }
          else if (sameas(margv[0], game->word)) {
               game->correct++;
               add_points();
               show_guess();
               show_status();
               usrptr->substt = STATE_NEXT_WORD;
               move_cursor(20, 12);
               prfmsg(GOTIT);
          }
          else {
               game->guesses++;
               if (game->guesses == MAX_GUESSES) {
                    game->points = -FIRST_POINTS;
                    game->missed++;
                    add_points();
                    show_status();
                    usrptr->substt = STATE_NEXT_WORD;
                    move_cursor(20, 12);
                    prfmsg(NOWAY);
                    prf("%s", game->word);
               }
               else {
                    game->points -= GUESS_COST;
                    show_guess();
                    clear_input_line();
               }
          }
          break;
     case STATE_TO_MENU:
          usrptr->substt = STATE_MENU;
          prfmsg(LIOPTS);
          break;
     case STATE_NEXT_WORD:
          usrptr->substt = STATE_GUESS;
          next_word();
          break;
     default:
          prf("unknown state=%d\n", usrptr->substt);
          usrptr->substt = STATE_ENTER;
          break;
     }
     outprf(usrnum);
     rstmbk();
     return stay;
}

/* Select and restore the Lingo message catalog on hangup. */
void lingo_hangup(void)
{
     setmbk(messages);
     rstmbk();
}

/* Remove a deleted BBS account from the player database. */
void delete_player(char *userid)
{
     setbtv(player_file);
     if (acqbtv(NULL, userid, 0)) {
          delbtv();
     }
     rstbtv();
}

/* Close Lingo's data files at BBS shutdown. */
void lingo_shutdown(void)
{
     high_changed = 1;
     save_high_scores();
     clsbtv(word_file);
     clsbtv(player_file);
     clsbtv(score_file);
     clsmsg(messages);
}
