/*
 * Homework 10
 * Aneeshkrishna Parthasarathy
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw10.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Helper function for print_ancestry()
 */

static void ancestry_help(person_t *dude, int max, int curr) {
  if (!dude) {
    return;
  }

  if ((max != -1) && (curr > max)) {
    return;
  }

  char pre[256] = "";
  if (curr > 0) {
    for (int i = 0; i < curr - 1; ++i) {
      strcat(pre, "|  ");
    }
    strcat(pre, "|- ");
  }
  printf("%s%s\n", pre, dude->name);
  ancestry_help(dude->mother, max, curr + 1);
  ancestry_help(dude->father, max, curr + 1);
} /* ancestry_help() */

/*
 * Helper function for print_descendants()
 */

static void descendant_help(person_t *person, int max, int current_depth) {
  if (!person) {
    return;
  }

  if ((max != -1) && (current_depth > max)) {
    return;
  }

  char prefix[256] = "";

  if (current_depth > 0) {
    for (int i = 0; i < current_depth - 1; ++i) {
      strcat(prefix, "|  ");
    }
    strcat(prefix, "|- ");
  }

  printf("%s%s\n", prefix, person->name);

  person_t *child = person->first_child;
  while (child) {
    descendant_help(child, max, current_depth + 1);
    child = child->next_sibling;
  }
} /* descendant_help() */

/*
 * Helper function to find if a person is an ancestor of the other person
 */

static int is_ancestor(person_t *ancestor, person_t *dude) {
  if (!dude) return 0;
  if (dude == ancestor) return 1;
  return ((is_ancestor(ancestor, dude->father))
          || (is_ancestor(ancestor, dude->mother)));
} /* is_ancestor() */

/*
 * Helper function to compare cousins
 */

static int cousin_compare(const void *one, const void *two) {
  const person_t *cousin_one = *(const person_t **)one;
  const person_t *cousin_two = *(const person_t **)two;
  int final = 0;
  if (cousin_one->birth_year != cousin_two->birth_year) {
    final = cousin_one->birth_year - cousin_two->birth_year;
    return final;
  }
  return strcmp(cousin_one->name, cousin_two->name);
} /* cousin_compare() */

/*
 * Creates a new person and inserts them into the parent's list of sorted kids
 * Returns the new person created
 */

person_t *create_person(char *name, int birth_year,
                        person_t *dad, person_t *mom) {
  assert(name);
  assert(birth_year >= 0);

  person_t *new = malloc(sizeof(person_t));
  assert(new);
  new->name = malloc(strlen(name) + 1);
  assert(new->name);
  strcpy(new->name, name);

  new->first_child = NULL;
  new->next_sibling = NULL;
  new->mother = mom;
  new->birth_year = birth_year;
  new->father = dad;

  if (dad && mom) {
    person_t **curr = &(dad->first_child);
    while ((*curr != NULL) && ((*curr)->birth_year < birth_year)) {
      curr = &((*curr)->next_sibling);
    }
    new->next_sibling = *curr;
    *curr = new;
    mom->first_child = dad->first_child;
  }
  else if (dad) {
    person_t **curr = &(dad->first_child);
    while ((*curr != NULL) && ((*curr)->birth_year < birth_year)) {
      curr = &((*curr)->next_sibling);
    }
    new->next_sibling = *curr;
    *curr = new;
  }
  else if (mom) {
    person_t **curr = &(mom->first_child);
    while ((*curr != NULL) && ((*curr)->birth_year < birth_year)) {
      curr = &((*curr)->next_sibling);
    }
    new->next_sibling = *curr;
    *curr = new;
  }
  return new;
} /* create_person() */

/*
 * Returns the mom or dad of the specified person
 */

person_t *get_parent(person_t *dude, enum parent type) {
  assert(dude);
  assert((type == FATHER) || (type == MOTHER));
  if (type == FATHER) {
    return dude->father;
  }
  else {
    return dude->mother;
  }
} /* get_parent() */


/*
 * This function finds the closest common ancestor given two people
 * in a family, and returns that ancestor
 */

person_t *get_common_ancestor(person_t *dude1, person_t *dude2) {
  assert (dude1);
  assert(dude2);

  if (dude1 == dude2) return dude2;
  if (is_ancestor(dude1, dude2)) return dude1;
  if (is_ancestor(dude2, dude1)) return dude2;

  person_t *dude1_dad = get_parent(dude1, FATHER);
  person_t *dude1_mom = get_parent(dude1, MOTHER);
  person_t *person = NULL;
  if (dude1_dad) {
    person = get_common_ancestor(dude1_dad, dude2);
    if (person) {
      return person;
    }
  }
  if (dude1_mom) {
    person = get_common_ancestor(dude1_mom, dude2);
    if (person) {
      return person;
    }
  }
  person_t *dude2_dad = get_parent(dude2, FATHER);
  person_t *dude2_mom = get_parent(dude2, MOTHER);
  if (dude2_dad) {
    person = get_common_ancestor(dude1, dude2_dad);
    if (person) {
      return person;
    }
  }
  if (dude2_mom) {
    person = get_common_ancestor(dude1, dude2_mom);
    if (person) {
      return person;
    }
  }
  return NULL;
} /* get_common_ancestor() */

