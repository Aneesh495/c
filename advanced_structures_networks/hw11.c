/*
 * Homework 11
 * Aneeshkrishna Parthasarathy
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw11.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

/*
 * Helper function frees all sites
 */

void free_sites(site_t *sites) {
  if (sites == NULL) {
    return;
  }

  if (sites->next_site == sites) {
    free(sites->site_name);
    free(sites);
    return;
  }

  site_t *curr = sites;
  site_t *next = NULL;

  do {
    next = curr->next_site;
    free(curr->site_name);
    free(curr);
    curr = next;
  } while (curr != sites);
} /* free_sites() */

/*
 * Countes the number of sites in a ring, helper function
 */

int count_sites(const ring_t *ring) {
  if (ring == NULL) {
    return 0;
  }
  if (ring->site_list == NULL) {
    return 0;
  }

  site_t *curr = ring->site_list;
  int counter = 0;

  do {
    counter = counter + 1;
    curr = curr->next_site;
  } while (curr != ring->site_list);

  return counter;
} /* count_sites() */

/*
 * Helper function to delete the network based on root
 */

void delete_net(ring_t **root) {
  if (root == NULL) {
    return;
  }

  if (*root == NULL) {
    return;
  }

  delete_net(&(*root)->left);
  delete_net(&(*root)->right);

  free_sites((*root)->site_list);
  free((*root)->ring_name);

  free(*root);
  *root = NULL;
} /* delete_net() */

/*
 * Compares 2 sites and returns -1 if one < two
 * Returns 1 if two > one - helper function
 */

int compare_sites(site_t *one, site_t *two) {
  size_t a = 0;
  size_t b = 0;

  a = strlen(one->site_name);
  b = strlen(two->site_name);

  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }

  if ((strcmp(one->site_name, two->site_name)) == 0) {
    return 0;
  }
  else if ((strcmp(one->site_name, two->site_name)) > 0) {
    return 1;
  }
  else {
    return -1;
  }
} /* compare_sites() */

/*
 * Finds the minimum site given the start - helper function
 */

site_t *find_min(site_t *begin) {
  if (begin == NULL) {
    return NULL;
  }

  site_t *min = begin;
  site_t *curr = begin->next_site;

  while (curr != begin) {
    if (compare_sites(curr, min) == -1) {
      min = curr;
    }
    curr = curr->next_site;
  }

  return min;
} /* find_min() */

/*
 * Removes a site from ring - helper function
 */

void remove_site(ring_t *ring, site_t *site) {
  if (site == NULL) {
    return;
  }

  if (ring->site_list == NULL) {
    return;
  }

  site_t *next = site->next_site;
  site_t *prev = site->prev_site;

  prev->next_site = next;
  next->prev_site = prev;

  if (site == ring->site_list) {
    if (next == site) {
      ring->site_list = NULL;
    }
    else {
      ring->site_list = next;
    }
  }

  free(site->site_name);
  free(site);

  if (ring->site_list != NULL) {
    ring->site_list = find_min(ring->site_list);
  }
} /* remove_site() */

/*
 * Creates and initializes new web ring based on the name parameter
 * Allocates appropriate memory for ring
 */

ring_t *create_ring(char *ring_name) {
  assert(ring_name);

  ring_t *new = malloc(sizeof(ring_t));
  assert(new);

  new->ring_name = malloc(strlen(ring_name) + 1);
  assert(new->ring_name);
  strcpy(new->ring_name, ring_name);

  new->left = NULL;
  new->site_list = NULL;
  new->right = NULL;

  return new;
} /* create_ring() */

/*
 * Adds a new site to the ring's linked list and maintains the order
 */

void add_site_to_ring(ring_t *ring, char *site_name) {
  assert(ring);
  assert(site_name);

  site_t *new = malloc(sizeof(site_t));
  assert(new);

  new->site_name = malloc(strlen(site_name) + 1);
  assert(new->site_name);
  strcpy(new->site_name, site_name);

  if (ring->site_list == NULL) {
    new->next_site = new;
    new->prev_site = new;
    ring->site_list = new;
    return;
  }

  site_t *real_head = find_min(ring->site_list);
  site_t *curr = real_head;
  site_t *before = NULL;

  do {
    int compare = 0;
    compare = compare_sites(new, curr);
    if (compare == -1) {
      before = curr;
      break;
    }
    curr = curr->next_site;
  } while (curr != real_head);

  if (before == NULL) {
    before = real_head;
  }

  site_t *prev = before->prev_site;
  new->prev_site = prev;
  new->next_site = before;
  prev->next_site = new;
  before->prev_site = new;

  ring->site_list = find_min(real_head);
} /* add_site_to_ring() */

/*
 * Inserts a new ring sorted by ring name lexicographically
 */

void insert_ring(ring_t **root, ring_t *new_ring) {
  assert(root);
  assert(new_ring);

  if (*root == NULL) {
    *root = new_ring;
    return;
  }

  int compare = 0;
  compare = strcmp(new_ring->ring_name, (*root)->ring_name);

  if (compare < 0) {
    insert_ring(&(*root)->left, new_ring);
  }
  else {
    insert_ring(&(*root)->right, new_ring);
  }
} /* insert_ring() */

/*
 * Removes any rings with less than min_sites while
 * maintaining structure. Returns how many were removed
 */

