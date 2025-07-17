/*
 * Homework 2
 * Aneesh Krishna
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw2.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * read_record helper function.
 * Reads records from the file pointed by fp  one-by-one.
 * Stores value if sucessful and returns 1.
 * Returns 0 if end-of-file.
 * Returns -1 if the there aren't exactly 9 items read.
 */

int read_record(FILE *pointer, int *year, int *month, int *day,
                char lab_name[], char username[], double *duration,
                int *procs_run, char top_program[], double *cpu) {
  int read = fscanf(pointer, "%d-%d-%d,\"%[^\"]\",%[^,],%lf,%d,\"%[^\"]\",%lf",
                    year, month, day, lab_name, username, duration, procs_run,
                    top_program, cpu);
  // no data, end of file
  if (read == EOF) {
    return 0;
  }
  if (read != 9) {
    //bad record due to not 9 elements being present.
    return -1;
  }
  //checks for non-space characters before end of line
  int a = 0;
  do {
    a = fgetc(pointer);
    if ((a == EOF) || (a == '\n')) {
      break;
    }
    if (!isspace(a)) {
      //goes to the end of the line and returns a bad record.
      while ((a != '\n') && (a != EOF)) {
        a = fgetc(pointer);
      }
      //bad record
      return -1;
    }
  } while ((a != '\n') && (a != EOF));
  return 1;
} /* read_record() */

/* Returns the amount of login sessions for each lab on the particular date.
 * Returns NO_DATA if no records found or if  the file is empty.
 * Returns FILE_READ_ERR if file can't be read.
 * Returns BAD_DATE if invalid date is provided.
 */

int count_logins(char *input_file, char *lab, int t_year,
                 int t_month, int t_day) {
  FILE *pointer  = fopen(input_file, "r");
  if (pointer == NULL) {
    return FILE_READ_ERR;
  }

  int a  = 0;
  int year = 0;
  int month = 0;
  int day = 0;
  int procs = 0;
  int read = 0;
  int a_record = 0;
  double duration = 0;
  double cpu = 0;
  char lab_name[MAX_NAME_SIZE] = "0";
  char username[MAX_NAME_SIZE] = "0";
  char top_program[MAX_NAME_SIZE] = "0";

  while (1) {
    read = read_record(pointer, &year, &month, &day, lab_name,
                       username, &duration, &procs, top_program, &cpu);
    if (read == 0) {
      break;
    }
    if (read < 0) {
      // end of file
      fclose(pointer);
      return BAD_RECORD;
    }
    //check for proper data
    if ((t_year <= 0) || (t_month < 1) || (t_month > 12) ||
        (t_day < 1) || (t_day > 30)) {
      fclose(pointer);
      return BAD_DATE;
    }
    if ((year <= 0) || (month < 1) || (month > 12) || (day < 1) || (day > 30)) {
      fclose(pointer);
      return BAD_DATE;
    }

    //check for proper numerics
    if ((duration <= 0) || (procs <= 0) || (cpu <= 0)) {
      fclose(pointer);
      return BAD_RECORD;
    }
    if ((strlen(lab_name) > MAX_NAME_SIZE - 1) ||
        (strlen(username) > MAX_NAME_SIZE - 1)
        || (strlen(top_program) > MAX_NAME_SIZE - 1)) {
      fclose(pointer);
      return BAD_RECORD;
    }
    a_record = 1;
    //check to see if labname and date match search
    if ((strcmp(lab_name, lab) == 0) && (year == t_year) && (month == t_month)
            && (day == t_day)) {
      a++;
    }
  }
  fclose(pointer);
  if ((a_record == 0) || (a == 0)) {
    return NO_DATA;
  }
  return a;
} /* count_logins() */

/*
 * Computes the total CPU used in hours for the lab sessions.
 * Returns NO_DATA if there are no records matching given data.
 * Returns FILE_READ_ERR if specified file can't read.
 */

