#ifndef HW1_H
#define HW1_H

#define MAX_MESSAGE_LEN 40

#define OK (-1)
#define ERROR (-2)

/*
 * Global variable declarations.
 * You must also define these in your hw1.c file.
 */

extern char g_secret_msg[MAX_MESSAGE_LEN];
extern char g_encoded_msg[MAX_MESSAGE_LEN];
extern char g_cipher_key[MAX_MESSAGE_LEN];

extern int encode_message(int length);
extern int decode_message(int length);
extern int calculate_key(int length);
extern int verify_encoding(int length);

#endif // HW1_H
