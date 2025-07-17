/*
 * Homework 12
 * Your Name
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw12.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Function to print the internal data of a spellbook_t struct passed as a void
 * pointer to standard out.
 */

void print_spellbook(void *p) {
  spellbook_t *ptr = (spellbook_t *) p;
  assert(ptr && ptr->title);

  printf("Title: %s\nSpell Count: %d\nArcane Density: %.2f\n"
         "Year Written: %04d\n",
         ptr->title, ptr->spell_count, ptr->arcane_density, ptr->year_written);
} /* print_spellbook() */

/*
 * Function to print the internal data of an ai_core_t struct passed as a void
 * pointer to standard out.
 */

void print_ai_core(void *p) {
  ai_core_t *ptr = (ai_core_t *) p;
  assert(ptr && ptr->model_id);

  printf("Model ID: %s\nProcessor Speed: %.2f\nNumber of Algorithms: %d\n"
         "Firmware Version: %d\n",
         ptr->model_id, ptr->processor_speed, ptr->num_algorithms,
         ptr->firmware_version);
} /* print_ai_core() */

/*
 * Function to print a tree node by dynamically dispatching the print function
 * stored in the node on the data stored in the node
 */

void print_node(node_t *n_ptr) {
  assert(n_ptr && n_ptr->data && n_ptr->print);
  (n_ptr->print)(n_ptr->data);
} /* print_node() */

/*
 * Function to recursively print the tree using an in-order traversal
 */

void print_tree(node_t *root) {
  if (!root) {
    return;
  }
  print_tree(root->left_child);
  print_node(root);
  print_tree(root->right_child);
} /* print_tree() */

/*
 * Helper func - counts the number of nodes that match our find
 */

void count(node_t *one, void *find, int *num) {
  if (one == NULL) {
    return;
  }

  if (one->compare == NULL) {
    return;
  }

  if (one->compare(one->data, find) == 0) {
    (*num) = (*num) + 1;
  }

  count(one->left_child, find, num);
  count(one->right_child, find, num);
} /* count() */

/*
 * Helper func - collects the matching nodes into an array
 */

void arrayfy(node_t *one, void *find, node_t **arr, int *num) {
  if (one == NULL) {
    return;
  }

  if (one->compare == NULL) {
    return;
  }

  if (one->compare(one->data, find) == 0) {
    arr[(*num)++] = one;
  }

  arrayfy(one->left_child, find, arr, num);
  arrayfy(one->right_child, find, arr, num);
} /* arrayfy() */

/*
 * Allocates memory for and initializes new tree node
 * with the data we're given
 */

void create_node(node_t **pointer, void *data, void (*print)(void *),
                 void (*delete)(void **), int (*compare)(void*, void*)) {
  assert(pointer);
  assert(*pointer == NULL);

  assert(data);
  assert(print);

  assert(delete);
  assert(compare);

  *pointer = malloc(sizeof(node_t));
  assert(*pointer);

  (*pointer)->data = data;
  (*pointer)->print = print;

  (*pointer)->delete = delete;
  (*pointer)->compare = compare;

  (*pointer)->right_child = NULL;
  (*pointer)->left_child = NULL;
} /* create_node() */

/*
 * Frees a node and its data, effectively deleting it
 */

void delete_node(node_t **pointer) {
  assert(pointer);
  assert(*pointer);

  node_t *node = *pointer;
  assert(node->right_child == NULL);
  assert(node->left_child == NULL);

  if (node->delete != NULL) {
    node->delete(&node->data);
  }

  free(node);
  *pointer = NULL;
} /* delete_node() */

/*
 * Inserts a node into a tree
 * (based on our compare callback func)
 */

void insert_node(node_t **root, node_t *new) {
  assert(root);
  assert(new);

  if (*root == NULL) {
    *root = new;
    return;
  }

  int compare = 0;
  compare = (*root)->compare((*root)->data, new->data);

  if (compare < 0) {
    insert_node(&(*root)->right_child, new);
  }
  else {
    insert_node(&(*root)->left_child, new);
  }
} /* insert_node() */

/*
 * Finds any nodes that match our find and returns them
 * in an array
 */

