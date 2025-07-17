/* Includes */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hw8.h"

/* Function Prototypes */
void print_substances(substance_t *);
void print_potions(potion_t *);
int clean_stdin();
static int read_int(const char *);
static void read_line(const char *restrict, char *restrict, size_t);
static double read_double(const char *);
static void *read_ptr(const char *);

/* Define Statements */

#define MAX_BUF_LEN (1024)

/*
 * This function is used to run the different functions implemented in file
 * hw8.c. User input is used to determine which function to run and what input
 * is passed to it. Upon completion, the function returns zero.
 */

int main() {

  // Disable buffering to suppress memory leaks
  setbuf(stdout, NULL);
  setbuf(stderr, NULL);
  setbuf(stdin, NULL);

  int result = 0;
  int choice = 0;

  substance_t *substance_p = NULL;
  potion_t *potion_p = NULL;
  char potion_name[MAX_BUF_LEN] = {'\0'};
  char effect_pattern[MAX_BUF_LEN] = {'\0'};
  char origin[MAX_BUF_LEN] = {'\0'};
  char substance_name[MAX_BUF_LEN] = {'\0'};
  char effect = '\0';

  // list of potions
  potion_t *potions = NULL;

  // init variables
  double potency = 0.0;

  // move ingredient variables
  char from_name[MAX_BUF_LEN] = {'\0'};
  char to_name[MAX_BUF_LEN] = {'\0'};

  while (1) {
    printf("\nOPTIONS:\n"
           "0) Quit\n"
           "1) create_substance()\n"
           "2) create_potion()\n"
           "3) add_substance()\n"
           "4) remove_substance()\n"
           "5) move_substances()\n"
           "6) substance_source()\n"
           "7) highest_substance_potion()\n"
           "8) remove_potent_substances()\n"
           "9) purify_potions()\n"
           "10) cursed_potions()\n"
           "11) print_potions()\n"
          );

    choice = read_int("Select a function: ");

    switch (choice) {
      case 0: // quit

        printf("\nGoodbye!\n\n");
        return 0;

      case 1: // create substance

        read_line("Enter substance name: ", substance_name, MAX_BUF_LEN);
        read_line("Enter origin: ", origin, MAX_BUF_LEN);
        potency = read_double("Enter the potency: ");

        substance_p = create_substance(substance_name, origin, potency);
        printf("Created substance:\n");
        print_substances(substance_p);
        break;

      case 2: // create potion

        read_line("Enter potion name: ", potion_name, MAX_BUF_LEN);
        read_line("Enter effect pattern: ", effect_pattern, MAX_BUF_LEN);

        potion_p = create_potion(potion_name, effect_pattern);
        potion_p->next = potions;
        potions = potion_p;
        break;

      case 3: // add substance

        read_line("Enter potion name: ", potion_name, MAX_BUF_LEN);
        substance_p =
          (substance_t *) read_ptr("Enter pointer to substance to add: ");

        result = add_substance(potions, potion_name, substance_p);
        printf("The value returned by add_substance() was %d\n", result);
        break;

      case 4: // remove substance

        potion_p = (potion_t *) read_ptr("Enter pointer to potion to remove "
                                         "substance from: ");
        substance_p =
          (substance_t *) read_ptr("Enter pointer to substance to remove: ");

        substance_t *ret = remove_substance(potion_p, substance_p);
        printf("Substance returned by remove_substance():\n");
        print_substances(ret);
        break;

      case 5: // move substances

        read_line("Enter name of potion to move substance from: ",
                  from_name, MAX_BUF_LEN);
        read_line("Enter name of potion to move substance to: ",
                  to_name, MAX_BUF_LEN);
        substance_p = read_ptr("Enter pointer to substance to move: ");

        result = move_substances(potions, from_name, to_name, substance_p);
        printf("The value returned by move_substances() was %d\n", result);
        break;

      case 6: // substance source

        read_line("Enter origin to search for: ", origin, MAX_BUF_LEN);
        substance_t *substances_pruned = substance_source(potions, origin);
        printf("Substances pruned:\n");
        print_substances(substances_pruned);
        printf("Warning: The returned substances will now be dropped without\n"
               "first being freed. You'll need to modify hw8_main.c to free\n"
               "them in order to avoid memory leaks.\n");
        break;

      case 7: // highest substance potion

        potion_p = highest_substance_potion(potions);
        printf("\nHighest substance potion:\n");
        print_potions(potion_p);
        break;

      case 8: // remove potent substances

        read_line("Enter effect pattern to match: ", effect_pattern,
                  MAX_BUF_LEN);
        potency = read_double("Enter maximum potency: ");

        result = remove_potent_substances(potions, effect_pattern, potency);
        printf("The value returned by delete_substance() is %d\n", result);
        break;

      case 9: // purify potions

        result = purify_potions(&potions, effect);
        printf("purify_potions() returned %d\n", result);
        break;

      case 10: // cursed potions

        read_line("Enter the cursed origin: ", origin, MAX_BUF_LEN);
        result = cursed_potions(&potions, origin);
        printf("cursed_potions() returned %d\n", result);
        break;

      case 11: // print all potions and their substances

        print_potions(potions);
        break;

      default:

        printf("\nInvalid input! Try again...\n");
        break;

    } /* switch (choice) */
  } /* while (1) */

  return 0;
} /* main() */

