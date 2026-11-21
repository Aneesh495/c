/*
 * Homework 9
 * Aneeshkrishna Parthasarathy
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw9.h"

#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

/*
 * Creates a new fort according to the given parameters
 * Ensures that the fort parameters follow proper bounds
 */

void build_fort(char *name, int overrun, float north,
                float west, fort_t **fort) {
  assert(name);
  assert(fort);
  assert(*fort == NULL);
  assert(north >= -100.0);
  assert(north <= 100.0);
  assert(west <= 280.0);
  assert(west >= -20.0);

  fort_t *new = malloc(sizeof(fort_t));
  assert(new);

  new->name = malloc(strlen(name) + 1);
  assert(new->name);
  strcpy(new->name, name);

  new->overrun_by_bandits = overrun;
  new->distance_north = north;
  new->distance_west = west;
  new->resource_list = NULL;
  new->covered_wagon_list = NULL;
  new->next_fort = NULL;
  new->prev_fort = NULL;

  *fort = new;

} /* build_fort() */

/*
 * Adds a fort into a sorted double-linked list, based on
 * its distance coordinates
 * Checks for duplicates
 */

int chart_fort(fort_t **head, fort_t *new) {
  assert(head);
  assert(new);
  int west = (int) new->distance_west;
  int north = (int) new->distance_north;

  fort_t *now = *head;
  while (now != NULL) {
    int west2 = (int) now->distance_west;
    int north2 = (int) now->distance_north;
    if (north == north2) {
      if (west == west2) return INVALID_LOCATION;
    }
    now = now->next_fort;
  }

  fort_t **now_pointer = head;
  fort_t *previous = NULL;

  while (*now_pointer != NULL) {
    fort_t *now_fort = *now_pointer;
    int north3 = (int) now_fort->distance_north;
    int west3 = (int) now_fort->distance_west;
    if (west3 > west) break;
    else if (west3 == west) {
      if (north3 > north) break;
      else if (north3 == north) {
        return INVALID_LOCATION;
      }
    }
    previous = now_fort;
    now_pointer = &(now_fort->next_fort);
  }
  new->prev_fort = previous;
  new->next_fort = *now_pointer;
  if (*now_pointer) (*now_pointer)->prev_fort = new;
  *now_pointer = new;
  if (!previous) *head = new;
  return OK;
} /* chart_fort() */

/*
 * Adds new resource to the front of a fort's list of resources
 * Ensures that the type and weight are valid
 */

void add_resource(fort_t *fort,
                  enum resource_types_t resource, float weight) {
  assert(fort);
  assert(weight > 0.0);
  assert((resource == FOOD) || (resource == WATER)
         || (resource == MEDICINE));

  resource_t *new = malloc(sizeof(resource_t));
  assert(new);

  new->resource_type = resource;
  new->weight = weight;
  new->next_resource = fort->resource_list;
  new->prev_resource = NULL;

  if (fort->resource_list != NULL) {
    fort->resource_list->prev_resource = new;
  }

  fort->resource_list = new;
} /* add_resource() */

/*
 * Creates new wagon, inserts it into a sorted list in alphabetic
 * fashion by name
 */

void construct_wagon(char *name, int adults, int children,
                     float capacity, fort_t *fort) {
  assert(name);
  assert(fort);
  assert(children >= 0);
  assert(adults > 0);
  assert (capacity > 0.0);

  covered_wagon_t *new = malloc(sizeof(covered_wagon_t));
  assert(new);
  new->name = malloc(strlen(name) + 1);
  assert(new->name);
  strcpy(new->name, name);

  new->num_children = children;
  new->max_capacity = capacity;
  new->num_adults = adults;
  new->food_reserves = 0.0;
  new->medicine_reserves = 0.0;
  new->water_reserves = 0.0;
  new->prev_covered_wagon = NULL;
  new->next_covered_wagon = NULL;
  covered_wagon_t *previous = NULL;
  covered_wagon_t **current = &(fort->covered_wagon_list);

  while ((*current != NULL) && (strcmp((*current)->name, name) < 0)) {
    previous = *current;
    current = &(*current)->next_covered_wagon;
  }
  new->next_covered_wagon = *current;
  new->prev_covered_wagon = previous;
  if (*current) (*current)->prev_covered_wagon = new;
  *current = new;
  if (previous) previous->next_covered_wagon = new;
} /* construct_wagon() */

/*
 * Finds the heaviest resource of each type from each fort
 * Returns the total weight collected
 */

