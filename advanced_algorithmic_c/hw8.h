#ifndef HW8_H
#define HW8_H

/*
 * Homework 8 header file
 * CS 240, Spring 2025
 * Purdue University
 */

#define SUCCESS      (-1)
#define NOT_FOUND    (-2)
#define INVALID_MOVE (-3)

/* Data structures */

typedef struct substance_struct {
  char *name;
  char *origin;
  double potency;
  struct substance_struct *next;
} substance_t;

typedef struct potion_struct {
  char *name;
  char *effect_pattern;
  double total_potency;
  struct substance_struct *substance_list;
  struct potion_struct *next;
} potion_t;

/* Functions */

substance_t *create_substance(char *, char *, double);
potion_t *create_potion(char *, char *);
int add_substance(potion_t *, char *, substance_t *);
substance_t *remove_substance(potion_t *, substance_t *);
int move_substances(potion_t *, char *, char *, substance_t *);
substance_t *substance_source(potion_t *, char *);
potion_t *highest_substance_potion(potion_t *);
int remove_potent_substances(potion_t *, char *, double);
int purify_potions(potion_t **, char);
int cursed_potions(potion_t **, char *);

#endif // HW8_H
