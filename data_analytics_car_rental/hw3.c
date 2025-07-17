/*
 * Homework 3
 * Aneeshkrishna Parthasarathy
 * CS 240, Spring 2025
 * Purdue University
 */

//include statements

#include "hw3.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//global variables

char g_rental_history[MAX_RENTALS][3][MAX_BUF_LEN] = {};
char g_vehicle_info[MAX_RENTALS][3][MAX_BUF_LEN] = {};
float g_rental_stats[MAX_RENTALS][4] = {};
int g_rental_count = 0;

/*
 * helper function to check if date is valid
 */

int valid_date(char *date, int *year, int *month, int *day) {
  //parse through the date

  int read = sscanf(date, "%d-%d-%d", year, month, day);
  if (read != 3) {

    //return BAD_DATA if there aren't 3 elements (year, month, and day)

    return BAD_DATA;
  }

  //check date range
  if ((*year < MIN_YEAR) || (*year > MAX_YEAR) ||
      (*month < 1) || (*month > 12) ||
      (*day < 1) || (*day > 30)) {
    return BAD_DATA;
  }

  //all tests passed

  return OK;

} /* valid_date() */

/*
 * Reads the input file and populates the global arrays
 */

int read_tables(char *file_name) {
  FILE *pointer = fopen(file_name, "r");
  if (!pointer) return FILE_READ_ERR;

  g_rental_count = 0;
  int error = OK;

  while (g_rental_count < MAX_RENTALS) {
    char name[MAX_BUF_LEN] = "";
    char s_date[MAX_BUF_LEN] = "";
    char e_date[MAX_BUF_LEN] = "";
    char vin[MAX_BUF_LEN] = "";
    char make[MAX_BUF_LEN] = "";
    char model[MAX_BUF_LEN] = "";
    float travel = 0;
    float rating = 0;
    float fee = 0;
    float cost = 0;

    //start date variables

    int s_year = 0;
    int s_month = 0;
    int s_day = 0;

    //end date variables

    int e_year = 0;
    int e_month = 0;
    int e_day = 0;

    int read = fscanf(pointer,
                      "%49[^|]|%49[^|]|%49[^|]|%49[^,],%49[^,]"
                      ",%49[^|]|%f|%f|%f|%f\n",
                      name, s_date, e_date, vin, make, model,
                      &travel, &rating, &fee, &cost);

    if (read == EOF) {
      if (g_rental_count == 0) error = NO_DATA_POINTS;
      break;
    }

    if (read != 10) {

      //BAD_DATA if there aren't 10 elements

      error = BAD_DATA;
      break;
    }

    //check if the date is valid

    if ((valid_date(s_date, &s_year, &s_month, &s_day) != OK) ||
        (valid_date(e_date, &e_year, &e_month, &e_day) != OK)) {
      error = BAD_DATA;
      break;
    }

    //check date range

    if ((s_year > e_year) ||
        ((s_year == e_year) && (s_month > e_month)) ||
        ((s_year == e_year) && (s_month == e_month)
        && (s_day > e_day))) {
      error = BAD_DATA;
      break;
    }

    //check vin length

    if (strlen(vin) != 17) {
      error = BAD_DATA;
      break;
    }

    //check for valid VIN with only digits and uppercase letters

    for (int i = 0; i < 17; i++) {
      char c = vin[i];
      if (!(((c >= 'A') && (c <= 'Z')) || ((c >= '0') && (c <= '9')))) {
        error = BAD_DATA;
        break;
      }
    }

    //check for valid data and values

    if ((travel < 0) || (rating < 0) || (rating > 10) || (fee <= 0)
        || (cost < 0)) {
      error = BAD_DATA;
      break;
    }

    //populates global arrays
    //copy rental history

    strcpy(g_rental_history[g_rental_count][0], name);
    strcpy(g_rental_history[g_rental_count][1], s_date);
    strcpy(g_rental_history[g_rental_count][2], e_date);

    //copy vehicle info

    strcpy(g_vehicle_info[g_rental_count][0], vin);
    strcpy(g_vehicle_info[g_rental_count][1], make);
    strcpy(g_vehicle_info[g_rental_count][2], model);

    //copy rental stats

    g_rental_stats[g_rental_count][0] = travel;
    g_rental_stats[g_rental_count][1] = rating;
    g_rental_stats[g_rental_count][2] = fee;
    g_rental_stats[g_rental_count][3] = cost;

    //increment rental count

    g_rental_count++;
  }

  //check for extra characters at the end of file

  if (g_rental_count == MAX_RENTALS) {
    char extra = '0';
    if (fscanf(pointer, "%c", &extra) != EOF) {
      error = OUT_OF_BOUNDS;
    }
  }

  fclose(pointer);
  if (error != OK) {
    return error;
  }
  else {
    return g_rental_count;
  }
} /* read_tables() */