double total_cpu_usage(char *input_file, char *lab,
                       int start_date, int end_date) {
  FILE *pointer = fopen(input_file, "r");
  if (pointer == NULL) {
    return FILE_READ_ERR;
  }

  //CPU usage sum
  double cpu_usage = 0;
  double duration = 0;
  double cpu = 0;
  int year = 0;
  int month = 0;
  int day = 0;
  int procs = 0;
  int read = 0;
  char lab_name[MAX_NAME_SIZE] = "0";
  char username[MAX_NAME_SIZE] = "0";
  char program [MAX_NAME_SIZE] = "0";

  //infinite while loop terminates when called.
  while (1) {
    read = read_record(pointer, &year, &month, &day, lab_name,
                       username, &duration, &procs, program, &cpu);
    if (read == 0) {
      break;
    }
    if (read < 0) {
      fclose(pointer);
      return BAD_RECORD;
    }
    //checks for valid year, month & date.
    if ((year <= 0) || (month < 1) || (month > 12) || (day < 1) || (day > 30)) {
      fclose(pointer);
      return BAD_DATE;
    }
    int s_year = (start_date / 10000);
    int e_year = (end_date / 10000);
    int s_month = (start_date / 100) % 100;
    int e_month = (end_date / 100) % 100;
    int s_day = (start_date % 100);
    int e_day = (end_date % 100);
    if ((s_year <= 0) || (e_year <= 0) ||
         (s_month < 1) || (s_month > 12) || (e_month < 1) || (e_month > 12)
        || (s_day < 1) || (s_day > 30) || (e_day < 1) || (e_day > 30)) {
      fclose(pointer);
      return BAD_DATE;
    }
    //checks for valid numerics.
    if ((duration <= 0) || (procs <= 0) || (cpu <= 0) ) {
      fclose(pointer);
      return BAD_RECORD;
    }
    if ((strlen(lab_name) > MAX_NAME_SIZE - 1) ||
        (strlen(username) > MAX_NAME_SIZE - 1)
         || (strlen(program) > MAX_NAME_SIZE -1 )) {
      fclose(pointer);
      return BAD_RECORD;
    }
    //converts the date to proper yyyy/mm/dd format
    int date = year * 10000 + month * 100 + day;
    if ((strcmp(lab_name, lab) == 0) && (date >= start_date) &&
            (date <= end_date)) {
      cpu_usage = cpu_usage + cpu;
    }
  }
  fclose(pointer);
  if (cpu_usage == 0) {
    return NO_DATA;
  }
  //convert from minutes to hours.
  cpu_usage = (cpu_usage / 60.0);
  return cpu_usage;
} /* total_cpu_usage() */

/*
 * Calculates differences in popularity between Vi and Emac.
 * Popularity is defined by duration divided by procs.
 * top program with "vi" is added to vi'count and "macs" is added to Emac score.
 * Returns difference or error code accordingly.
 */

double editor_wars(char *input_file) {
  FILE *pointer = fopen(input_file, "r");
  if (pointer == NULL) {
    return FILE_READ_ERR;
  }

  double difference = 0;
  double vim = 0;
  double emac = 0;
  double duration = 0;
  double cpu = 0;
  int year = 0;
  int month = 0;
  int day = 0;
  int procs = 0;
  int read = 0;
  int a_record = 0;
  char lab_name[MAX_NAME_SIZE] = "0";
  char username[MAX_NAME_SIZE] = "0";
  char program[MAX_NAME_SIZE] = "0";

  //while loop - runs until terminated
  while (1) {
    read = read_record(pointer, &year, &month, &day, lab_name, username,
                       &duration, &procs, program, &cpu);
    if (read == 0) {
      break;
    }
    if (read < 0) {
      fclose(pointer);
      return BAD_RECORD;
    }
    //check for valid date
    if ((year <= 0) || (month > 12) || (month < 1) ||
        (day < 1) || (day > 30)) {
      fclose(pointer);
      return BAD_DATE;
    }
    //check for valid numerics
    if ((duration <= 0) || (procs <= 0) || (cpu <= 0)) {
      fclose(pointer);
      return BAD_RECORD;
    }
    if ((strlen(lab_name) > MAX_NAME_SIZE - 1) ||
        (strlen(username) > MAX_NAME_SIZE - 1)
         || (strlen(program) > MAX_NAME_SIZE -1)) {
      fclose(pointer);
      return BAD_RECORD;
    }
    a_record = 1;
    double pop = duration / procs;
    if (strstr(program, "vi") != NULL) {
      vim = vim + pop;
    }
    if (strstr(program, "macs") != NULL) {
      emac = emac + pop;
    }
  }
  fclose(pointer);
  if ((a_record <= 0) || (vim == 0) || (emac == 0)) {
    return NO_DATA;
  }
  difference = vim - emac;
  return difference;
} /* editor_wars() */

/*
 * Determines the line number for the student with the most CPU usage.
 */

