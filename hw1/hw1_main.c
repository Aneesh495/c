/*
 * Homework 1 main program
 * CS 240, Fall 2024
 * Purdue University
 */

#include <stdio.h>

#include "hw1.h"

#define ENTER_MSG_PROMPT(name, array) \
    ("Choose a " name " to use.\n" \
    "Enter a blank line to use the value already in " array ".\n" \
    "Your " name ": ")

static int read_msg(char *, const char *);
static int read_int(const char *);

/*
 * This function is used to run the functions implemented in hw1.c.
 * User input is used to determine which function to run what input
 * is passed to it. Upon completion, the function returns zero.
 */

int main() {
  int choice = 0;

  int secret_len = 0;
  int code_len = 0;
  int key_len = 0;

  do {
    printf(
      "\n"
      "Select a function to run:\n"
      "    0) Exit\n"
      "    --\n"
      "    1) encode_message()\n"
      "    2) decode_message()\n"
      "    3) calculate_key()\n"
      "    4) verify_encoding()\n"
    );

    choice = read_int("Enter your choice: ");
    printf("\n");

    if (choice == 0) {
      break;
    }
    else if (choice == 1) {
      int read = read_msg(g_secret_msg, ENTER_MSG_PROMPT("secret", "g_secret_msg"));
      if (read != 0) {
        secret_len = read;
      }
      read = read_msg(g_cipher_key, ENTER_MSG_PROMPT("key", "g_cipher_key"));
      if (read != 0) {
        key_len = read;
      }
      if (key_len < secret_len) {
        printf("Error: Key is shorter than message.\n");
      }
      else {
        int ret = encode_message(secret_len);
        printf("encode_message(%d) returned %d\n", secret_len, ret);
        if (ret == OK) {
          code_len = secret_len;
          printf("g_encoded_msg contains \"%.*s\"\n", code_len, g_encoded_msg);
        }
      }
    }
    else if (choice == 2) {
      int read = read_msg(g_encoded_msg, ENTER_MSG_PROMPT("encoded message", "g_encoded_msg"));
      if (read != 0) {
        code_len = read;
      }
      read = read_msg(g_cipher_key, ENTER_MSG_PROMPT("key", "g_cipher_key"));
      if (read != 0) {
        key_len = read;
      }
      if (key_len < code_len) {
        printf("Error: Key is shorter than message.\n");
      }
      else {
        int ret = decode_message(code_len);
        printf("decode_message(%d) returned %d\n", code_len, ret);
        if (ret == OK) {
          secret_len = code_len;
          printf("g_secret_msg contains \"%.*s\"\n", secret_len, g_secret_msg);
        }
      }
    }
    else if (choice == 3) {
      int read = read_msg(g_secret_msg, ENTER_MSG_PROMPT("secret", "g_secret_msg"));
      if (read != 0) {
        secret_len = read;
      }
      read = read_msg(g_encoded_msg, ENTER_MSG_PROMPT("encoded message", "g_encoded_msg"));
      if (read != 0) {
        code_len = read;
      }
      if (secret_len != code_len) {
        printf("Error: Secret and encoded messages are not the same length.\n");
      }
      else {
        int ret = calculate_key(secret_len);
        printf("calculate_key(%d) returned %d\n", secret_len, ret);
        if (ret == OK) {
          key_len = secret_len;
          printf("g_cipher_key contains \"%.*s\"\n", key_len, g_cipher_key);
        }
      }
    }
    else if (choice == 4) {
      int read = read_msg(g_secret_msg, ENTER_MSG_PROMPT("secret", "g_secret_msg"));
      if (read != 0) {
        secret_len = read;
      }
      read = read_msg(g_encoded_msg, ENTER_MSG_PROMPT("encoded message", "g_encoded_msg"));
      if (read != 0) {
        code_len = read;
      }
      read = read_msg(g_cipher_key, ENTER_MSG_PROMPT("key", "g_cipher_key"));
      if (read != 0) {
        key_len = read;
      }
      if (secret_len != code_len) {
        printf("Error: Secret and encoded messages are not the same length.\n");
      }
      else if (key_len < secret_len) {
        printf("Error: Key is shorter than messages.\n");
      }
      else {
        int ret = verify_encoding(secret_len);
        printf("verify_encoding() returned %d\n", ret);
      }
    }
    else {
      printf("Select one of the given options.\n\n");
    }
  } while (choice != 0);

  return 0;
} /* main() */

/*
 * Prints the prompt, then reads a line containing a single integer from
 * standard input. Repeats the prompt/input stage until a valid input is read.
 * Returns the integer read.
 */

static int read_int(const char *prompt) {
  do {
    int num = 0;
    fputs(prompt, stdout);
    if ((scanf("%d", &num) == 1) && (getchar() == '\n')) {
      return num;
    }
    else {
      while (getchar() != '\n') {
      }
      printf("Invalid input. Try again.\n");
    }
  } while (1);
} /* read_int() */

/*
 * Prints the prompt, then reads up to MAX_MESSAGE_LEN characters from one line
 * from standard input into the destination buffer. Does not add a null
 * terminator. Any remaining characters on the line, including the newline, will
 * be read and ignored. Returns the number of characters placed in the
 * destination array.
 */

static int read_msg(char *dest, const char *prompt) {
  fputs(prompt, stdout);
  fflush(stdout);
  int read = 0;
  while (read < MAX_MESSAGE_LEN) {
    char c = getchar();
    if ((c == EOF) || (c == '\n')) {
      break;
    }
    dest[read] = c;
    read++;
  }
  if (read == MAX_MESSAGE_LEN) {
    printf("Warning: Input too long. "
           "Taking first %d characters and ignoring the rest.\n",
           MAX_MESSAGE_LEN);
    while (getchar() != '\n') {
    }
  }
  printf("\n");
  return read;
} /* read_msg() */

/* vim: set ts=4 sw=2 et : */
