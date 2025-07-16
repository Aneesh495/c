/*
 * Homework 3 main program
 * CS 240, Spring 2025
 * Purdue University
 */

#include <stdio.h>
#include <string.h>

#include "hw3.h"

/* Helper function forward declarations */

static void print_return_float_value(float, const char *);
static void print_return_value(int, const char *);
static int  read_int(const char *);
static float read_float(const char *);
static void read_line(const char *restrict, char *restrict, size_t);

const char *get_msg(int val) {
  char *msg = NULL;
  switch(val) {
    case OK:
      msg = "OK";
      break;
    case FILE_READ_ERR:
      msg = "FILE_READ_ERR";
      break;
    case NO_DATA_POINTS:
      msg = "NO_DATA_POINTS";
      break;
    case BAD_DATA:
      msg = "BAD_DATA";
      break;
    case FILE_WRITE_ERR:
      msg = "FILE_WRITE_ERR";
      break;
    case OUT_OF_BOUNDS:
      msg = "OUT_OF_BOUNDS";
      break;
    case NOT_FOUND:
      msg = "NOT_FOUND";
      break;
  }

  return msg;
}

/*
 * Print the return value of a function which returns an integer.
 */

void print_return_value(int val, const char *function) {
  printf("The value returned by the %s() was: %d", function, val);
  const char *s = get_msg(val);
  if (s != NULL) {
    printf(" (%s)", s);
  }
  printf("\n");
} /* print_return_value() */

/*
 * Print the return value of a function which returns a float.
 */

void print_return_float_value(float val, const char *function) {
  printf("The value returned by the %s() was: %f", function, val);
  const char *s = get_msg(val);
  if (s != NULL) {
    printf(" (%s)", s);
  }
  printf("\n");
} /* print_return_float_value() */

/*
 * This function is used to run the functions defined in hw1.c.
 * User input is used to determine the inputs to the functions.
 * Upon completion, returns 0.
 */

int main() {
  int choice = 0;
  char file[1000] = {};
  char customer[MAX_BUF_LEN] = {};
  char make[MAX_BUF_LEN] = {};
  char model[MAX_BUF_LEN] = {};
  char vin[MAX_BUF_LEN] = {};
  float miles = 0;
  int val = 0;
  float float_val = 0.0;

  /* Main loop */

  while (1) {
    printf("-----------------------------------------\n");
    printf("0) Quit\n"
           "1) read_tables()\n"
           "2) get_total_miles()\n"
           "3) avg_brand_satisfaction()\n"
           "4) avg_maintenance_cost()\n"
           "5) retire_vehicles()\n"
           "6) popular_make_model()\n"
           "7) calc_vehicle_profitability()\n"
           "8) generate_customer_report()\n\n");
    choice = read_int("Select a function: ");

    /* Prompt for file name when needed */

    if ((choice == 1) || (choice == 8)) {
      char *prompt = "Enter the output file name: ";
      if (choice == 1) {
        prompt = "Enter the input file name: ";
      }
      read_line(prompt, file, sizeof(file));
    }

    /* Prompt for VIN when needed */

    if ((choice == 2) || (choice == 7)) {
      read_line("Enter the vehicle's VIN: ", vin, sizeof(vin));
    }

    /* Prompt for make when needed */

    if (choice == 3 || choice == 4) {
      read_line("Enter the vehicle make: ",
                make, sizeof(make));
    }

    if (choice == 5) {
      miles = read_float("Enter the miles cutoff to retire vehicles: ");
    }

    /* Prompt for model when needed */

    if (choice == 4) {
      read_line("Enter the vehicle model: ",
                model, sizeof(model));
    }

    if (choice == 8) {
      read_line("Enter customer name: ",
                customer, sizeof(customer));
    }
    /* Call appropriate functions based on user selection */

    char retirable_vehicles[MAX_RENTALS][MAX_BUF_LEN];
    switch (choice) {
    case 0:
      printf("Goodbye.\n");
      return 0;

    case 1:
      val = read_tables(file);
      print_return_value(val, "read_tables");
      break;

    case 2:
      float_val = get_total_miles(vin);
      print_return_float_value(float_val, "get_total_miles");
      break;

    case 3:
      float_val = avg_brand_satisfaction(make);
      print_return_float_value(float_val, "avg_brand_satisfaction");
      break;

    case 4:
      float_val = avg_maintenance_cost(make, model);
      print_return_float_value(float_val, "avg_maintenance_cost");
      break;

    case 5:
      val = retire_vehicles(miles, retirable_vehicles);
      print_return_value(val, "read_tables");
      if (val >= 0) {
        printf("There are %d retirable vehicles:\n", val);
        for (int i = 0; i < val; i++) {
          printf("%s\n", retirable_vehicles[i]);
        }
      }
      break;

    case 6:
      val = popular_make_model();
      print_return_value(val, "popular_make_model");
      break;

    case 7:
      float_val = calc_vehicle_profitability(vin);
      print_return_float_value(float_val, "calc_vehicle_profitability");
      break;

    case 8:
      val = generate_customer_report(file, customer);
      print_return_value(val, "generate_report");
      break;

    default:
      printf("Invalid choice. Please select one of the options.\n");
      break;
    }
  }

  return 0;
} /* main() */

/*
 * Prints the prompt, then reads a line containing a single integer from
 * standard input. Repeats the prompt/input stage until a valid input is read.
 * Returns the integer read.
 */

int read_int(const char *prompt) {
  do {
    int num = 0;
    fputs(prompt, stdout);
    scanf("%d", &num);
    if (getchar() == '\n') {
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
 * Prints the prompt, then reads a line containing a single float from
 * standard input. Repeats the prompt/input stage until a valid input is read.
 * Returns the float read.
 */

float read_float(const char *prompt) {
  do {
    float num = 0;
    fputs(prompt, stdout);
    scanf("%f", &num);
    if (getchar() == '\n') {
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