float collect_resources(fort_t *fort, char *name) {
  assert(fort);
  assert(name);
  covered_wagon_t *wagon = NULL;
  covered_wagon_t *current = fort->covered_wagon_list;
  while (current) {
    if (strcmp(current->name, name) == 0) {
      wagon = current;
      break;
    }
    current = current->next_covered_wagon;
  }
  if (wagon == NULL) return NO_SUCH_WAGON;
  resource_t *current2 = fort->resource_list;

  resource_t *water = NULL;
  resource_t *medicine = NULL;
  resource_t *food = NULL;

  float max_med = 0.0;
  float max_wat = 0.0;
  float max_food = 0.0;
  float sum = 0.0;

  while (current2) {
    resource_t *next = current2->next_resource;
    if (current2->resource_type == WATER) {
      if (current2->weight <= (wagon->max_capacity - wagon->water_reserves)) {
        if (current2->weight > max_wat) {
          max_wat = current2->weight;
          water = current2;
        }
      }
    }
    else if (current2->resource_type == FOOD) {
      if (current2->weight <= (wagon->max_capacity - wagon->food_reserves)) {
        if (current2->weight > max_food) {
          max_food = current2->weight;
          food = current2;
        }
      }
    }
    else if (current2->resource_type == MEDICINE) {
      if (current2->weight <= (wagon->max_capacity
        - wagon->medicine_reserves)) {
        if (current2->weight > max_med) {
          max_med = current2->weight;
          medicine = current2;
        }
      }
    }
    current2 = next;
  }

  if (food) {
    if (food->prev_resource) {
      food->prev_resource->next_resource = food->next_resource;
    }
    else {
      fort->resource_list = food->next_resource;
    }
    if (food->next_resource) {
      food->next_resource->prev_resource = food->prev_resource;
    }
    wagon->food_reserves = wagon->food_reserves + food->weight;
    sum = sum + food->weight;
    free(food);
  }

  if (medicine) {
    if (medicine->prev_resource) {
      medicine->prev_resource->next_resource = medicine->next_resource;
    }
    else {
      fort->resource_list = medicine->next_resource;
    }
    if (medicine->next_resource) {
      medicine->next_resource->prev_resource = medicine->prev_resource;
    }
    wagon->medicine_reserves = wagon->medicine_reserves + medicine->weight;
    sum = sum + medicine->weight;
    free(medicine);
  }

  if (water) {
    if (water->prev_resource) {
      water->prev_resource->next_resource = water->next_resource;
    }
    else {
      fort->resource_list = water->next_resource;
    }
    if (water->next_resource) {
      water->next_resource->prev_resource = water->prev_resource;
    }
    wagon->water_reserves = wagon->water_reserves + water->weight;
    sum = sum + water->weight;
    free(water);
  }
  return sum;
} /* collect_resources() */

/*
 * Deallocates a fort along with its resources and wagons
 * Properly adjusts list pointers
 */

void demolish_fort(fort_t **fort_pointer) {
  assert(fort_pointer);
  fort_t *fort = *fort_pointer;
  assert(fort);

  fort_t *prev_fort = fort->prev_fort;
  fort_t *next_fort = fort->next_fort;
  if (prev_fort) {
    prev_fort->next_fort = next_fort;
  }
  if (next_fort) {
    next_fort->prev_fort = prev_fort;
  }
  resource_t *resource = fort->resource_list;
  while (resource) {
    resource_t *next = resource->next_resource;
    free(resource);
    resource = next;
  }
  covered_wagon_t *wagon = fort->covered_wagon_list;
  while (wagon) {
    covered_wagon_t *next = wagon->next_covered_wagon;
    free(wagon->name);
    free(wagon);
    wagon = next;
  }
  free(fort->name);
  free(fort);
  if (prev_fort) {
    fort_t *head = prev_fort;
    while (head->prev_fort) {
      head = head->prev_fort;
    }
    *fort_pointer = head;
  }
  else if (next_fort) {
    *fort_pointer = next_fort;
  }
  else {
    *fort_pointer = NULL;
  }
} /* demolish_fort() */

/*
 * Removes all forts that are overrun by bandits
 * Returns the amount of forts that were removed
 */

int overrun_forts(fort_t **fort) {
  assert(fort);
  assert(*fort);
  int counter = 0;
  fort_t *now = *fort;
  while (now->prev_fort) now = now->prev_fort;
  fort_t *new_head = NULL;
  while (now) {
    fort_t *next = now->next_fort;
    if (now->overrun_by_bandits) {
      if (now->prev_fort) now->prev_fort->next_fort = next;
      if (next) next->prev_fort = now->prev_fort;
      resource_t *resource = now->resource_list;
      while (resource) {
        resource_t *next_resource = resource->next_resource;
        free(resource);
        resource = next_resource;
      }
      covered_wagon_t *wagon = now->covered_wagon_list;
      while (wagon) {
        covered_wagon_t *next_wagon = wagon->next_covered_wagon;
        free(wagon->name);
        free(wagon);
        wagon = next_wagon;
      }
      free(now->name);
      free(now);
      counter = counter + 1;
    }
    else if (!new_head) new_head = now;
    now = next;
  }
  if (new_head) {
    while (new_head->prev_fort) {
      new_head = new_head->prev_fort;
    }
  }
  *fort = new_head;
  return counter;
} /* overrun_forts() */

