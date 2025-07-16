/*
 * Homework 8
 * Aneeshkrishna Parthasarathy
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw8.h"

#include <assert.h>
#include <malloc.h>
#include <string.h>

/*
 * helper function - frees linked list of subs
 */

static void free_substance_list(substance_t *head) {
  while (head != NULL) {
    substance_t *sub = head;
    head = head->next;
    free(sub->name);
    free(sub->origin);
    free(sub);
  }
} /* free_substance_list() */

/*
 * Initializes a substance_t according to the name
 * origin and potency mentioned
 */

substance_t *create_substance(char *substance_name, char *origin,
                              double potency) {
  assert(potency >= 0);
  assert(substance_name);
  assert(origin);

  substance_t *substance = malloc(sizeof(substance_t));
  assert(substance);
  substance->name = malloc(strlen(substance_name) + 1);

  assert(substance->name);
  strcpy(substance->name, substance_name);
  substance->origin = malloc(strlen(origin) + 1);

  assert(substance->origin);
  strcpy(substance->origin, origin);

  substance->potency = potency;
  substance->next = NULL;
  return substance;
} /* create_substance() */

/*
 * Initializes a potion_t according to the name and
 * effect we are given
 */

potion_t *create_potion(char *potion_name, char *effect_pattern) {
  assert(potion_name);
  assert(effect_pattern);
  char *charecter = effect_pattern;
  while (*charecter) {
    assert((*charecter == '*') || (*charecter == '+')
           || (*charecter == '@'));
    charecter = charecter + 1;
  }
  potion_t *potion = malloc(sizeof(potion_t));
  assert(potion);

  potion->name = malloc(strlen(potion_name) + 1);
  assert(potion->name);
  strcpy(potion->name, potion_name);

  potion->effect_pattern = malloc(strlen(effect_pattern) + 1);
  assert(potion->effect_pattern);
  strcpy(potion->effect_pattern, effect_pattern);

  potion->total_potency = 0.0;
  potion->substance_list = NULL;
  potion->next = NULL;

  return potion;
} /* create_potion() */

/*
 * Adds a substances to the mentioned potion substance list
 * Maintains a non-increasing order of potency
 */

int add_substance(potion_t *potions, char *potion_name,
                  substance_t *substance) {
  assert(potions);
  assert(potion_name);
  assert(substance);

  potion_t *potion = potions;
  while ((potion) && (strcmp(potion->name, potion_name) != 0)) {
    potion = potion->next;
  }

  if (!potion) {
    return NOT_FOUND;
  }

  substance_t *sub = potion->substance_list;

  while (sub) {
    if (strcmp(sub->name, substance->name) == 0) {
      return INVALID_MOVE;
    }
    sub = sub->next;
  }

  substance_t **head = &potion->substance_list;
  substance_t *previous = NULL;
  substance_t *current = *head;

  while ((current) && ((current->potency >= substance->potency))) {
    previous = current;
    current = current->next;
  }

  if (previous) {
    previous->next = substance;
  }
  else {
    *head = substance;
  }

  substance->next = current;
  potion->total_potency = potion->total_potency + substance->potency;
  return SUCCESS;
} /* add_substance() */

/*
 * Removes the specified substance from potion's substance list
 */

substance_t *remove_substance(potion_t *potion, substance_t *substance) {
  assert(potion);
  assert(substance);

  substance_t *current = potion->substance_list;
  substance_t *previous = NULL;

  while ((current) && (current != substance)) {
    previous = current;
    current = current->next;
  }

  if (!current) {
    return NULL;
  }

  if (previous) {
    previous->next = current->next;
  }
  else {
    potion->substance_list = current->next;
  }

  current->next = NULL;
  potion->total_potency = potion->total_potency - current->potency;
  return current;
} /* remove_substance() */

/*
 * Moves substance from one potion to another
 * Updates both potion substance list
 */

int move_substances(potion_t *potions, char *from_name, char *to_name,
                    substance_t *substance) {
  assert(potions);
  assert(from_name);
  assert(to_name);
  assert(substance);

  potion_t *from = NULL;
  potion_t *to = NULL;
  potion_t *potion = potions;

  while (potion) {
    if ((!from) && (strcmp(potion->name, from_name) == 0)) {
      from = potion;
    }
    if ((!to) && (strcmp(potion->name, to_name) == 0)) {
      to = potion;
    }
    if ((from) && (to)) {
      break;
    }
    potion = potion->next;
  }

  if ((!from) || (!to)) {
    return NOT_FOUND;
  }

  substance_t *sub = from->substance_list;
  while ((sub) && (sub != substance)) {
    sub = sub->next;
  }
  if (!sub) {
    return NOT_FOUND;
  }
  sub = to->substance_list;
  while (sub) {
    if (strcmp(sub->name, substance->name) == 0) {
      return INVALID_MOVE;
    }
    sub = sub->next;
  }

  substance_t *rem = remove_substance(from, substance);
  assert(rem);

  substance_t **head = &to->substance_list;
  substance_t *current = *head;
  substance_t *previous = NULL;
  while ((current) && (current->potency >= rem->potency)) {
    previous = current;
    current = current->next;
  }
  if (previous) {
    previous->next = rem;
  }
  else {
    *head = rem;
  }
  rem->next = current;
  to->total_potency = to->total_potency + rem->potency;
  return SUCCESS;
} /* move_substances() */

