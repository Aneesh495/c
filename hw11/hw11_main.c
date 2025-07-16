/*
 * Homework 11 main program
 * CS 240, Spring 2025
 * Purdue University
 */

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "hw11.h"

/*
 * This macro acts like printf(3), but prefixes each line with the number of
 * tabs specified by the "tabs" variable in the caller's scope. Each call must
 * print a single line, as the tabs are printed before each underlying printf(3)
 * call, not before each individual line.
 *
 * According to the code standard, constants must have uppercase names, but
 * nothing disallows lowercase macros.
 */

 #define printf_indented(...) \
 do { \
   for (int i = 0; i < (tabs); i++) { \
     printf("\t"); \
   } \
   printf(__VA_ARGS__); \
 } while (0)

#define CC_RESET         "\x1b[m"
#define CC_BOLD_YELLOW   "\x1b[1;33m"
#define CC_CYAN          "\x1b[36m"
#define CC_UNDERLINE_ON  "\x1b[21m"
#define CC_UNDERLINE_OFF "\x1b[24m"
#define CANCEL_MESSAGE \
  CC_CYAN "Entering " CC_UNDERLINE_ON "0" CC_UNDERLINE_OFF \
  " will cancel and return to the previous menu." CC_RESET "\n"

/* Helper function */

static void print_ring(const ring_t *, bool, unsigned int);
static void print_site_list(const site_t *, unsigned int);
static void print_ring_tree_inorder(const ring_t *, unsigned int);
static void print_ring_tree_structured(const ring_t *, unsigned int);
static int read_int(const char *);
static void read_line(const char *restrict, char *restrict, size_t);
static void *read_ptr(const char *);

int main() {
  ring_t *ring_tree = NULL;

  for(;;) {
    printf("\nSelect an option:\n"
           "   --\n"
           "   0) Exit\n"
           "   --\n"
           "   1) create_ring()\n"
           "   2) add_site_to_ring()\n"
           "   3) insert_ring()\n"
           "   4) purge_small_rings()\n"
           "   5) delete_dead_links()\n"
           "   6) total_surf_chain_length()\n"
           "   7) scavenge_neighboring_rings()\n"
           "   8) delete_network()\n"
           "   --\n"
           "   9) Create multiple rings and add to tree\n"
           "  10) Add multiple sites to a ring\n"
           "   --\n"
           "  11) Print ring at address\n"
           "  12) Print ring tree inorder\n"
           "  13) Print ring tree with tree structure\n"
           "   --\n");

    int choice = read_int("Enter your choice: ");
    printf("\n");

    if (choice == 0) {  /* Exit */
      break;
    }
    else if (choice == 1) {  /* create_ring() */
      char name[BUFSIZ] = {'\0'};
      read_line("Enter ring name: ", name, sizeof(name));
      ring_t *ring = create_ring(name);
      printf("create_ring() returned the following ring:\n");
      print_ring(ring, false, 1);
    }
    else if (choice == 2) {  /* add_site_to_ring() */
      ring_t *ring = (ring_t *) read_ptr("Enter ring address:\n"
                                         CANCEL_MESSAGE "Address of ring: ");
      if (ring) {
        char site_name[BUFSIZ] = {'\0'};
        read_line("Enter site name: ", site_name, sizeof(site_name));
        add_site_to_ring(ring, site_name);
        printf("The ring now looks as follows:\n");
        print_ring(ring, true, 1);
      }
    }
    else if (choice == 3) {  /* insert_ring() */
      ring_t *ring = (ring_t *) read_ptr("Enter ring address:\n"
                                         CANCEL_MESSAGE "Address of ring: ");
      if (ring) {
        insert_ring(&ring_tree, ring);
      }
    }
    else if (choice == 4) {  /* purge_small_rings() */
      int min_sites = read_int("Enter minimum number of sites: ");
      int count = purge_small_rings(&ring_tree, min_sites);
      printf("purge_small_rings() returned %d.\n", count);
      printf("purge_small_rings() set the argument to %p\n", ring_tree);
    }
    else if (choice == 5) {  /* delete_dead_links() */
      char flag_word[BUFSIZ] = {'\0'};
      read_line("Enter flag word: ", flag_word, sizeof(flag_word));
      int count = delete_dead_links(ring_tree, flag_word);
      printf("delete_dead_links() returned %d.\n", count);
    }
    else if (choice == 6) {  /* total_surf_chain_length() */
      int total_length = total_surf_chain_length(ring_tree);
      printf("total_surf_chain_length() returned %d\n", total_length);
    }
    else if (choice == 7) {  /* scavenge_neighboring_rings() */
      int min_sites = read_int("Enter minimum number of sites: ");
      int count = scavenge_neighboring_rings(ring_tree, min_sites);
      printf("scavenge_neighboring_rings() scavenged %d sites.\n", count);
    }
    else if (choice == 8) {  /* delete_network() */
      delete_network(&ring_tree);
    }
    else if (choice == 9) {
      int num_rings = read_int("Enter number of rings to create: ");
      for (int i = 0; i < num_rings; i++) {
        char name[BUFSIZ] = {'\0'};
        read_line("Enter ring name: ", name, sizeof(name));
        ring_t *ring = create_ring(name);
        insert_ring(&ring_tree, ring);
      }
    }
    else if (choice == 10) {
      ring_t *ring = (ring_t *) read_ptr("Enter ring address:\n"
                                         CANCEL_MESSAGE "Address of ring: ");
      if (ring) {
        int num_sites = read_int("Enter number of sites to add: ");
        for (int i = 0; i < num_sites; i++) {
          char site_name[BUFSIZ] = {'\0'};
          read_line("Enter site name: ", site_name, sizeof(site_name));
          add_site_to_ring(ring, site_name);
        }
        printf("The ring now looks as follows:\n");
        print_ring(ring, true, 1);
      }
    }
    else if (choice == 11) {  /* Print ring at address */
      ring_t *ring = (ring_t *) read_ptr("Enter ring address:\n"
                                         CANCEL_MESSAGE "Address of ring: ");
      print_ring(ring, true, 1);
    }
    else if (choice == 12) {  /* Print ring tree inorder */
      print_ring_tree_inorder(ring_tree, 1);
    }
    else if (choice == 13) {  /* Print ring tree with tree structure */
      print_ring_tree_structured(ring_tree, 1);
    }
    else {  /* Invalid option */
      printf("Please enter a valid option.\n");
    }
  }
} /* main() */