int purge_small_rings(ring_t **root, int min_sites) {
  assert(root);
  assert(min_sites >= 0);

  if (*root == NULL) {
    return 0;
  }

  int counter = 0;
  counter = purge_small_rings(&(*root)->left, min_sites) +
                purge_small_rings(&(*root)->right, min_sites);

  int curr = 0;
  curr = count_sites(*root);

  if (curr >= min_sites) {
    return counter;
  }

  ring_t *delete = *root;
  free_sites (delete->site_list);

  if ((delete->left == NULL) && (delete->right == NULL)) {
    *root = NULL;
  }
  else if (delete->left == NULL) {
    *root = delete->right;
  }
  else if (delete->right == NULL) {
    *root = delete->left;
  }
  else {
    ring_t **next = &(delete->right);

    while ((*next)->left != NULL) {
      next = &(*next)->left;
    }

    ring_t *next2 = *next;
    *next = next2->right;
    next2->left = delete->left;
    next2->right = delete->right;
    *root = next2;
  }

  free(delete->ring_name);
  free(delete);
  counter = counter + 1;

  return counter;
} /* purge_small_rings() */

/*
 * Removes sites with the flag_word from all of the rings
 * Returns the amount of total sites that was deleted
 */

int delete_dead_links(ring_t *root, char *flag_word) {
  assert(root);
  assert(flag_word);

  int removed = 0;

  if (root->left != NULL) {
    removed = removed + delete_dead_links(root->left, flag_word);
  }
  if (root->right != NULL) {
    removed = removed + delete_dead_links(root->right, flag_word);
  }
  if (root->site_list == NULL) {
    return removed;
  }

  site_t *curr = root->site_list;
  site_t *begin = curr;
  site_t *site[1024] = {};
  int number = 0;

  do {
    int flag = 0;
    const char *hay = curr->site_name;
    const char *word = flag_word;

    while (*hay != '\0') {
      const char *h = hay;
      const char *n = word;
      while ((*h) && (*n) && (*h == *n)) {
        n = n + 1;
        h = h + 1;
      }
      if (*n == '\0') {
        flag = 1;
        break;
      }
      hay = hay + 1;
    }
    if (flag != 0) {
      site[number++] = curr;
    }
    curr = curr->next_site;
  } while ((curr != begin) && (number < 1024));

  for (int a = 0; a < number; a++) {
    site_t *s = site[a];
    site_t *prev = s->prev_site;
    site_t *next = s->next_site;
    prev->next_site = next;
    next->prev_site = prev;

    if (s == root->site_list) {
      if (next == s) {
        root->site_list = NULL;
      }
      else {
        root->site_list = next;
      }
    }

    free(s->site_name);
    free(s);
    removed = removed + 1;
  }

  if ((number > 0) && (root->site_list)) {
    site_t *new = find_min(root->site_list);
    root->site_list = new;
  }

  return removed;
} /* delete_dead_links() */

/*
 * Counts the amount of sites in all rings and returns the count
 */

int total_surf_chain_length(ring_t *root) {
  assert(root);
  int counter = 0;
  counter = count_sites(root);

  if (root->left != NULL) {
    counter = counter + total_surf_chain_length(root->left);
  }
  if (root->right != NULL) {
    counter = counter + total_surf_chain_length(root->right);
  }

  return counter;
} /* total_surf_chain_length() */

/*
 * Scanvenges to move sites from child rings to parent ring which
 * have less than min_sites
 */

int scavenge_neighboring_rings(ring_t *root, int min_sites) {
  assert(root);
  assert(min_sites >= 0);

  int final = 0;

  if (root->left != NULL) {
    final = final + scavenge_neighboring_rings(root->left, min_sites);
  }

  if (root->right != NULL) {
    final = final + scavenge_neighboring_rings(root->right, min_sites);
  }

  int counter = 0;
  counter = count_sites(root);

  if (counter >= min_sites) {
    return final;
  }

  ring_t *kid = NULL;

  int left = 0;
  int right = 0;

  if (root->left != NULL) {
    left = count_sites(root->left);
  }
  if (root->right != NULL) {
    right = count_sites(root->right);
  }

  if ((root->left != NULL) && (left >= right)) {
    kid = root->left;
  }
  else if (root->right != NULL) {
    kid = root->right;
  }
  else {
    return final;
  }

  int target = 0;
  int kids = 0;

  target = min_sites - counter;
  kids = count_sites(kid);

  if (kids - target < min_sites) {
    return final;
  }

  for (int a = 0; a < target; a++) {
    if (kid->site_list == NULL) {
      break;
    }

    site_t *small = find_min(kid->site_list);
    site_t *prev = small->prev_site;
    site_t *next = small->next_site;

    prev->next_site = next;
    next->prev_site = prev;

    if (small == kid->site_list) {
      if (next != small) {
        kid->site_list = next;
      }
      else {
        kid->site_list = NULL;
      }
    }

    if (kid->site_list) {
      kid->site_list = find_min(kid->site_list);
    }

    char *name = malloc(strlen(small->site_name) + 1);
    assert(name);
    strcpy(name, small->site_name);

    add_site_to_ring(root, name);

    free(name);
    free(small->site_name);
    free(small);
    final = final + 1;
  }
  return final;
} /* scavenge_neighboring_rings() */

/*
 * Deallocate the lists and sets the root to NULL
 */

void delete_network(ring_t **root) {
  assert(root);
  if (*root == NULL) {
    return;
  }

  delete_network(&(*root)->left);
  delete_network(&(*root)->right);

  free_sites((*root)->site_list);

  free((*root)->ring_name);
  free(*root);

  *root = NULL;
} /* delete_network() */
