/*
 * Homework 9 main program
 * CS 240, Spring 2024
 * Purdue University
 */

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "hw9.h"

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

/* Helper functions. */

static void print_fort(const fort_t *, bool, unsigned int);
static void print_resource(const resource_t *, unsigned int);
static void print_covered_wagon(const covered_wagon_t *, unsigned int);
static int read_int(const char *);
static void read_line(const char *restrict, char *restrict, size_t);
static void *read_ptr(const char *);
static double read_double(const char *);

/*
 * Main program function. Tests the functions defined in hw9.c using input from
 * the user.
 */

int main() {
  fort_t *forts_head = NULL;

  for (;;) {
    printf("\nSelect an option:\n"
          "   --\n"
          "   0) Exit\n"
          "   --\n"
          "   1) build_fort()\n"
          "   2) chart_fort()\n"
          "   3) add_resource()\n"
          "   4) construct_wagon()\n"
          "   5) collect_resources()\n"
          "   6) demolish_fort()\n"
          "   7) overrun_forts()\n"
          "   8) manifest_destiny()\n"
          "   9) unmanifest_destiny()\n"
          "   --\n"
          "  10) Print fort list\n"
          "  11) Print fort at address\n"
          "  12) Print resource at address\n"
          "  13) Print covered wagon at address\n"
          "  14) Deallocate list\n"
          "   --\n");

    int choice = read_int("Enter your choice: ");
    printf("\n");

    /* Use if/else instead of switch/case because of variable scoping. */

    if (choice == 0) { /* Exit */
      break;
    }
    else if (choice == 1) { /* build_fort() */
      char name[BUFSIZ] = {'\0'};
      read_line("Enter fort name: ", name, sizeof(name));
      int overrun_by_bandits = read_int("Enter if fort is overrun by bandits: ");
      float distance_north = read_double("Enter distance north: ");
      float distance_west = read_double("Enter distance west: ");
      fort_t *fort = NULL;
      build_fort(name, overrun_by_bandits, distance_north, distance_west, &fort);
      printf("\nbuild_fort() returned the following fort:\n");
      print_fort(fort, false, 1);
    }
    else if (choice == 2) { /* chart_fort() */
      fort_t *fort =
        (fort_t *) read_ptr("Enter the address of the fort to chart.\n"
                            CANCEL_MESSAGE "Address of fort: ");
      if (fort) {
        chart_fort(&forts_head, fort);
        printf("chart_fort() set the last argument to %p\n", forts_head);
      }
    }
    else if (choice == 3) { /* add_resource() */
      fort_t *fort =
        (fort_t *) read_ptr("Enter the address of the fort to add to.\n"
                            CANCEL_MESSAGE "Address of fort: ");
      if (fort) {
        resource_types_t type =
          (resource_types_t) read_int("Enter resource type (0-2): ");
        float weight = read_double("Enter resource weight: ");
        add_resource(fort, type, weight);
        printf("\nThe fort now looks as follows:\n");
        print_fort(fort, true, 1);
      }
    }
    else if (choice == 4) { /* construct_wagon() */
      fort_t *fort =
        (fort_t *) read_ptr("Enter the address of the fort to add to.\n"
                            CANCEL_MESSAGE "Address of fort: ");
      if (fort) {
        char name[BUFSIZ] = {'\0'};
        read_line("Enter wagon name: ", name, sizeof(name));
        int num_adults = read_int("Enter number of adults: ");
        int num_children = read_int("Enter number of children: ");
        float max_capacity = read_double("Enter max capacity: ");
        construct_wagon(name, num_adults, num_children, max_capacity, fort);
        printf("\nThe fort now looks as follows:\n");
        print_fort(fort, true, 1);
      }
    }
    else if (choice == 5) { /* collect_resources() */
      fort_t *fort =
        (fort_t *) read_ptr("Enter the address of the fort collect from.\n"
                            CANCEL_MESSAGE "Address of fort: ");
      if (fort) {
        char wagon_name[BUFSIZ] = {'\0'};
        read_line("Enter name of wagon to collect from: ", wagon_name,
                  sizeof(wagon_name));
        float result = collect_resources(fort, wagon_name);
        printf("collect_resources() returned %f\n", result);
        printf("\nThe fort now looks as follows:\n");
        print_fort(fort, true, 1);
      }
    }
    else if (choice == 6) { /* demolish_fort() */
      fort_t *fort =
        (fort_t *) read_ptr("Enter the address of the fort to demolish.\n"
                            CANCEL_MESSAGE "Address of fort: ");
      if (fort) {
        demolish_fort(&fort);
        printf("demolish_fort() set the argument to %p\n", fort);
        forts_head = fort;
      }
    }
    else if (choice == 7) { /* overrun_forts() */
      if (!forts_head) {
        printf("Fort list is empty.\n");
      }
      else {
        fort_t *input_fort = (fort_t *) read_ptr("Enter the address of the fort to input.\n"
                                                 CANCEL_MESSAGE "Address of fort: ");
        int result = overrun_forts(&input_fort);
        forts_head = input_fort;
        printf("overrun_forts() returned %d\n", result);
        printf("overrun_forts() set the argument to %p\n", input_fort);
      }
    }
    else if (choice == 8) { /* manifest_destiny() */
      fort_t *fort =
        (fort_t *) read_ptr("Enter the address of the fort to start from.\n"
                            CANCEL_MESSAGE "Address of fort: ");
      if (fort) {
        char wagon_name[BUFSIZ] = {'\0'};
        read_line("Enter name of wagon: ", wagon_name, sizeof(wagon_name));
        float result = manifest_destiny(&forts_head, wagon_name);
        printf("manifest_destiny() returned %f\n", result);
        printf("manifest_destiny() set the first argument to %p\n", forts_head);
      }
      
    }
    else if (choice == 9) { /* unmanifest_destiny() */
      if (!forts_head) {
        printf("Fort list is empty.\n");
      }
      else {
        unmanifest_destiny(&forts_head);
        printf("unmanifest_destiny() set the argument to %p\n", forts_head);
      }
    }
    else if (choice == 10) { /* Print fort list */
      printf(forts_head ? "Fort list:\n" : "Fort list is empty.\n");
      for (fort_t *cur = forts_head; cur; cur = cur->next_fort) {
        print_fort(cur, false, 1);
      }
    }
    else if (choice == 11) { /* Print fort at address */
      fort_t *fort = read_ptr("Enter fort address: ");
      print_fort(fort, true, 1);
    }
    else if (choice == 12) { /* Print resource at address */
      resource_t *resource = read_ptr("Enter resource address: ");
      print_resource(resource, 1);
    }
    else if (choice == 13) { /* Print covered wagon at address */
      covered_wagon_t *wagon = read_ptr("Enter covered wagon address: ");
      print_covered_wagon(wagon, 1);
    }
    else if (choice == 14) { /* Deallocate list */
      fort_t *cur = forts_head;
      while (cur) {
        demolish_fort(&cur);
      }
      forts_head = NULL;
    }
    else { /* Invalid option */
      printf("Please enter a valid option.\n");
    }
  }
  
  return 0;
} /* main() */