/*
 * Removes and returns all substances from the specified origin
 */

substance_t *substance_source(potion_t *potions, char *origin) {
  assert(potions);
  assert(origin);
  substance_t *final = NULL;
  potion_t *pot = potions;

  while (pot) {
    substance_t **current = &pot->substance_list;

    while (*current) {
      substance_t *sub = *current;

      if (strcmp(sub->origin, origin) == 0) {
        *current = sub->next;
        sub->next = NULL;
        pot->total_potency = pot->total_potency - sub->potency;

        substance_t **fin = &final;
        while ((*fin) && ((*fin)->potency >= sub->potency)) {
          fin = &(*fin)->next;
        }

        sub->next = *fin;
        *fin = sub;
      }
      else {
        current = &(*current)->next;
      }
    }
    pot = pot->next;
  }
  return final;
} /* substance_source() */

/*
 * Returns the potion with most substances
 * Ties are breaked by total potency and list order
 */

potion_t *highest_substance_potion(potion_t *potions) {
  assert(potions);
  potion_t *maximum_potion = NULL;
  double minimum_potency = 10000;
  int maximum = -1;
  potion_t *pot = potions;

  while (pot) {
    int counter = 0;
    substance_t *sub = pot->substance_list;

    while (sub) {
      counter = counter + 1;
      sub = sub->next;
    }
    if ((counter > maximum) ||
       ((counter == maximum) && (pot->total_potency < minimum_potency))) {
      maximum = counter;
      maximum_potion = pot;
      minimum_potency = pot->total_potency;
    }

    pot = pot->next;
  }
  return maximum_potion;
} /* highest_substance_potion() */

/*
 * Deallocates and removes substances with potency that exceeds
 * the specified threshold
 */

int remove_potent_substances(potion_t *potions, char *effect_pattern,
                             double max_potency) {
  assert(max_potency >= 0);
  assert(potions);
  assert(effect_pattern);

  int found = 0;
  potion_t *pot = potions;

  while (pot) {
    if (strcmp(pot->effect_pattern, effect_pattern) == 0) {
      substance_t **current = &pot->substance_list;
      while (*current) {
        substance_t *sub = *current;
        if (sub->potency > max_potency) {
          *current = sub->next;
          pot->total_potency -= sub->potency;
          free(sub->name);
          free(sub->origin);
          free(sub);
          found = 1;
        }
        else {
          current = &(*current)->next;
        }
      }
    }
    pot = pot->next;
  }
  if (!found) {
    return NOT_FOUND;
  }
  return SUCCESS;
} /* remove_potent_substances() */

/*
 * Deallocates and removes potions with the specified dominant effect
 */

int purify_potions(potion_t **potions, char effect) {
  assert(potions);
  assert(*potions);
  assert ((effect == '+') || (effect == '*') || (effect == '@'));

  int counter = 0;
  potion_t *current = *potions;
  potion_t *previous = NULL;

  while (current) {
    int at = 0;
    int asterik = 0;
    int plus = 0;
    for (size_t a = 0; a < strlen(current->effect_pattern); a++) {
      char charecter = current->effect_pattern[a];
      if (charecter == '@') {
        at = at + 1;
      }
      else if (charecter == '*') {
        asterik = asterik + 1;
      }
      else if (charecter == '+') {
        plus = plus + 1;
      }
    }

    char dom = '0';
    if ((at >= asterik) && (at >= plus)) {
      dom = '@';
    }
    else if ((asterik >= at) && (asterik >= plus)) {
      dom = '*';
    }
    else {
      dom = '+';
    }
    if (dom == effect) {
      potion_t *to_remove = current;
      if (previous == NULL) {
        *potions = current->next;
        current = *potions;
      }
      else {
        previous->next = current->next;
        current = previous->next;
      }
      free(to_remove->name);
      free(to_remove->effect_pattern);
      free_substance_list(to_remove->substance_list);
      free(to_remove);
      counter = counter + 1;
    }
    else {
      previous = current;
      current = current->next;
    }
  }
  if (counter == 0) {
    return NOT_FOUND;
  }
  return counter;
} /* purify_potions() */

/*
 * Deallocates and removes potions which contain substances from
 * specified cursed origion
 */

int cursed_potions(potion_t **potions, char *cursed_origin) {
  assert(potions);
  assert(*potions);
  assert(cursed_origin);
  int counter = 0;
  potion_t **current = potions;
  while (*current) {
    potion_t *pot = *current;
    int found = 0;
    for (substance_t *sub = pot->substance_list;
         sub && !found; sub = sub->next) {
      found = (strcmp(sub->origin, cursed_origin) == 0);
    }
    if (found != 0) {
      *current = pot->next;
      substance_t *sub = pot->substance_list;
      while (sub) {
        substance_t *next = sub->next;
        free(sub->name);
        free(sub->origin);
        free(sub);
        sub = next;
      }
      free(pot->name);
      free(pot->effect_pattern);
      free(pot);
      counter = counter + 1;
    }
    else {
      current = &(*current)->next;
    }
  }
  if (counter == 0) {
    return NOT_FOUND;
  }
  return counter;
} /* cursed_potions() */

