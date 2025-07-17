#ifndef HW10_H
#define HW10_H

/*
 * hw10.h - Homework 10 header file
 * CS 240, Spring 2025
 * Purdue University
 */

/* Data structures */

typedef struct person {
  char *name;
  int birth_year;
  struct person *father;
  struct person *mother;
  struct person *first_child;
  struct person *next_sibling;
} person_t;

enum parent {
  MOTHER,
  FATHER,
};

/* Function Prototypes */

person_t *create_person(char *, int, person_t *, person_t *);
person_t *get_parent(person_t *, enum parent);
person_t *get_common_ancestor(person_t *, person_t *);
void print_ancestry(person_t *, int);
void print_descendants(person_t *, int);
person_t *find_oldest_ancestor(person_t *);
person_t **get_cousins(person_t *, int *);
void delete_tree(person_t **);

#endif // HW10_H
