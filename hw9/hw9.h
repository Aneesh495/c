#ifndef HW9_H
#define HW9_H

/*
 * hw9.h - Homework 9 header file
 * CS 240, Spring 2025
 * Purdue University
 */

/* Error Codes */

#define OK                    (0)
#define NO_SUCH_WAGON         (-1)
#define INVALID_LOCATION      (-2)
#define EATEN_BY_SASQUATCH    (-3.0)

/* Constants */

#define WATER_PER_AD_PER_DIS      (0.16)  /* units of water per adult per distance */
#define WATER_PER_CH_PER_DIS      (0.07)  /* units of water per child per distance */
#define FOOD_PER_AD_PER_DIS       (0.10)  /* units of food per adult per distance */
#define FOOD_PER_CH_PER_DIS       (0.04)  /* units of food per child per distance */
#define MEDICINE_PER_AD_PER_DIS   (0.02)  /* units of medicine per adult per distance */
#define MEDICINE_PER_CH_PER_DIS   (0.05)  /* units of medicine per child per distance */


/* Washington Trail Structs */

typedef enum resource_types_t {
  WATER,
  FOOD,
  MEDICINE
} resource_types_t;

typedef struct resource_struct {
  enum resource_types_t resource_type;
  float weight;
  struct resource_struct *next_resource;
  struct resource_struct *prev_resource;
} resource_t;

typedef struct covered_wagon_struct {
  char *name;
  int num_adults;
  int num_children;
  float max_capacity;
  float water_reserves;
  float food_reserves;
  float medicine_reserves;
  struct covered_wagon_struct *next_covered_wagon;
  struct covered_wagon_struct *prev_covered_wagon;
} covered_wagon_t;

typedef struct fort_struct {
  char *name;
  int overrun_by_bandits;
  float distance_north;
  float distance_west;
  struct resource_struct *resource_list;
  struct covered_wagon_struct *covered_wagon_list;
  struct fort_struct *next_fort;
  struct fort_struct *prev_fort;
} fort_t;

/* Function Prototypes */

void build_fort(char *, int, float, float, fort_t **);
int chart_fort(fort_t **, fort_t *);
void add_resource(fort_t *, enum resource_types_t, float);
void construct_wagon(char *, int, int, float, fort_t *);
float collect_resources(fort_t *, char *);
void demolish_fort(fort_t **);
int overrun_forts(fort_t **);
float manifest_destiny(fort_t **, char *);
void unmanifest_destiny(fort_t **);

#endif // HW9_H
