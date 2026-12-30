/* LIGAME.H: records, limits and shared declarations of Lingo 1.00. (The SDK has a LINGO.H of its own.) */

#define NAME_SIZE        30        /* a user-ID and its terminator             */
#define SCORE_SIZE       8         /* a score as text, with terminator         */
#define RECORD_SIZE      86        /* record size given to opnbtv() everywhere */
#define HIGH_SCORES      10        /* entries of the high score list           */
#define WORDS_PER_LINE   7         /* words in one line of LWORD.DAT           */
#define WORD_LENGTH      5
#define MAX_WORDS        1001      /* words a player can be shown in one game  */
#define MAX_GUESSES      5
#define FIRST_POINTS     500       /* a word found at the first guess          */
#define GUESS_COST       100       /* points lost by a wrong guess             */
#define SAVE_SECONDS     7200      /* the list goes to disk every two hours    */

/* user states (usrptr->substt); 3 to 10 are not used */
#define STATE_ENTER      0
#define STATE_MENU       1
#define STATE_GUESS      2
#define STATE_TO_MENU    11        /* Return shows the menu                    */
#define STATE_NEXT_WORD  12        /* Return brings the next word              */

/* answers of activation_status() */
#define CODE_NONE        0
#define CODE_FULL        1
#define CODE_TRIAL       4

struct player {                    /* WLDLIPLR.DAT and WLDLISCR.DAT            */
     char name[NAME_SIZE];
     char score[SCORE_SIZE];
     char spare[5];
};

struct wordline {                  /* WLDLINGO.DAT: one line of LWORD.DAT      */
     char number[6];               /*   line number as text, from 1            */
     char words[80];               /*   seven words with commas between them   */
};

struct game {                     /* a player's volatile data                 */
     struct player player;
     struct wordline line;         /*   the line the current word is in        */
     int word_index;               /*   the word's place in that line          */
     int played;                   /*   a game was started since entering      */
     int guesses;                  /*   wrong guesses at this word             */
     int points;                   /*   what this word is worth now            */
     int row;                      /*   screen row for the next guess          */
     int correct;
     int missed;
     int word_number;
     long score;
     long best;
     char is_new;                  /*   'y': not yet in WLDLIPLR.DAT           */
     char word[WORD_LENGTH+1];
     char seen[MAX_WORDS];         /*   'y': shown in this game (see next_word) */
};

extern char expiry_date[];

int activation_status(char *activation_code, long version_key, long product_key);
