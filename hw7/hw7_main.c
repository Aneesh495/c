/*
 * Homework 7 main program
 * CS 240, Spring 2025
 * Purdue University
 */

 #include <stdbool.h>
 #include <stdio.h>
 #include <string.h>
 
 #include "hw7.h"

static void print_user(user_t *);
static void print_return_code(int, const char *);
static int read_int(const char *);
static void read_line(const char *restrict, char *restrict, size_t);

int main() {
  bool good_file = false;
  bool connected = false;
  bool relays_populated = false;
  while (true) {
    printf("\nOPTIONS:\n"\
           " 0) Quit\n"
           "---\n"
           " 1) read_users()\n"
           " 2) connect_users()\n"
           " 3) populate_relays()\n"
           " 4) encrypt_message_through_relays()\n"
           " 5) decrypt_message_through_relays()\n"
           " 6) find_suspicious_relays()\n"
           "---\n"
           " 7) Print g_user_array\n"
           " 8) Print user at index\n"
    );
    int choice = read_int("Select a function: ");
    printf("\n");

    if ((choice >= 2) && (choice <= 8) && (!good_file)) {
      printf("You must read in the users first.\n");
      continue;
    }

    if ((choice >= 3) && (choice <= 6) && (!connected)) {
      printf("You must connect the users first.\n");
      continue;
    }

    if ((choice >= 4) && (choice <= 6) && (!relays_populated)) {
      printf("You must populate the relays first.\n");
      continue;
    }

    int return_code = 0;

    switch (choice) {
      case 0: /* Quit */

        printf("Goodbye!\n");
        return 0;

      case 1: /* read_users() */

        {
          char in_file[MAX_BUF_SIZE] = {0};
          read_line("Enter the input file name: ", in_file, sizeof(in_file));
          return_code = read_users(in_file);
          print_return_code(return_code, "read_users");
          if (return_code >= 0) {
            good_file = true;
          }
          connected = false;
          relays_populated = false;
        }
        break;

      case 2: /* connect_users() */

        {
          return_code = connect_users();
          print_return_code(return_code, "connect_users");
          if (return_code >= 0) {
            connected = true;
          }
        }
        break;

      case 3: /* populate_relays() */

        {
          printf("g_user_count = %d\n", g_user_count);
          int sender_index = read_int("Enter sender index: ");
          int receiver_index = read_int("Enter receiver index: ");
          if (sender_index < 0 || sender_index >= g_user_count || receiver_index < 0 || receiver_index >= g_user_count) {
            printf("Invalid index. Please enter valid indices.\n");
            break;
          }
          user_t *sender = &g_user_array[sender_index];
          user_t *receiver = &g_user_array[receiver_index];
          return_code = populate_relays(sender, receiver);
          print_return_code(return_code, "populate_relays");
          if (return_code >= 0) {
            relays_populated = true;
          }
        }
        break;

      case 4: /* encrypt_message_through_relays() */

        {
          char message[MAX_MESSAGE_SIZE] = {0};
          char encrypted[MAX_MESSAGE_SIZE] = {0};
          read_line("Enter message: ", message, sizeof(message));
          return_code = encrypt_message_through_relays(message, encrypted);
          print_return_code(return_code, "encrypt_message_through_relays");
          if (return_code >= 0) {
            printf("Encrypted message: %s\n", encrypted);
          }
        }
        break;

      case 5: /* decrypt_message_through_relays() */

        {
          char message[MAX_MESSAGE_SIZE] = {0};
          char decrypted[MAX_MESSAGE_SIZE] = {0};
          read_line("Enter message: ", message, sizeof(message));
          return_code = decrypt_message_through_relays(message, decrypted);
          print_return_code(return_code, "decrypt_message_through_relays");
          if (return_code >= 0) {
            printf("Decrypted message: %s\n", decrypted);
          }
        }
        break;

      case 6: /* find_suspicious_relays() */

        {
          printf("g_user_count = %d\n", g_user_count);
          int user_index = read_int("Enter user index: ");
          if (user_index < 0 || user_index >= g_user_count) {
            printf("Invalid index. Please enter a valid index.\n");
            break;
          }
          user_t *user = &g_user_array[user_index];
          return_code = find_suspicious_relays(user);
          print_return_code(return_code, "find_suspicious_relays");
        }

      case 7: /* Print g_user_array */

        {
          printf("g_user_count: %d\n", g_user_count);
          for (int i = 0; i < g_user_count; i++) {
            print_user(&g_user_array[i]);
          }
          printf("\n");
        }
        break;

      case 8: /* Print user at index */

        {
          int index = read_int("Enter index: ");
          if ((index >= 0) && (index < g_user_count)) {
            print_user(&g_user_array[index]);
          }
          else {
            printf("Invalid index.\n");
          }
        }
        break;

      default:

        printf("\nInvalid selection.\n");
        break;
    }
  }

  return 0;
} /* main() */

/*
 * Function to print a user's information.
 */

static void print_user(user_t *user) {
  printf("<%p>\n", user);
  printf("\tUsername: %s\n", user->username);
  printf("\tEncryption key: %s\n", user->encryption_key);
  printf("\tContacts:\n");
  for (int i = 0; i < MAX_CONTACTS; i++) {
    if (user->contacts[i][0] == '\0') {
      printf("\t\t(remaining contacts are empty)\n");
      break;
    }
    printf("\t\t<%p> %s / %d (g_user_array[%d]\n",
            user->contact_ptrs[i],
            user->contacts[i],
            user->network_speeds[i],
            (int) (user->contact_ptrs[i] - g_user_array));
  }
} /* print_user() */

/*
 * Function to print a function's return value, including the name of the error
 * code it may have returned. First argument is the return value, second is the
 * function name.
 */

 void print_return_code(int val, const char *function) {
  printf("%s() returned: %d", function, val);
  switch (val) {
    case FILE_READ_ERR:
      printf(" (FILE_READ_ERR)\n");
      break;
    case BAD_RECORD:
      printf(" (BAD_RECORD)\n");
      break;
    case TOO_MUCH_DATA:
      printf(" (TOO_MUCH_DATA)\n");
      break;
    case NO_DATA:
      printf(" (NO_DATA)\n");
      break;
    case NOT_FOUND:
      printf(" (NOT_FOUND)\n");
      break;
    case DUPLICATE_NAMES:
      printf(" (DUPLICATE_NAMES)\n");
      break;
    case NO_RELAYS:
      printf(" (NO_RELAYS)\n");
      break;
    case INVALID_MESSAGE:
      printf(" (INVALID_MESSAGE)\n");
      break;
    default:
      printf("\n");
      break;
  }
} /* print_return_code() */

/*
 * Prints the prompt, then reads a line containing a single integer from
 * standard input. Repeats the prompt/input stage until a valid input is read.
 * Returns the integer read.
 */

int read_int(const char *prompt) {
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
 * Prints the given prompt, then reads a line from standard input, and stores it
 * in the given buffer. Truncates the stored string to the given size, including
 * the NUL terminator.
 */

void read_line(const char *restrict prompt, char *restrict buf, size_t size) {
  fputs(prompt, stdout);
  fgets(buf, size, stdin);
  size_t len = strlen(buf);
  if (buf[len - 1] == '\n') {
    buf[len - 1] = '\0';
  }
  else {
    while (getchar() != '\n') {
    }
  }
} /* read_line() */
