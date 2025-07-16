/* Aneeshkrishna Parthasarathy
 * hw5.c
 * CS 24000
 * Spring 2025
 */

/* Add any includes here */

#include "hw5.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

/*
 * Helper function validates employee to use assertions properly
 */

static int validate_employee(employee_t employee) {
  //check for null termination
  if ((strlen(employee.first_name) >= MAX_NAME_LEN)
      || (strlen(employee.last_name) >= MAX_NAME_LEN)) {
    return 0;
  }

  if (employee.id_number == FREE_OFFICE) {
    return 1;
  }

  //check other fields
  if ((employee.id_number <= 0) || (employee.title < TECHNICIAN)
      || (employee.title > SALESPERSON) || (employee.salary <= 0.0f)) {
    return 0;
  }

  //check the schedule
  for (int a = 0; a < N_DAYS; a++) {
    for (int b = 0; b < N_HOURS; b++) {
      if ((employee.schedule[a][b] != 'A') &&
          (employee.schedule[a][b] != 'B')) {
        return 0;
      }
    }
  }
  return 1;
} /* validate_employee() */

/*
 * Reads employee and returns BAD_EMPLOYEE if data isn't valid.
 */

employee_t read_employee(FILE *pointer, int number) {
  //assert that file pointer isn't null and that number isn't negative
  assert(pointer != NULL);
  assert(number >= 0);

  employee_t employee = BAD_EMPLOYEE;

  if (fseek(pointer, number * sizeof(employee_t), SEEK_SET) == -1) {
    //not able to seek.
    return BAD_EMPLOYEE;
  }

  //read record
  if (fread(&employee, sizeof(employee_t), 1, pointer) != 1) {
    //not able to read
    return BAD_EMPLOYEE;
  }

  if (employee.id_number == FREE_OFFICE) {
    return BAD_EMPLOYEE;
  }



  return employee;
} /* read_employee() */

/*
 * Writes employee and returns WRITE_ERR is employee isn't valid.
 */

int write_employee(FILE *pointer, employee_t employee, int number) {
  //check assertions
  assert(pointer != NULL);
  assert(number >= 0);
  //check if employee is valid
  assert(validate_employee(employee));

  //check for large offset
  long offset = number * sizeof(employee_t);
  fseek(pointer, 0, SEEK_END);
  long size = ftell(pointer);
  if (offset > size) {
    return WRITE_ERR;
  }

  if (fseek(pointer, number * sizeof(employee_t), SEEK_SET) != 0) {
    //seek not working
    return WRITE_ERR;
  }
  if (fwrite(&employee, sizeof(employee_t), 1, pointer) != 1) {
    //can't write
    return WRITE_ERR;
  }
  return OK;
}/* write_employee() */

/*
 * Hires employee, returns NO_OFFICE if employee isn't hireable.
 */

int hire_employee(FILE *pointer, employee_t employee) {
  //check assertions
  assert(pointer != NULL);
  assert(validate_employee(employee));
  assert(employee.id_number != FREE_OFFICE);

  employee_t check = {};
  fseek (pointer, 0, SEEK_SET);
  long index = 0;
  while (fread(&check, sizeof(employee_t), 1, pointer) == 1) {
    if (check.id_number == FREE_OFFICE) {
      fseek(pointer, index * sizeof(employee_t), SEEK_SET);
      if (fwrite(&employee, sizeof(employee_t), 1, pointer) == 1) {
        return index;
      }
      return WRITE_ERR;
    }
    index++;
  }
  return NO_OFFICE;
} /* hire_employee() */

/*
 * fires employee, returns NO_EMPLOYEE if there is
 * no matching employee in record
 */

int fire_employee(FILE *pointer, employee_t employee) {
  assert (pointer != NULL);
  assert (validate_employee(employee));
  employee_t check = {};
  fseek(pointer, 0, SEEK_SET);
  long index = 0;
  while (fread(&check, sizeof(employee_t), 1, pointer) == 1) {
    if (check.id_number == employee.id_number) {
      if (strcmp(check.first_name, employee.first_name) == 0) {
        if (strcmp(check.last_name, employee.last_name) == 0) {
          check.id_number = FREE_OFFICE;
          fseek(pointer, index * sizeof(employee_t), SEEK_SET);
          if (fwrite(&check, sizeof(employee_t), 1, pointer) == 1) {
            return index;
          }
          return WRITE_ERR;
        }
      }
    }
    index++;
  }
  return NO_EMPLOYEE;
}/* fire_employee() */

/*
 * Finds the % of office that have employees who make
 * more money than the number specified.
 */