/*
 * Simulates the journey of a wagon
 * Manages resources and movement according to instructions
 * Returns the miles traveled
 */

float manifest_destiny(fort_t **fort, char *name) {
  assert(fort);
  assert(*fort);
  assert(name);
  covered_wagon_t *wagon = NULL;
  fort_t *current = *fort;
  covered_wagon_t *wagon2 = current->covered_wagon_list;

  while (wagon2) {
    if (strcmp(wagon2->name, name) == 0) {
      wagon = wagon2;
      break;
    }
    wagon2 = wagon2->next_covered_wagon;
  }

  if (!wagon) return NO_SUCH_WAGON;
  if (wagon->prev_covered_wagon) {
    wagon->prev_covered_wagon->next_covered_wagon = wagon->next_covered_wagon;
  }
  else {
    current->covered_wagon_list = wagon->next_covered_wagon;
  }
  if (wagon->next_covered_wagon) {
    wagon->next_covered_wagon->prev_covered_wagon = wagon->prev_covered_wagon;
  }

  float miles = 0.0;

  while (current->next_fort != NULL) {
    if (current->overrun_by_bandits) {
      *fort = current;
      return EATEN_BY_SASQUATCH;
    }
    if ((current->overrun_by_bandits == 0) && (current->next_fort != NULL)) {
      collect_resources(current, name);
    }
    fort_t *next = current->next_fort;
    if (!next) {
      *fort = current;
      if (current->overrun_by_bandits) {
        return EATEN_BY_SASQUATCH;
      }
      else {
        return miles;
      }
    }

    float west = next->distance_west - current->distance_west;
    float north = next->distance_north - current->distance_north;
    float dis = sqrtf((north * north) + (west * west));
    int distance = (int)dis;

    float medicine = (((MEDICINE_PER_AD_PER_DIS * wagon->num_adults)
      + (MEDICINE_PER_CH_PER_DIS * wagon->num_children)) * distance);
    float water = (((WATER_PER_AD_PER_DIS * wagon->num_adults)
      + (WATER_PER_CH_PER_DIS * wagon->num_children)) * distance);
    float food = (((FOOD_PER_AD_PER_DIS * wagon->num_adults)
      + (FOOD_PER_CH_PER_DIS * wagon->num_children)) * distance);

    if ((wagon->medicine_reserves >= medicine) &&
        (wagon->food_reserves >= food) &&
        (wagon->water_reserves >= water)) {

      wagon->food_reserves = wagon->food_reserves - food;
      wagon->medicine_reserves = wagon->medicine_reserves - medicine;
      wagon->water_reserves = wagon->water_reserves - water;

      miles = miles + distance;
      covered_wagon_t *previous = NULL;
      covered_wagon_t **add = &next->covered_wagon_list;

      while ((*add) && (strcmp((*add)->name, wagon->name) < 0)) {
        previous = *add;
        add = &(*add)->next_covered_wagon;
      }
      wagon->prev_covered_wagon = previous;
      wagon->next_covered_wagon = *add;
      if (*add) {
        (*add)->prev_covered_wagon = wagon;
      }
      *add = wagon;
      current = next;
      if (current->overrun_by_bandits) {
        *fort = current;
        return EATEN_BY_SASQUATCH;
      }
    }
    else {
      *fort = current;
      return miles;
    }
  }
  *fort = current;
  if ((current) && (current->overrun_by_bandits)) {
    return EATEN_BY_SASQUATCH;
  }
  return miles;
} /* manifest_destiny() */

/*
 * Reverses the order of the double linked list forts
 * Suitable for an east directional journey
 */

void unmanifest_destiny(fort_t **fort) {
  assert(fort);
  assert(*fort);

  fort_t *now = *fort;
  while (now->prev_fort) {
    now = now->prev_fort;
  }
  fort_t *previous = NULL;
  fort_t *next = NULL;
  while (now) {
    next = now->next_fort;
    now->next_fort = previous;
    now->prev_fort = next;
    previous = now;
    now = next;
  }
  *fort = previous;
} /* unmanifest_destiny() */
