/* LICENSE.C: the activation check of Lingo 1.00.
 * The names are ours. The check is the vendor's: do not publish this file. */
#include "gcomm.h"
#include "majorbbs.h"
#include "ligame.h"

int matches_full_code(char *activation_code, long serial_number, long product_key);
int matches_second_code(char *activation_code, long serial_number, long product_key);
int matches_third_code(char *activation_code, long serial_number, long product_key);
int matches_trial_code(char *activation_code, long serial_number, long product_key);

char *code_letters[36] = {
     "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L",
     "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X",
     "Y", "Z", "0", "1", "2", "3", "4", "5", "6", "7", "8", "9"
};

/* Tell which of the four codes the sysop entered. Returns 0 for none of them.
 * expiry_date receives the last day of a trial, or a word when there is none. */
int activation_status(char *activation_code, long version_key, long product_key)
{
     long serial_number;
     char entered[10];

     serial_number = atol(bturno);
     strcpy(expiry_date, "FULL");
     strcpy(entered, strupr(activation_code));
     product_key += version_key / 2L;
     if (matches_full_code(entered, serial_number, product_key)) return 1;
     if (matches_second_code(entered, serial_number, product_key)) return 2;
     if (matches_third_code(entered, serial_number, product_key)) return 3;
     if (matches_trial_code(entered, serial_number, product_key)) return 4;
     return 0;
}

char expiry_date[9];

/* The code of a registered copy. */
int matches_full_code(char *activation_code, long serial_number, long product_key)
{
     long offset, number;
     char place[9], expected[9], left[3], right[3], digits[16];

     offset = product_key + product_key / 2L;
     number = (serial_number - offset) * 6L;
     sprintf(digits, "%ld", number);

     digits[9] = digits[4];
     digits[10] = digits[2];
     digits[11] = digits[0];
     digits[12] = digits[5];
     digits[13] = digits[3];
     digits[14] = digits[7];
     digits[15] = digits[1];
     right[0] = '\0';
     left[1] = '\0';
     right[1] = '\0';

     left[0] = digits[0];
     right[0] = digits[1];
     place[0] = atol(left) + atol(right) - 2;

     left[0] = digits[2];
     right[0] = digits[3];
     place[1] = atol(left) + atol(right) + 6;

     left[0] = digits[4];
     right[0] = digits[5];
     place[2] = atol(left) + atol(right) + 1;

     left[0] = digits[6];
     right[0] = digits[7];
     place[3] = atol(left) + atol(right) + 3;

     left[0] = digits[8];
     right[0] = digits[9];
     place[4] = atol(left) + atol(right);

     left[0] = digits[10];
     right[0] = digits[11];
     place[5] = atol(left) + atol(right) - 1;

     left[0] = digits[14];
     right[0] = digits[15];
     place[6] = atol(left) + atol(right) + 5;

     left[0] = digits[12];
     right[0] = digits[13];
     place[7] = atol(left) + atol(right);
     place[8] = '\0';

     if (place[0] > 25) place[0] = 7;
     if (place[1] > 25) place[1] = 7;
     if (place[2] > 25) place[2] = 7;
     if (place[3] > 25) place[3] = 7;
     if (place[4] > 25) place[4] = 7;
     if (place[5] > 25) place[5] = 7;
     if (place[6] > 25) place[6] = 7;
     if (place[7] > 25) place[7] = 7;

     expected[0] = *code_letters[place[0]];
     expected[1] = *code_letters[place[1]];
     expected[2] = *code_letters[place[2]];
     expected[3] = *code_letters[place[3]];
     expected[4] = *code_letters[place[4]];
     expected[5] = *code_letters[place[5]];
     expected[6] = *code_letters[place[6]];
     expected[7] = *code_letters[place[7]];
     expected[8] = '\0';

     if (sameas(expected, activation_code)) return 1;
     return 0;
}

/* Two further codes. The caller takes a match for tampering. */
int matches_second_code(char *activation_code, long serial_number, long product_key)
{
     long offset, number;
     char place[9], expected[9], left[3], right[3], digits[16];

     offset = product_key + product_key / 3L;
     number = (serial_number - offset) * 7L;
     sprintf(digits, "%ld", number);

     digits[9] = digits[4];
     digits[10] = digits[2];
     digits[11] = digits[0];
     digits[12] = digits[5];
     digits[13] = digits[3];
     digits[14] = digits[7];
     digits[15] = digits[1];
     right[0] = '\0';
     left[1] = '\0';
     right[1] = '\0';

     left[0] = digits[0];
     right[0] = digits[1];
     place[0] = atol(left) + atol(right) - 2;

     left[0] = digits[2];
     right[0] = digits[3];
     place[1] = atol(left) + atol(right) + 6;

     left[0] = digits[4];
     right[0] = digits[5];
     place[2] = atol(left) + atol(right) + 1;

     left[0] = digits[6];
     right[0] = digits[7];
     place[3] = atol(left) + atol(right) + 3;

     left[0] = digits[8];
     right[0] = digits[9];
     place[4] = atol(left) + atol(right);

     left[0] = digits[10];
     right[0] = digits[11];
     place[5] = atol(left) + atol(right) - 1;

     left[0] = digits[14];
     right[0] = digits[15];
     place[6] = atol(left) + atol(right) + 5;

     left[0] = digits[12];
     right[0] = digits[13];
     place[7] = atol(left) + atol(right);
     place[8] = '\0';

     if (place[0] > 25) place[0] = 7;
     if (place[1] > 25) place[1] = 7;
     if (place[2] > 25) place[2] = 7;
     if (place[3] > 25) place[3] = 7;
     if (place[4] > 25) place[4] = 7;
     if (place[5] > 25) place[5] = 7;
     if (place[6] > 25) place[6] = 7;
     if (place[7] > 25) place[7] = 7;

     expected[0] = *code_letters[place[0]];
     expected[1] = *code_letters[place[1]];
     expected[2] = *code_letters[place[2]];
     expected[3] = *code_letters[place[3]];
     expected[4] = *code_letters[place[4]];
     expected[5] = *code_letters[place[5]];
     expected[6] = *code_letters[place[6]];
     expected[7] = *code_letters[place[7]];
     expected[8] = '\0';

     if (sameas(expected, activation_code)) return 1;
     return 0;
}