/*
 * Print a ring_t's information to stdout. Indents output using the number of
 * tabs specified by the third argument. If the second argument is true, prints
 * the ring's sites as well.
 */

static void print_ring(const ring_t *ring, bool sites, unsigned int tabs) {
  if (ring) {
    printf_indented("Address: %p\n", ring);
    printf_indented("Name: %s\n", ring->ring_name);
    if (sites) {
      printf_indented("Site list:\n");
      print_site_list(ring->site_list, tabs + 1);
    }
    else {
      printf_indented("Site list: %p\n", ring->site_list);
    }
    printf_indented("Left child: %p", ring->left);
    if (ring->left) {
      printf(" (%s)\n", ring->left->ring_name);
    }
    else {
      printf("\n");
    }
    printf_indented("Right child: %p", ring->right);
    if (ring->right) {
      printf(" (%s)\n", ring->right->ring_name);
    }
    else {
      printf("\n");
    }
  }
  else {
    printf_indented("(null)\n");
  }
} /* print_ring() */

/*
 * Print the site list in a human-readable format.
 */

static void print_site_list(const site_t *site_list, unsigned int tabs) {
  if (site_list) {
    const site_t *head = site_list;
    const site_t *current = head;
    unsigned int i = 0;
    do {
      printf_indented("(%d) %s\n", i, current->site_name);
      current = current->next_site;
      i++;
    } while (current != head);
  }
  else {
    printf_indented("(null)\n");
  }
}

/*
 * Print the ring tree in inorder.
 */

static void print_ring_tree_inorder(const ring_t *ring, unsigned int tabs) {
  if (ring) {
    print_ring_tree_inorder(ring->left, tabs);
    print_ring(ring, false, tabs);
    print_ring_tree_inorder(ring->right, tabs);
  }
  else {
    printf_indented("Empty tree\n");
  }
} /* print_ring_tree_inorder() */

/*
 * Print the ring tree in a structured format.
 */
static void print_ring_tree_structured(const ring_t *ring, unsigned int tabs) {
  if (ring) {
    print_ring(ring, false, tabs + 1);
    print_ring_tree_structured(ring->left, tabs + 1);
    print_ring_tree_structured(ring->right, tabs + 1);
  }
  else {
    printf_indented("Empty tree\n");
  }
} /* print_ring_tree_structured() */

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
    void *ptr;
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
