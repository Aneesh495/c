/*
 * Homework 13
 * Aneeshkrishna Parthasarathy
 * CS 240, Spring 2025
 * Purdue University
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "graphics.h"
#include "object.h"

object *read_object(const char *filename) {
  FILE *f = fopen(filename, "r");
  if (f == NULL) {
      return NULL;
  }
  object *obj = malloc(sizeof(object));
  if (!obj) {
    fclose(f);
    return NULL;
  }

  if (fscanf(f, "%*s %d %d", &obj->num_points, &obj->num_polygons) != 2) {
    free(obj);
    fclose(f);
    return NULL;
  }
  if ((obj->num_points <= 0) || (obj->num_polygons <= 0)) {
    free(obj);
    fclose(f);
    return NULL;
  }

  obj->points = malloc(obj->num_points * sizeof(point));

  if (!(obj->points)) {
    free(obj);
    fclose(f);
    return NULL;
  }

  int base = 0;
  int index = 0;

  double x = 0;
  double y = 0;
  double z = 0;

  if (fscanf(f, "%d %lf %lf %lf", &index, &x, &y, &z) != 4) {
    free(obj->points);
    free(obj);
    fclose(f);
    return NULL;
  }

  if (index == 0) {
    base = 0;
  }
  else if (index == 1) {
    base = 1;
  }
  else {
    free(obj->points);
    free(obj);
    fclose(f);
    return NULL;
  }

  obj->points[0].arr[0] = x;
  obj->points[0].arr[1] = y;
  obj->points[0].arr[2] = z;

  for (int a = 1; a < obj->num_points; a++) {
    int curr = 0;
    if (fscanf(f, "%d %lf %lf %lf", &curr, &x, &y, &z) != 4) {
      free(obj->points);
      free(obj);
      fclose(f);
      return NULL;
    }

    if (curr != base + a) {
      free(obj->points);
      free(obj);
      fclose(f);
      return NULL;
    }
    obj->points[a].arr[0] = x;
    obj->points[a].arr[1] = y;
    obj->points[a].arr[2] = z;
  }

  obj->polygons = malloc(obj->num_polygons * sizeof(polygon));
  if (!obj->polygons) {
    free(obj->points);
    free(obj);
    fclose(f);
    return NULL;
  }

  for (int a = 0; a < obj->num_polygons; a++) {
    char name[256] = "";
    char color[256] = "";
    int poly = 0;
    if (fscanf(f, "%255s %255s %d", name, color, &poly) != 3) {
      for (int b = 0; b < a; b++) {
        free(obj->polygons[b].point_arr);
      }
      free(obj->polygons);
      free(obj->points);
      free(obj);
      fclose(f);
        return NULL;
      }

      unsigned char r, g, b;
      name_to_rgb(color, &r, &g, &b);

      point **p_arr = malloc(poly * sizeof(point *));
      if (!p_arr) {
        for (int b = 0; b < a; b++) {
          free(obj->polygons[b].point_arr);
        }
        free(obj->polygons);
        free(obj->points);
        free(obj);
        fclose(f);
        return NULL;
      }
      for (int b = 0; b < poly; b++) {
        int og_index;
        if (fscanf(f, "%d", &og_index) != 1) {
          free(p_arr);
          for (int c = 0; c < a; c++) {
            free(obj->polygons[c].point_arr);
          }
          free(obj->polygons);
          free(obj->points);
          free(obj);
          fclose(f);
          return NULL;
        }
        int adjusted = og_index - base;
        if (adjusted < 0 || adjusted >= obj->num_points) {
          free(p_arr);
          for (int c = 0; c < a; c++) {
            free(obj->polygons[c].point_arr);
          }
          free(obj->polygons);
          free(obj->points);
          free(obj);
          fclose(f);
          return NULL;
        }
      p_arr[b] = &obj->points[adjusted];
    }
    obj->polygons[a].num_points = poly;
    obj->polygons[a].point_arr = p_arr;
    obj->polygons[a].r = r;
    obj->polygons[a].g = g;
    obj->polygons[a].b = b;
  }
  fclose(f);
  return obj;
}

void free_object(object *obj) {
  if (obj == NULL) {
    return;
  }

  for (int a = 0; a < obj->num_polygons; a++) {
    free(obj->polygons[a].point_arr);
  }

  free(obj->polygons);
  free(obj->points);
  free(obj);
} /* free_object() */