/*
 * Print a fort_t's information to stdout. Indents output using the number of
 * tabs specified by the third argument. If the second argument is true, prints
 * the fort's resources and covered wagons as well.
 */

static void print_fort(const fort_t *fort, bool nested,
                       unsigned int tabs) {
  if (fort) {
    printf_indented("Address: %p\n", fort);
    printf_indented("Name: %s\n", fort->name);
    printf_indented("Overrun by bandits: %d\n", fort->overrun_by_bandits);
    printf_indented("Distance north: %f\n", fort->distance_north);
    printf_indented("Distance west: %f\n", fort->distance_west);
    if (nested) {
      printf_indented("Covered wagon list:%s\n",
                      fort->covered_wagon_list ? "" : " (null)");
      for (covered_wagon_t *cur = fort->covered_wagon_list;
           cur;
           cur = cur->next_covered_wagon) {
        print_covered_wagon(cur, tabs + 1);
      }
      printf_indented("Resource list:%s\n",
                      fort->resource_list ? "" : " (null)");
      for (resource_t *cur = fort->resource_list;
           cur;
           cur = cur->next_resource) {
        print_resource(cur, tabs + 1);
      }
    }
    else {
      printf_indented("Resource list: %p\n", fort->resource_list);
      printf_indented("Covered wagon list: %p\n", fort->covered_wagon_list);
    }
    printf_indented("Previous fort: %p\n", fort->prev_fort);
    printf_indented("Next fort: %p\n", fort->next_fort);
    printf("\n");
  }
  else {
    printf("(null)\n");
  }
} /* print_fort() */

/*
 * Print a resource_t's information to stdout. Indents output using the number of
 * tabs specified by the second argument.
 */

static void print_resource(const resource_t *resource, unsigned int tabs) {
  if (resource) {
    printf_indented("Address: %p\n", resource);
    printf_indented("Type: ");
    switch (resource->resource_type) {
      case WATER:
        printf_indented("WATER\n");
        break;
      case FOOD:
        printf_indented("FOOD\n");
        break;
      case MEDICINE:
        printf_indented("MEDICINE\n");
        break;
      default:
        printf_indented("Unknown\n");
    }
    printf_indented("Weight: %lf\n", resource->weight);
    printf_indented("Previous resource: %p\n", resource->prev_resource);
    printf_indented("Next resource: %p\n", resource->next_resource);
    printf("\n");
  }
  else {
    printf("(null)\n");
  }
} /* print_resource() */

/*
 * Print a spaceship_t's information to stdout. Indents output using the number of
 * tabs specified by the second argument.
 */

static void print_covered_wagon(const covered_wagon_t *wagon, unsigned int tabs) {
  if (wagon) {
    printf_indented("Address: %p\n", wagon);
    printf_indented("Name: %s\n", wagon->name);
    printf_indented("Number of adults: %d\n", wagon->num_adults);
    printf_indented("Number of children: %d\n", wagon->num_children);
    printf_indented("Max capacity: %f\n", wagon->max_capacity);
    printf_indented("Water reserves: %f\n", wagon->water_reserves);
    printf_indented("Food reserves: %f\n", wagon->food_reserves);
    printf_indented("Medicine reserves: %f\n", wagon->medicine_reserves);
    printf_indented("Previous wagon: %p\n", wagon->prev_covered_wagon);
    printf_indented("Next wagon: %p\n", wagon->next_covered_wagon);
    printf("\n");
  }
  else {
    printf("(null)\n");
  }
} /* print_covered_wagon() */

#if 0
static void print_spaceship_list(const spaceship_t *head, unsigned int tabs) {
} /* print_spaceship_list() */
#endif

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