/*
 * Prints a person's ancestry by rescrusively accessing the ancestry tree
 * based on the given depth
 */

void print_ancestry(person_t *dude, int depth) {
  assert(dude);
  assert(depth >= -1);

  ancestry_help(dude, depth, 0);
} /* print_ancestry() */

/*
 * Print a person's decendants recursively up to asked depth
 */

void print_descendants(person_t *dude, int depth) {
  assert(dude);
  assert(depth >= -1);
  descendant_help(dude, depth, 0);
} /* print_descendants() */

/*
 * Finds a person'a ancestors and find and reeturn the oldest one
 * based on birth year, and then lexigraphically if that's tied
 */

person_t *find_oldest_ancestor(person_t *person) {
  assert(person);
  person_t *old = NULL;
  person_t *father_side = NULL;
  person_t * mother_side = NULL;
  if (person->father) {
    father_side = find_oldest_ancestor(person->father);
  }
  if (person->mother) {
    mother_side = find_oldest_ancestor(person->mother);
  }

  if (person->father) {
    if ((old == NULL) || ((person->father->birth_year) < (old->birth_year))
        || ((person->father->birth_year == old->birth_year)
        && (strcmp(person->father->name, old->name) < 0 ))) {
      old = person->father;
    }
  }

  if (person->mother) {
    if ((old == NULL) || ((person->mother->birth_year) < (old->birth_year))
        || (((person->mother->birth_year) == (old->birth_year)) &&
        ((strcmp(person->mother->name, old->name)) < 0))) {
      old = person->mother;
    }
  }
  if (father_side != NULL) {
    if ((old == NULL) || (father_side->birth_year < old->birth_year) ||
       ((father_side->birth_year == old->birth_year) &&
       (strcmp(father_side->name, old->name) < 0))) {
      old = father_side;
    }
  }
  if (mother_side != NULL) {
    if ((old == NULL) || (mother_side->birth_year < old->birth_year) ||
       ((mother_side->birth_year == old->birth_year)
       && (strcmp(mother_side->name, old->name) < 0))) {
      old = mother_side;
    }
  }
  return old;
} /* find_oldest_ancestor() */

/*
 * Sort an array of person's cousins and return it by birth year and name
 */

person_t **get_cousins(person_t *person, int *amount) {
  assert(amount);
  assert(person);
  *amount = 0;

  person_t **cousins = NULL;
  int cap = 0;
  person_t *parents[] = {person->father, person->mother};

  for (int a = 0; a < 2; a++) {
    person_t *parent = parents[a];
    if (parent == NULL) {
      continue;
    }

    person_t *grandparents[] = {parent->father, parent->mother};
    for (int b = 0; b < 2; b++) {
      person_t *grandparent = grandparents[b];
      if (grandparent == NULL) {
        continue;
      }
      person_t *sibling = grandparent->first_child;
      while (sibling) {
        if (parent != sibling) {
          person_t *child = sibling->first_child;
          while (child) {
            int dup = 0;
            for (int a = 0; a < *amount; a++) {
              if (cousins[a] == child) {
                dup = 1;
                break;
              }
            }
            if (!dup) {
              if (*amount == cap) {
                if (cap == 0) {
                  cap = 1;
                }
                else {
                  cap = 2 * cap;
                }
                person_t **temp = realloc(cousins, cap * sizeof(person_t *));
                assert(temp);
                cousins = temp;
              }
              cousins[*amount] = child;
              (*amount) = (*amount) + 1;
            }
            child = child->next_sibling;
          }
        }
        sibling = sibling->next_sibling;
      }
    }
  }

  if (*amount > 0) {
    if (*amount < cap) {
      person_t **t = realloc(cousins, (*amount) * sizeof(person_t *));
      assert(t);
      cousins = t;
    }
    qsort(cousins, *amount, sizeof(person_t *), cousin_compare);
  }
  else {
    free(cousins);
    cousins = NULL;
  }

  return cousins;
} /* get_cousins() */

/*
 * Delete a family tree, free memory and update parent pointers to NULL
 */

void delete_tree(person_t **root) {
  assert(root);
  assert(*root);

  person_t *curr = *root;

  person_t *child = curr->first_child;
  while (child) {
    if (child->father == curr) {
      child->father = NULL;
    }
    if (child->mother == curr) {
      child->mother = NULL;
    }
    child = child->next_sibling;
  }
  if (curr->next_sibling) {
    person_t *sib = curr->next_sibling;
    curr->next_sibling = NULL;
    delete_tree(&sib);
  }

  if (curr->father) {
    if (curr->father->first_child == curr) {
      curr->father->first_child = NULL;
      person_t *temp = curr->father;
      curr->father = NULL;
      delete_tree(&temp);
    }
    else {
      curr->father = NULL;
    }
  }
  if (curr->mother) {
    if (curr->mother->first_child == curr) {
      curr->mother->first_child = NULL;
      person_t *temp = curr->mother;
      curr->mother = NULL;
      delete_tree(&temp);
    }
    else {
      curr->mother = NULL;
    }
  }
  free(curr->name);
  free(curr);
  *root = NULL;
} /* delete_tree() */