node_t **find_nodes(node_t *root, void *find, int *number) {
  assert(root);
  assert(find);
  assert(number);

  int found = 0;
  count(root, find, &found);

  node_t **arr = NULL;
  if (found > 0) {
    arr = malloc(found * sizeof(node_t *));
    assert(arr);

    int found2 = 0;
    arrayfy(root, find, arr, &found2);
  }

  *number = found;
  return arr;
} /* find_nodes() */

/*
 * Deletes a whole tree using the node's delete callback func
 */

void delete_tree(node_t **root) {
  assert(root);
  if (*root == NULL) {
    return;
  }

  delete_tree(&(*root)->left_child);
  delete_tree(&(*root)->right_child);
  delete_node(root);
} /* delete_tree() */

/*
 * Removes a certain nodes from tree
 * and handles child nodes
 */

void remove_node(node_t **root, node_t *find) {
  assert(root);
  assert(*root);
  assert(find);
} /* remove_node() */

/*
 * Allocates memory for and initailzies a new spellbook
 * based on the given parameters
 */

void create_spellbook(void **data, const char *title, int number,
                      float density, int year) {
  assert(data);
  assert(*data == NULL);
  assert(title);

  spellbook_t *spell = malloc(sizeof(spellbook_t));
  assert(spell);

  int index = 0;
  index = strlen(title) + 1;

  spell->title = malloc(index);
  assert(spell->title);
  strncpy(spell->title, title, index);
  spell->title[index - 1] = '\0';

  spell->arcane_density = density;
  spell->spell_count = number;
  spell->year_written = year;

  *data = spell;
} /* create_spellbook() */

/*
 * Frees (and by extenstion deletes) a spellbook's title
 * and the spellbook itself
 */

void delete_spellbook(void **data) {
  assert(data);
  assert(*data);
  spellbook_t *spell = (spellbook_t *)*data;

  free(spell->title);
  free(spell);

  *data = NULL;
} /* delete_spellbook() */

/*
 * Compares two spellbooks using the given potency formula
 */

int compare_spellbooks(void *one, void *two) {
  assert(one);
  assert(two);

  spellbook_t *a = (spellbook_t *)one;
  spellbook_t *b = (spellbook_t *)two;

  float a_one = 0.0;
  float b_two = 0.0;

  a_one = (a->arcane_density * a->spell_count)
                / (CURRENT_YEAR - a->year_written + 1);
  b_two = (b->arcane_density * b->spell_count)
                / (CURRENT_YEAR - b->year_written + 1);

  if (a_one > b_two) {
    return 1;
  }
  else if (a_one < b_two) {
    return -1;
  }
  else {
    return 0;
  }
} /* compare_spellbooks() */

/*
 * Allocates memory for and initalizes an ai core
 * based on the given parameters
 */

void create_ai_core(void **data, const char *id, float speed,
                    int algo, int firmware) {
  assert(data);
  assert(*data == NULL);
  assert(id);

  ai_core_t *ai = malloc(sizeof(ai_core_t));
  assert(ai);

  int index = 0;
  index = strlen(id) + 1;

  ai->model_id = malloc(index);
  assert(ai->model_id);
  strncpy(ai->model_id, id, index);
  ai->model_id[index - 1] = '\0';

  ai->num_algorithms = algo;
  ai->processor_speed = speed;
  ai->firmware_version = firmware;

  *data = ai;
} /* create_ai_core() */

/*
 * Frees (and by extenstion delets) an ai core
 */

void delete_ai_core(void **data) {
  assert(data);
  assert(*data);

  ai_core_t *ai = (ai_core_t *)*data;

  free(ai->model_id);
  free(ai);
  *data = NULL;
} /* delete_ai_core() */

/*
 * Compares AI cores using the processing formula
 */

int compare_ai_cores(void *one, void *two) {
  assert(one);
  assert(two);

  ai_core_t *a = (ai_core_t *)one;
  ai_core_t *b = (ai_core_t *)two;

  float a_one = 0.0;
  float b_two = 0.0;

  a_one = (a->processor_speed * a->num_algorithms)
           / (CURRENT_YEAR - a->firmware_version + 1);
  b_two = (b->processor_speed * b->num_algorithms)
           / (CURRENT_YEAR - b->firmware_version + 1);

  if (a_one > b_two) {
    return 1;
  }
  else if (a_one < b_two) {
    return -1;
  }
  else {
    return 0;
  }
} /* compare_ai_cores() */
