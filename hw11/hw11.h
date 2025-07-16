#ifndef HW11_H
#define HW11_H

/*
 * hw11.h - Homework 11 header file
 * CS 240, Spring 2025
 * Purdue University
 */

/* Structs */

typedef struct site_struct {
  char *site_name;
  struct site_struct *next_site;
  struct site_struct *prev_site;
} site_t;
typedef struct ring_struct {
  char *ring_name;
  site_t *site_list;
  struct ring_struct *left;
  struct ring_struct *right;
} ring_t;

/* Function prototypes */

ring_t *create_ring(char *);
void add_site_to_ring(ring_t *, char *);
void insert_ring(ring_t **, ring_t *);
int purge_small_rings(ring_t **, int);
int delete_dead_links(ring_t *, char *);
int total_surf_chain_length(ring_t *);
int scavenge_neighboring_rings(ring_t *, int);
void delete_network(ring_t **);

#endif // HW11_H