/*
 * calculates total miles based on vin
 */

float get_total_miles(char *vin) {
  if (g_rental_count == 0) {
    return NO_DATA_POINTS;
  }
  //keep track of whether miles are found.

  int f = 0;
  float result = 0;
  for (int a = 0; a < g_rental_count; a++) {
    if (strcmp(g_vehicle_info[a][0], vin) == 0) {
      result += g_rental_stats[a][0];
      f = 1;
    }
  }

  if (f > 0) {
    return result;
  }
  else {
    return NOT_FOUND;
  }
} /* get_total_miles() */

/*
 * Average satisfaction rating for vehicle makes
 */

float avg_brand_satisfaction(char *make) {
  if (g_rental_count == 0) {
    return NO_DATA_POINTS;
  }

  float satisfaction = 0.0;
  int count = 0;

  for (int a = 0; a < g_rental_count; a++) {
    if (strcmp(g_vehicle_info[a][1], make) == 0) {
      satisfaction += g_rental_stats[a][1];
      count++;
    }
  }
  if (count > 0) {
    return (satisfaction / count);
  }
  else {
    return NOT_FOUND;
  }
} /* avg_brand_satisfaction() */


/*
 * Average maintenance cost for based on model
 */

float avg_maintenance_cost(char *make, char *model) {
  if (g_rental_count == 0) {
    return NO_DATA_POINTS;
  }
  float cost = 0.0;
  int count = 0;
  for (int i = 0; i < g_rental_count; i++) {
    if ((strcmp(g_vehicle_info[i][1], make) == 0) &&
        (strcmp(g_vehicle_info[i][2], model) == 0)) {
      //add the cost
      cost += g_rental_stats[i][3];
      ///increment counter
      count++;
    }
  }
  if (count > 0) {
    return (float) (cost / count);
  }
  else {
    //if counter is 0 return NOT_FOUND error
    return NOT_FOUND;
  }
} /* avg_maintenance_cost() */

/*
 * Finds vehicles that exceed the mileage threshold
 */

int retire_vehicles(float miles,
                    char retirable_vehicles[MAX_RENTALS][MAX_BUF_LEN]) {
  if (g_rental_count == 0) {
    return NO_DATA_POINTS;
  }
  typedef struct {
    char vin[MAX_BUF_LEN];
    float total;
  } vin2;

  vin2 vin3[MAX_RENTALS] = {};
  int count2 = 0;

  //total miles per VIN

  for (int a = 0; a < g_rental_count; a++) {
    int found = -1;
    for (int b = 0; b < count2; b++) {
      if (strcmp(vin3[b].vin, g_vehicle_info[a][0]) == 0) {
        found = b;
        break;
      }
    }
    if (found == -1) {
      strcpy(vin3[count2].vin, g_vehicle_info[a][0]);
      vin3[count2].total = g_rental_stats[a][0];

      //increment count 2.

      count2++;
    }
    else {
      //add to total
      vin3[found].total = vin3[found].total + g_rental_stats[a][0];
    }
  }
  //second counter initialized to return as final value

  int count = 0;

  //populates retirable_vehicle

  for (int a = 0; a < count2; a++) {
    if (vin3[a].total >= miles) {
      strcpy(retirable_vehicles[count], vin3[a].vin);
      //increment counter
      count++;
    }
  }
  return count;
} /* retire_vehicles() */

/*
 * Finds the most popular make or model.
 */

int popular_make_model() {
  if (g_rental_count == 0) {
    return NO_DATA_POINTS;
  }
  typedef struct {
    char make[MAX_BUF_LEN];
    char model[MAX_BUF_LEN];
    int count;
    int index;
  } model;

  model entry[MAX_RENTALS] = {};
  int e_count = 0;

  for (int a = 0; a < g_rental_count; a++) {
    int found = -1;
    for (int b = 0; b < e_count; b++) {
      if ((strcmp(entry[b].make, g_vehicle_info[a][1]) == 0)
          && (strcmp(entry[b].model, g_vehicle_info[a][2]) == 0)) {
        found = b;
        break;
      }
    }

    if (found == -1) {
      strcpy(entry[e_count].make, g_vehicle_info[a][1]);
      strcpy(entry[e_count].model, g_vehicle_info[a][2]);
      entry[e_count].count = 1;
      entry[e_count].index = a;

      //increment e_counter

      e_count++;
    }
    else {
      entry[found].count++;
    }
  }
  int max = 0;
  int result = -1;
  for (int i = 0; i < e_count; i++) {
    if ((entry[i].count > max) ||
        ((entry[i].count == max) && (entry[i].index < result))) {
      max = entry[i].count;
      result = entry[i].index;
    }
  }
  return result;
} /* popular_make_model() */