/*
 * Function to print list of substances
 */

void print_substances(substance_t *head) {
  substance_t *temp = head;
  while (temp != NULL) {
    printf("    at %p\n", temp);
    printf("    %s: potency %lf, origin %s\n\n",
           temp->name, temp->potency, temp->origin);
    temp = temp->next;
  }
  printf("    (NULL)\n\n");
} /* print_substances() */

/*
 * Function to print a list of orders/orders
 */

void print_potions(potion_t *head) {
  potion_t *temp = head;
  while (temp != NULL) {
    printf("at %p\n", temp);
    printf("%s:\n  effect pattern: %s\n  total potency: %lf\n\n", temp->name,
           temp->effect_pattern, temp->total_potency);
    print_substances(temp->substance_list);
    temp = temp->next;
  }
  printf("(NULL)\n");
} /* print_potions() */

/*
 * This function is used to handle the input reading
 */

int clean_stdin() {
  while (getchar() != '\n') {
  }
  return 1;
} /* clean_stdin() */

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
 * Prints the given prompt, then reads a line from standard input, and stores it
 * in the given buffer. Truncates the stored string to the given size, including
 * the NUL terminator.
 */

static void read_line(const char *restrict prompt, char *restrict buf,
                      size_t size) {
  fputs(prompt, stdout);
  fgets(buf, size - 1, stdin);
  size_t len = strlen(buf);
  if (buf[len - 1] == '\n') {
    buf[len - 1] = '\0';
  }
  else {
    while (getchar() != '\n') {
    }
  }
} /* read_line() */

/*
 * Prints the prompt, then reads a line containing a single double from
 * standard input. Repeats the prompt/input stage until a valid input is read.
 * Returns the double read.
 */

static double read_double(const char *prompt) {
  do {
    double value = 0.0;
    fputs(prompt, stdout);
    if ((scanf("%lf", &value) == 1) && (getchar() == '\n')) {
      return value;
    }
    else {
      while (getchar() != '\n') {
      }
      printf("Invalid input. Try again.\n");
    }
  } while (1);
} /* read_double() */

/*
 * Prints the prompt, then reads a line containing a single pointer from
 * standard input. Format of the pointer is the same as would be printed
 * by printf(3). Repeats the prompt/input stage until a valid input is read.
 * Returns the pointer read.
 *
 * Note: There is no simple & consistent way to verify that a pointer entered
 * is valid. It is very likely that if the user enters an invalid pointer,
 * the program will crash.
 */

static void *read_ptr(const char *prompt) {
  do {
    void *ptr = NULL;
    fputs(prompt, stdout);
    if ((scanf("%p", &ptr) == 1) && (getchar() == '\n')) {
      return ptr;
    }
    else {
      while (getchar() != '\n') {
      }
      printf("Invalid input. Try again.\n");
    }
  } while (1);
} /* read_ptr() */