int blame_the_kids(char *input_file) {
  FILE *pointer = fopen(input_file, "r");
  if (pointer == NULL) {
    return FILE_READ_ERR;
  }

  char c_user[MAX_NAME_SIZE] = "0";
  char lab_name[MAX_NAME_SIZE] = "0";
  char username[MAX_NAME_SIZE] = "0";
  char program[MAX_NAME_SIZE] = "0";
  int b_line = 0;
  int c_line = 0;
  int s_line = 0;
  int day = 0;
  int month = 0;
  int year = 0;
  int procs = 0;
  int read  = 0;
  int f_record = 1;
  int a_record = 0;
  double duration = 0;
  double cpu = 0;
  double c_total = 0;
  double b_total = 0;

  while (1) {
    read = read_record(pointer, &year, &month, &day, lab_name,
                       username, &duration, &procs, program, &cpu);
    if (read == 0) {
      break;
    }
    if (read < 0) {
      fclose(pointer);
      return BAD_RECORD;
    }
    if ((year <= 0) || (month < 1) || (month > 12) || (day < 1) || (day > 30)) {
      fclose(pointer);
      return BAD_DATE;
    }
    if ((duration <= 0) || (procs <= 0) || (cpu <= 0)) {
      fclose(pointer);
      return BAD_RECORD;
    }
    if ((strlen(lab_name) > MAX_NAME_SIZE - 1) ||
        (strlen(username) > MAX_NAME_SIZE - 1) ||
        (strlen(program) > MAX_NAME_SIZE - 1) ||
        (strlen(c_user) > MAX_NAME_SIZE - 1)) {
      fclose(pointer);
      return BAD_RECORD;
    }
    a_record = 1;
    c_line++;
    if (f_record) {
      strcpy(c_user, username);
      c_total = cpu;
      s_line = c_line;
      b_total = c_line;
      f_record = 0;
    }
    else {
      if (strcmp(username, c_user) == 0) {
        c_total = c_total + cpu;
      }
      else {
        if (c_total > b_total) {
          b_total = c_total;
          b_line = s_line;
        }
        strcpy(c_user, username);
        c_total = cpu;
        s_line = c_line;
      }
    }
  }
  //final group check
  if (c_total > b_total) {
    b_total = c_total;
    b_line = s_line;
  }
  fclose(pointer);
  if (a_record == 0) {
    return NO_DATA;
  }
  return b_line;
} /* blame_the_kids() */

/*
 * Calculates average efficiency of each session for each lab.
 * Efficiency is defined by(duration - (procs ^2)) / CPU
 * Returns NO_DATA if there are no matching sessions.
 */

double efficiency_score(char *input_file, char *lab) {
  FILE *pointer = fopen(input_file, "r");
  if (pointer == NULL) {
    return FILE_READ_ERR;
  }

  int day  = 0;
  int month = 0;
  int year = 0;
  int procs = 0;
  int read = 0;
  int a = 0;
  int a_record = 0;
  double duration  = 0;
  double final = 0;
  double cpu = 0;
  double sum = 0;
  char record_l[MAX_NAME_SIZE] = "0";
  char username[MAX_NAME_SIZE] = "0";
  char program[MAX_NAME_SIZE] = "0";

  while (1) {
    read = read_record (pointer, &year, &month, &day, record_l, username,
                        &duration, &procs, program, &cpu);
    if (read == 0) break;
    if (read < 0) {
      fclose(pointer);
      return BAD_RECORD;
    }
    //check date
    if ((year <= 0) || (month < 1) || (month > 12) || (day < 1) || (day > 30)) {
      fclose(pointer);
      return BAD_DATE;
    }
    //check numerics
    if ((duration <= 0) || (procs <= 0) || (cpu <= 0)) {
      fclose(pointer);
      return BAD_RECORD;
    }
    if ((strlen(record_l) > MAX_NAME_SIZE - 1) ||
        (strlen(username) > MAX_NAME_SIZE - 1)
        || (strlen(program) > MAX_NAME_SIZE - 1)) {
      fclose(pointer);
      return BAD_RECORD;
    }
    a_record = 1;
    if (strcmp(record_l, lab) == 0) {
      double efficiency = (duration - (procs * procs)) / cpu;
      sum = sum + efficiency;
      a++;
    }
  }
  fclose(pointer);
  if ((a_record == 0) || (a == 0)) return NO_DATA;
  final = (sum / a);
  return final;
} /* efficiency_score() */

/*
 * Generates summary reports for sessions in labs
 * between the start and end dates
 * Reports are written to output file
 * Returns SUCCESS if successful, error code if an
 * error occurs.
 */

