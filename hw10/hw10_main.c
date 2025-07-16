/*
 * Homework 10 main program
 * CS 240, Spring 2025
 * Purdue University
 */

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hw10.h"

/* Un-comment the following line for a slightly nicer interface, where the
 * terminal is cleared before the function selection menu. */

#define CLEAR_MODE

#define LINESZ (4096)

/* Box drawing characters, because why not make things pretty? */

#define BOX_V "│"
#define BOX_H "─"
#define BOX_SW "└"

/* Escape sequence to clear screen.
 * ESC [ H moves the cursor to the "home" position.
 * ESC [ 2 J erases the screen. */

#define ERASE_SCREEN "\x1b[H\x1b[2J"

static void print_person(const person_t *);
static int read_int(const char *);
static void read_line(const char *restrict, char *restrict, size_t);
static void *read_ptr(const char *);

/*
 * Runs the functions defined in hw10.c based on user input.
 */

int main() {
  /* Variables for user input. */

  char name[LINESZ] = {};

  for (; ; ) {

    /* Print separator. */

    printf("\n");
    for (int i = 0; i < 80; i++) {
      printf(BOX_H);
    }
    printf("\n\n");

    /* Clear screen if enabled. */

#ifdef CLEAR_MODE
    printf("\x1b[H\x1b[2J");
#endif

    /* Get operation. */

    printf("Select an operation:\n"
           BOX_V "\n"
           BOX_V "  0)  Exit\n"
           BOX_V "\n"
           BOX_V "  1)  create_person()\n"
           BOX_V "  2)  get_parent()\n"
           BOX_V "  3)  get_common_ancestor()\n"
           BOX_V "  4)  print_ancestry()\n"
           BOX_V "  5)  print_descendants()\n"
           BOX_V "  6)  find_oldest_ancestor()\n"
           BOX_V "  7)  get_cousins()\n"
           BOX_V "  8)  delete_tree()\n"
           BOX_V "\n"
           BOX_V "  9)  Print person\n"
           BOX_V "\n");
    int choice = 0;
    for (; ; ) {
      choice = read_int(BOX_SW " Enter your choice: ");
      if ((choice >= 0) && (choice <= 11)) {
        break;
      }
      printf("Invalid choice. Try again.\n");
    }
    printf("\n");

    /* Perform operation. */

    if (choice == 0) {  /* Exit */
      break;
    }
    else if (choice == 1) {  /* create_person() */
      read_line("Enter name: ", name, LINESZ);
      int birth_year = read_int("Enter birth year: ");
      person_t *father = read_ptr("Enter address of father (or 0 for NULL): ");
      person_t *mother = read_ptr("Enter address of mother (or 0 for NULL): ");
      person_t *new = create_person(name, birth_year, father, mother);
      printf("\ncreate_person() returned %p\n", new);
    }
    else if (choice == 2) {  /* get_parent() */
      person_t *person = read_ptr("Enter address of person (or 0 to cancel): ");
      if (!person) {
        continue;
      }
      printf("Enter %d for mother or %d for father: ", MOTHER, FATHER);
      int which = read_int("");
      printf("\nget_parent() returned %p\n", get_parent(person, which));
    }
    else if (choice == 3) {  /* get_common_ancestor() */
      person_t *first =
        read_ptr("Enter address of first person (or 0 to cancel): ");
      if (!first) {
        continue;
      }
      person_t *second =
        read_ptr("Enter address of second person (or 0 to cancel): ");
      if (!second) {
        continue;
      }
      printf("\nget_common_ancestor() returned %p\n",
             get_common_ancestor(first, second));
    }
    else if (choice == 4) {  /* print_ancestry() */
      person_t *person = read_ptr("Enter address of person (or 0 to cancel): ");
      if (!person) {
        continue;
      }
      int depth = read_int("Enter maximum depth: ");
      printf("\n");
      print_ancestry(person, depth);
    }
    else if (choice == 5) {  /* print_descendants() */
      person_t *person = read_ptr("Enter address of person (or 0 to cancel): ");
      if (!person) {
        continue;
      }
      int depth = read_int("Enter maximum depth: ");
      printf("\n");
      print_descendants(person, depth);
    }
    else if (choice == 6) {  /* find_oldest_ancestor() */
      person_t *person = read_ptr("Enter address of person (or 0 to cancel): ");
      if (!person) {
        continue;
      }
      printf("\nfind_oldest_ancsetor() returned %p\n",
             find_oldest_ancestor(person));
    }
    else if (choice == 7) {  /* get_cousins() */
      person_t *person = read_ptr("Enter address of person (or 0 to cancel): ");
      if (!person) {
        continue;
      }
      int len = 0;
      person_t **cousins = get_cousins(person, &len);
      printf("\nget_cousins() returned %p and a length of %d.\n", cousins, len);
      int print = read_int("Enter 1 to print the list of cousins, else skip: ");
      if (print == 1) {
        printf("\n");
        for (int i = 0; i < len; i++) {
          print_person(cousins[i]);
        }
      }
      printf("\nFreeing cousin array...\n");
      free(cousins);
      cousins = NULL;
    }
    else if (choice == 8) {  /* delete_tree() */
      person_t *root =
        read_ptr("Enter address of root person (or 0 to cancel): ");
      if (!root) {
        continue;
      }
      delete_tree(&root);
      printf("\ndelete_tree() set the pointer to %p\n", root);
    }
    else if (choice == 9) {  /* Print person */
      person_t *person = read_ptr("Enter address of person: ");
      printf("\n");
      print_person(person);
    }

#ifdef CLEAR_MODE
    /* Wait for confirmation before clearing */
    printf("\nEnter a new line to continue.");
    while (getchar() != '\n') {
    }
#endif

  }

} /* main() */

/*
 * Prints a person, without recursively traversing the other people they link
 * to.
 */

static void print_person(const person_t *person) {
  if (!person) {
    printf("(NULL)\n");
    return;
  }
  printf("Person at %p\n", person);
  printf(BOX_V " Name: %s\n", person->name);
  printf(BOX_V " Father: %p", person->father);
  if (person->father) {
    printf(" (%s)", person->father->name);
  }
  printf("\n");
  printf(BOX_V " Mother: %p", person->mother);
  if (person->mother) {
    printf(" (%s)", person->mother->name);
  }
  printf("\n");
  printf(BOX_SW " Next sibling: %p", person->next_sibling);
  if (person->next_sibling) {
    printf(" (%s)", person->next_sibling->name);
  }
  printf("\n");
} /* print_person() */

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
