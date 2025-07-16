/*
 * Homework 1
 * Your Name
 * CS 240, Spring 2025
 * Purdue University
 */


/* Include provided header file which contains declarations for functions and
 * global variables */

#include "hw1.h"
char g_secret_msg[MAX_MESSAGE_LEN] = {0}; //original message
char g_encoded_msg[MAX_MESSAGE_LEN] = {0}; //result of encoding
char g_cipher_key[MAX_MESSAGE_LEN] = {0}; //key for encoding

/*
 * Function name: encode_message
 * Encodes the secret message by using the given cipher key
 * Stores it in g_encoded_message
 * Param:
 * length - length of secret message
 * Returns OK for success and ERROR for fail.
 */

int encode_message(int length) {
  if ((length <= 0) || (length > MAX_MESSAGE_LEN)) {
    //check to see if input length is proper.
    return ERROR;
  }

  //Walkthrough each char in the message
  for (int i = 0; i < length; i++) {
    //check if char's are uppercase
    if ((g_secret_msg[i] < 'A') || (g_secret_msg[i] > 'Z') ||
        (g_cipher_key[i] < 'A') || (g_cipher_key[i] > 'Z')) {
      return ERROR;
    }
    //using Vigenere Cipher
    int shift = g_cipher_key[i] - 'A' + 1;
    g_encoded_msg[i] = ((g_secret_msg[i] - 'A' + shift) % 26) + 'A';
  }

  //null terminator
  g_encoded_msg[length] = '\0';
  return OK;
} /* encode_message() */

/*
 * Function name: decode_message
 * Decodes the secret message
 * Param:
 * length - length of secret message
 * Returns OK for success and ERROR for fail.
 */

int decode_message(int length) {
  //check input length
  if ((length <= 0) || (length > MAX_MESSAGE_LEN)) {
    return ERROR;
  }

  //go through each char in encoded msg
  for (int i = 0; i < length; i++) {
    //check to make sure everything is uppercase
    if ((g_encoded_msg[i] < 'A') || (g_encoded_msg[i] > 'Z') ||
        (g_cipher_key[i] < 'A') || (g_cipher_key[i] > 'Z')) {
      return ERROR;
    }

    //use reverse Vigenere
    int shift = g_cipher_key[i] - 'A' + 1;
    g_secret_msg[i] = ((g_encoded_msg[i] - 'A' - shift + 26) % 26) + 'A';
  }

  //null terminator
  g_secret_msg[length] = '\0';
  return OK;
} /* decode_message() */

/*
 * Function name: calculate_key
 * Calculates the appropriate key
 * Returns OK for success and ERROR for fail.
 */

int calculate_key(int length) {
  //check input length
  if ((length <= 0) || (length > MAX_MESSAGE_LEN)) {
    return ERROR;
  }

  for (int i = 0; i < length; i++) {
    if ((g_secret_msg[i] < 'A') || (g_secret_msg[i] > 'Z') ||
        (g_encoded_msg[i] < 'A') || (g_encoded_msg[i] > 'Z')) {
      return ERROR;
    }

    //key character
    int shift = (g_encoded_msg[i] - g_secret_msg[i] + 26) % 26;
    g_cipher_key[i] = shift == 0 ? 'Z' : shift + 'A' - 1;
  }

  g_cipher_key[length] = '\0';
  return OK;
} /* calculate_key() */

/*
 * Function name: verify_encoding
 * Verifies to ensure encoding takes place properly.
 * Returns OK for success and ERROR for fail.
 */

int verify_encoding(int length) {
  if ((length <= 0) || (length > MAX_MESSAGE_LEN)) {
    //checks for length/
    return ERROR;
  }

  for (int i = 0; i < length; i++) {
    if ((g_secret_msg[i] < 'A') || (g_secret_msg[i] > 'Z') ||
         (g_encoded_msg[i] < 'A') || ( g_encoded_msg[i] > 'Z') ||
         (g_cipher_key[i] < 'A') || (g_cipher_key[i] > 'Z')) {
      return ERROR;
    }
  }

  for (int i = 0; i < length; i++) {
    int secret = g_secret_msg[i] - 'A' + 1;
    int key = g_cipher_key[i] - 'A' + 1;
    char expected = 'A' + (secret + key - 1) % 26;
    if (expected != g_encoded_msg[i]) {
      return i;
    }
  }
  return OK;
} /* verify_encoding() */