/* The other one of the two. */
int matches_third_code(char *activation_code, long serial_number, long product_key)
{
     long offset, number;
     char place[9], expected[9], left[3], right[3], digits[16];

     offset = product_key + product_key;
     number = (serial_number - offset) * 4L;
     sprintf(digits, "%ld", number);

     digits[9] = digits[4];
     digits[10] = digits[2];
     digits[11] = digits[0];
     digits[12] = digits[5];
     digits[13] = digits[3];
     digits[14] = digits[7];
     digits[15] = digits[1];
     right[0] = '\0';
     left[1] = '\0';
     right[1] = '\0';

     left[0] = digits[0];
     right[0] = digits[1];
     place[0] = atol(left) + atol(right) - 2;

     left[0] = digits[2];
     right[0] = digits[3];
     place[1] = atol(left) + atol(right) + 6;

     left[0] = digits[4];
     right[0] = digits[5];
     place[2] = atol(left) + atol(right) + 1;

     left[0] = digits[6];
     right[0] = digits[7];
     place[3] = atol(left) + atol(right) + 3;

     left[0] = digits[8];
     right[0] = digits[9];
     place[4] = atol(left) + atol(right);

     left[0] = digits[10];
     right[0] = digits[11];
     place[5] = atol(left) + atol(right) - 1;

     left[0] = digits[14];
     right[0] = digits[15];
     place[6] = atol(left) + atol(right) + 5;

     left[0] = digits[12];
     right[0] = digits[13];
     place[7] = atol(left) + atol(right);
     place[8] = '\0';

     if (place[0] > 25) place[0] = 7;
     if (place[1] > 25) place[1] = 7;
     if (place[2] > 25) place[2] = 7;
     if (place[3] > 25) place[3] = 7;
     if (place[4] > 25) place[4] = 7;
     if (place[5] > 25) place[5] = 7;
     if (place[6] > 25) place[6] = 7;
     if (place[7] > 25) place[7] = 7;

     expected[0] = *code_letters[place[0]];
     expected[1] = *code_letters[place[1]];
     expected[2] = *code_letters[place[2]];
     expected[3] = *code_letters[place[3]];
     expected[4] = *code_letters[place[4]];
     expected[5] = *code_letters[place[5]];
     expected[6] = *code_letters[place[6]];
     expected[7] = *code_letters[place[7]];
     expected[8] = '\0';

     if (sameas(expected, activation_code)) return 1;
     return 0;
}

/* The code of a trial copy. Three of its letters hold the date on which the trial ends. */
int matches_trial_code(char *activation_code, long serial_number, long product_key)
{
     long offset, number;
     char place[9], expected[9], left[3], right[3], digits[16];

     offset = product_key + product_key / 2L;
     number = (serial_number - offset) * 6L;
     sprintf(digits, "%ld", number);

     digits[9] = digits[4];
     digits[10] = digits[2];
     digits[13] = digits[0];
     digits[12] = digits[5];
     digits[14] = digits[3];
     digits[15] = digits[7];
     digits[11] = digits[1];
     right[0] = '\0';
     left[1] = '\0';
     right[1] = '\0';

     left[0] = digits[2];
     right[0] = digits[3];
     place[3] = atol(left) + atol(right) + 6;

     left[0] = digits[4];
     right[0] = digits[5];
     place[4] = atol(left) + atol(right) - 2;

     left[0] = digits[6];
     right[0] = digits[7];
     place[1] = atol(left) + atol(right) + 3;

     left[0] = digits[10];
     right[0] = digits[11];
     place[6] = atol(left) + atol(right) - 1;

     left[0] = digits[14];
     right[0] = digits[15];
     place[5] = atol(left) + atol(right) + 5;
     place[8] = '\0';

     sprintf(expiry_date, "%d/%d/%d", activation_code[7] - 'A', activation_code[0] - 'A', activation_code[2] + 15);
     if (today() > dcdate(expiry_date)) strcpy(expiry_date, "DONE");

     if (place[0] > 25) place[0] = 7;
     if (place[1] > 25) place[1] = 7;
     if (place[2] > 25) place[2] = 7;
     if (place[3] > 25) place[3] = 7;
     if (place[4] > 25) place[4] = 7;
     if (place[5] > 25) place[5] = 7;
     if (place[6] > 25) place[6] = 7;
     if (place[7] > 25) place[7] = 7;

     expected[0] = activation_code[0];
     expected[1] = *code_letters[place[1]];
     expected[2] = activation_code[2];
     expected[3] = *code_letters[place[3]];
     expected[4] = *code_letters[place[4]];
     expected[5] = *code_letters[place[5]];
     expected[6] = *code_letters[place[6]];
     expected[7] = activation_code[7];
     expected[8] = '\0';

     if (sameas(expected, activation_code) && !sameas(expiry_date, "DONE")) return 1;
     return 0;
}