float percent_occupancy(FILE *pointer, float salary) {
  //check assertions
  assert(pointer != NULL);
  assert(salary >= 0);

  fseek(pointer, 0, SEEK_END);
  int amount = ftell(pointer);
  int total = (amount / sizeof(employee_t));
  fseek(pointer, 0, SEEK_SET);
  float salaries = 0;
  for (int a = 0; a < total; a++) {
    employee_t employee = read_employee(pointer, a);
    if ((employee.salary > salary) && (employee.id_number != FREE_OFFICE)) {
      ++salaries;
    }
  }

  //no occupancy
  //  if (total == 0) {
  //  return 0.0;
  // }

  float result = (amount / total) * 100;
  return result;
}/* percent_occupancy() */

/*
 * Finds and returns the average salary with the title mentioned.
 */

float average_salary_by_title(FILE *pointer, enum title_t title) {
  //check assertions
  assert(pointer != NULL);
  assert(title >= TECHNICIAN);
  assert(title <= SALESPERSON);

  //declare variables
  employee_t employee = {};
  int counter = 0;
  float total = 0.0f;

  fseek(pointer, 0, SEEK_SET);
  while (fread(&employee, sizeof(employee_t), 1, pointer) == 1) {
    if ((employee.id_number != FREE_OFFICE) && (employee.title == title)) {
      total = total + employee.salary;
      counter++;
    }
  }
  if (counter == 0) {
    return NO_EMPLOYEE;
  }
  return (total / counter);
}/* average_salary_by_title() */

/*
 * Searches for employee_t wich same ID as the value specified.
 */

employee_t find_employee_by_id(FILE *pointer, int id) {
  assert(pointer != NULL);
  assert(id > 0);
  employee_t employee = {};
  fseek(pointer, 0, SEEK_SET);
  while (fread(&employee, sizeof(employee_t), 1, pointer) == 1) {
    if (employee.id_number == id) {
      if (employee.id_number != FREE_OFFICE) {
        return employee;
      }
    }
  }
  return BAD_EMPLOYEE;
}/* find_employee_by_id() */

/*
 * Searches employee_t to find matching first names and last names
 * to the 1st and 2nd parameter
 */

employee_t find_employee_by_name(FILE *pointer, char *start, char *end) {
  //check assertions
  assert(pointer != NULL);
  assert(start != NULL);
  assert(end != NULL);
  assert(strlen(start) < MAX_NAME_LEN);
  assert(strlen(end) < MAX_NAME_LEN);

  employee_t employee = {};
  //go to start of file.

  fseek(pointer, 0, SEEK_SET);
  while (fread(&employee, sizeof(employee_t), 1, pointer) == 1) {
    if (employee.id_number == FREE_OFFICE) {
      continue;
    }
    if ((strcmp(employee.first_name, start) == 0) &&
       ((strcmp(employee.last_name, end) == 0))) {
      return employee;
    }
  }
  //no match
  return BAD_EMPLOYEE;
}/* find_employee_by_name() */

/*
 * Increases the salary of the employee based on given ID number
 * and given raise amount.
 */

int give_raise(FILE *pointer, int id, float percent) {
  //check assertions
  assert(pointer != NULL);
  assert(id > 0);

  employee_t employee = {};

  //begin from the start of the file.
  fseek(pointer, 0, SEEK_SET);
  long index = 0;

  while (fread(&employee, sizeof(employee_t), 1, pointer) == 1) {
    if (employee.id_number == id) {
      //updates employee salary.
      employee.salary = employee.salary + percent;
      //fire the employee if salary is less than 0
      if (employee.salary <= 0) {
        employee.id_number = FREE_OFFICE;
        //moves it back to correct position
        fseek(pointer, index * sizeof(employee_t), SEEK_SET);
        if (fwrite(&employee, sizeof(employee_t), 1, pointer) == 1) {
          return index;
        }
        else {
          //failed to give raise
          return WRITE_ERR;
        }
      }

      //move back to correct position
      fseek(pointer, index * sizeof(employee_t), SEEK_SET);
      if (fwrite(&employee, sizeof(employee_t), 1, pointer) == 1) {
        return OK;
      }
      else {
        return WRITE_ERR;
      }
    }
    //increment index for each employee
    index++;
  }
  //no employee with given ID found
  return NO_EMPLOYEE;
} /* give_raise() */

/*
 * Finds 2 employees based on given id_numbers and schedules
 * a meeting at the earliest possible time
 */

int schedule_meeting(FILE *pointer, int id, int id2) {
  assert(pointer != NULL);
  assert (id > 0);
  assert (id2 > 0);
  employee_t employee = find_employee_by_id(pointer, id);
  employee_t employee2 = find_employee_by_id(pointer, id2);
  if ((employee.id_number == FREE_OFFICE) ||
      (employee2.id_number == FREE_OFFICE)) {
    return NO_EMPLOYEE;
  }
  for (int a = 0; a < N_DAYS; a++) {
    for (int b = 0; b < N_HOURS; b++) {
      if (employee.schedule[a][b] == 'A') {
        if (employee2.schedule[a][b] == 'A') {
          int calculation = 0;
          calculation = a * 100 + (b + 8);
          return calculation;
        }
      }
    }
  }
  return NO_OVERLAP;
} /* schedule_meeting() */
