#ifndef HW3_H
#define HW3_H

#define MAX_RENTALS (200)
#define MAX_BUF_LEN (50)

#define MIN_YEAR (1900)
#define MAX_YEAR (2038)

#define OK (-1)
#define FILE_READ_ERR (-2)
#define NO_DATA_POINTS (-3)
#define BAD_DATA (-4)
#define FILE_WRITE_ERR (-5)
#define OUT_OF_BOUNDS (-6)
#define NOT_FOUND (-7)

/*
 * Global variable declarations.
 * You must also define these in your hw3.c file.
 */

// 0: Customer Name
// 1: Start Date
// 2: End Date

extern char g_rental_history[MAX_RENTALS][3][MAX_BUF_LEN];

// 0: VIN
// 1: Make
// 2: Model

extern char g_vehicle_info[MAX_RENTALS][3][MAX_BUF_LEN];

// 0: Miles Traveled
// 1: Rating
// 2: Customer Fee
// 3: Maintenance Cost

extern float g_rental_stats[MAX_RENTALS][4];
extern int g_rental_count;

int read_tables(char *file_name);
float get_total_miles (char *vin);
float avg_brand_satisfaction(char *make);
float avg_maintenance_cost (char *make, char *model);
int retire_vehicles(float miles,
                    char retirable_vehicles[MAX_RENTALS][MAX_BUF_LEN]);
int popular_make_model();
float calc_vehicle_profitability(char *vin);
int generate_customer_report(char *out_file, char *customer_name);

#endif // HW3_H