int generate_report(char *input_file, char *output_file, char *lab,
                    int start_date, int end_date) {
  FILE *pointer_in = fopen (input_file, "r");
  if (pointer_in == NULL) return FILE_READ_ERR;
  FILE *pointer_out = fopen(output_file, "w");
  if (pointer_out == NULL) {
    fclose(pointer_in);
    return FILE_WRITE_ERR;
  }
  int logins = 0;
  int process = 0;
  int day = 0;
  int month = 0;
  int year = 0;
  int procs = 0;
  int read = 0;
  int match = 0;
  double cpu_minutes = 0;
  double e_sum = 0;
  double duration = 0;
  double cpu = 0;
  char record[MAX_NAME_SIZE] = "0";
  char username[MAX_NAME_SIZE] = "0";
  char program[MAX_NAME_SIZE] = "0";
  int s_year = (start_date / 10000);
  int s_month = (start_date / 100) % 100;
  int s_day = (start_date % 100);
  int e_year = (end_date / 10000);
  int e_month = (end_date / 100) % 100;
  int e_day = (end_date % 100);
  while (1) {
    read = read_record (pointer_in, &year, &month, &day, record,
                        username, &duration, &procs, program, &cpu);
    if (read == 0) break;
    if (read < 0) {
      fclose (pointer_in);
      fclose (pointer_out);
      return BAD_RECORD;
    }
    if ((year <= 0) || (month < 1) || (month > 12)
        || (day < 1) || (day > 30)) {
      fclose (pointer_in);
      fclose (pointer_out);
      return BAD_DATE;
    }

    if ((s_year <= 0) || (e_year <= 0) || (s_month < 1) || (s_month > 12) ||
        (e_month < 1) || (e_month > 12) || (s_day < 1) || (s_day > 30) ||
        (e_day < 1) || (e_day > 30)) {
      fclose (pointer_in);
      fclose (pointer_out);
      return BAD_DATE;
    }
    if ((strlen(record) > MAX_NAME_SIZE - 1) ||
        (strlen(username) > MAX_NAME_SIZE - 1)
         || (strlen(program) > MAX_NAME_SIZE - 1)) {
      fclose(pointer_in);
      fclose(pointer_out);
      return BAD_RECORD;
    }
    if ((procs <= 0) || (duration <= 0) || (cpu <= 0)) {
      fclose(pointer_in);
      fclose(pointer_out);
      return BAD_RECORD;
    }
    //convert date to yyyy/mm/dd format
    int r_date = year * 10000 + month * 100 + day;
    if ((strcmp(record, lab) == 0) && (r_date >= start_date)
            && (r_date <= end_date)) {
      match = 1;
      logins++;
      cpu_minutes = (cpu_minutes + cpu);
      process = (process + procs);
      double efficiency = (duration - (procs * procs)) / cpu;
      e_sum = e_sum + efficiency;
    }
  }
  if ((!match) || (logins == 0)) {
    fclose(pointer_in);
    fclose(pointer_out);
    return NO_DATA;
  }
  double cpu_hours = (cpu_minutes / 60.0);
  double cpu_usage = (cpu_minutes / logins);
  double average_efficiency = (e_sum / logins);
  //report header
  fprintf(pointer_out, "Lab: %s\n", lab);
  fprintf(pointer_out, "Start date: %04d-%02d-%02d\n", s_year, s_month, s_day);
  fprintf(pointer_out, "End date: %04d-%02d-%02d\n", e_year, e_month, e_day);
  fprintf(pointer_out, "Total logins: %d\n", logins);
  fprintf(pointer_out, "Total CPU usage (hours): %.2lf\n", cpu_hours);
  fprintf(pointer_out,
          "Average CPU usage per login (minutes): %.2lf\n", cpu_usage);
  fprintf(pointer_out, "Processes executed: %d\n", process);
  fprintf(pointer_out, "Efficiency score: %.2lf\n", average_efficiency);
  fprintf(pointer_out, "Programs used:\n");

  //output the program for each matching session
  rewind (pointer_in);
  while (1) {
    read = read_record(pointer_in, &year, &month, &day, record, username,
                       &duration, &procs, program, &cpu);
    if (read == 0) break;
    if (read < 0) {
      fclose(pointer_in);
      fclose(pointer_out);
      return BAD_RECORD;
    }
    int r_date = year * 10000 + month * 100 + day;
    if ((strcmp(record, lab) == 0) && (r_date >= start_date)
            && (r_date <= end_date)) {
      fprintf(pointer_out, "%s\n", program);
    }
  }
  fclose(pointer_in);
  fclose(pointer_out);
  return SUCCESS;
} /* generate_report() */