/*
 * Calculates profitability for vehicle based on vin.
 */

float calc_vehicle_profitability(char *vin) {
  if (g_rental_count == 0) {
    return NO_DATA_POINTS;
  }
  float fee = 0.0;
  float maintenance = 0.0;
  int found = 0;
  for (int i = 0; i < g_rental_count; i++) {
    if (strcmp(g_vehicle_info[i][0], vin) == 0) {
      fee = fee + g_rental_stats[i][2];
      maintenance += g_rental_stats[i][3];
      found = 1;
    }
  }

  //if f hasn't changed, return NOT_FOUND

  if (found <= 0) {
    return NOT_FOUND;
  }
  if (fee == 0) {
    return fee;
  }

  //calculate profitability

  float profit = ((1 - (maintenance / fee)) * 100);
  if (profit < 0) {
    return 0;
  }
  else {
    return profit;
  }
} /* calc_vehicle_profitability() */

/*
 * Generates the customer report based on given format.
 */

int generate_customer_report(char *out_file, char *customer_name) {
  if (g_rental_count == 0) {
    return NO_DATA_POINTS;
  }
  FILE *pointer = fopen(out_file, "w");
  if (!pointer) {
    return FILE_WRITE_ERR;
  }

  int rentals = 0;
  float miles = 0;
  float fees = 0;
  typedef struct {
    char make[MAX_BUF_LEN];
    char model[MAX_BUF_LEN];
    int count;
    int index;
  } veh_count;
  veh_count veh[MAX_RENTALS] = {};
  int v_count = 0;

  //keep track of vehicle count and rentals
  for (int a = 0; a < g_rental_count; a++) {
    if (strcmp(g_rental_history[a][0], customer_name) == 0) {
      rentals++;
      miles += g_rental_stats[a][0];
      fees += g_rental_stats[a][2];

      //update vehicle counts
      int f = -1;
      for (int b = 0; b < v_count; b++) {
        if ((strcmp(veh[b].make, g_vehicle_info[a][1]) == 0) &&
            (strcmp(veh[b].model, g_vehicle_info[a][2]) == 0)) {
          f = b;
          break;
        }
      }
      if (f == -1) {
        strcpy(veh[v_count].make, g_vehicle_info[a][1]);
        strcpy(veh[v_count].model, g_vehicle_info[a][2]);
        veh[v_count].count = 1;
        veh[v_count].index = a;
        v_count++;
      }
      else {
        veh[f].count = veh[f].count + 1;
      }
    }
  }

  if (rentals == 0) {
    fclose(pointer);
    return NOT_FOUND;
  }

  //write the report with given formatting.

  fprintf(pointer, "Rental History for %s:\n", customer_name);
  int r_num = 0;
  for (int i = 0; i < g_rental_count; i++) {
    if (strcmp(g_rental_history[i][0], customer_name) == 0) {
      r_num = r_num + 1;
      fprintf(pointer, "Rental %d:\n", r_num);
      fprintf(pointer, "%s to %s\n", g_rental_history[i][1],
              g_rental_history[i][2]);
      fprintf(pointer, "Vehicle: %s %s - %s\n",
              g_vehicle_info[i][1], g_vehicle_info[i][2], g_vehicle_info[i][0]);
      fprintf(pointer, "Miles Traveled: %.2f\n", g_rental_stats[i][0]);
      fprintf(pointer, "Rating: %.2f\n", g_rental_stats[i][1]);
      fprintf(pointer, "Customer Fee: %.2f\n\n", g_rental_stats[i][2]);
    }
  }

  //finds the most common vehicle (make and model)

  char c_make[MAX_BUF_LEN] = "";
  char c_model[MAX_BUF_LEN] = "";
  int m_count = 0;
  int f_index = -1;
  for (int i = 0; i < v_count; i++) {
    if ((veh[i].count > m_count) ||
        ((veh[i].count == m_count) &&
        (veh[i].index < f_index))) {
      m_count = veh[i].count;
      f_index = veh[i].index;
      strcpy(c_make, veh[i].make);
      strcpy(c_model, veh[i].model);
    }
  }

  //print out overall summary according to given format

  fprintf(pointer, "Overall Summary:\n");
  fprintf(pointer, "Total Rentals: %d\n", rentals);
  fprintf(pointer, "Total Miles Traveled: %.2f\n", miles);
  fprintf(pointer, "Total Customer Fees: %.2f\n", fees);
  fprintf(pointer, "Most Commonly Rented Vehicle: %s %s\n", c_make, c_model);

  fclose(pointer);
  return OK;
} /* generate_customer_report() */





























