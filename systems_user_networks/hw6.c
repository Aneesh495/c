/*
 * Homework 6
 * Aneeshkrishna Parthasarathy
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw6.h"

#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//initialize global variables
int g_user_count = 0;
user_t g_user_array[MAX_USERS] = {0};

/*
 * Reads a list of users from the input file
 */

int read_users(char *in_file) {
  int count = 0;
  //assert that input file exists
  assert(in_file != NULL);

  //open input file to read
  FILE *pointer = fopen(in_file, "r");
  if (pointer == NULL) return FILE_READ_ERR;

  // Check if the file is empty
  char buffer[100] = {0};
  if (fscanf(pointer, "%99s", buffer) == EOF) {
    //if EOF is achieved instantly, then there is no data
    fclose(pointer);
    return NO_DATA;
  }
  rewind(pointer);

  while (1) {
    char username[MAX_NAME_SIZE] = "";
    char key[MAX_KEY_SIZE] = "";

    // Read username and encryption key
    int read = fscanf(pointer, "%24[^$]$%99[^$]$", username, key);
    if (read == EOF) {
      break;
    }

    if (read != 2) {
      fclose(pointer);
      return BAD_RECORD;
    }

    // ensure there are no duplicate usernames
    for (int a = 0; a < count; a++) {
      if (strncmp(g_user_array[a].username, username, MAX_NAME_SIZE) == 0) {
        fclose(pointer);
        return DUPLICATE_NAMES;
      }
    }
    // for each iteration of the while loop
    // check that count doesn't exceed MAX_USERS
    if (count >= MAX_USERS) {
      fclose(pointer);
      return TOO_MUCH_DATA;
    }

    //create new "temp" user
    user_t temp = {0};
    strcpy(temp.username, username);
    strncpy(temp.encryption_key, key, MAX_KEY_SIZE - 1);
    temp.encryption_key[MAX_KEY_SIZE - 1] = '\0';

    //read the contacts
    char word = fgetc(pointer);
    if (word == '\n') {
      g_user_array[count] = temp;
      count++;
      continue;
    }
    else if (word == EOF) {
      g_user_array[count] = temp;
      count++;
      break;
    }
    else {
      ungetc(word, pointer);
    }

    int c_in = 0;
    for (int a = 0; a < MAX_CONTACTS; a++) {
      char contact[MAX_NAME_SIZE] = "";
      int n_speed = 0;

      //store the contact and network speed in
      //contact and n_speed variables
      int read = fscanf(pointer, "|%24[^+]+%d", contact, &n_speed);
      if (read != 2) {
        //something is wrong if we can't read 2 elements
        //so return bad record
        fclose(pointer);
        return BAD_RECORD;
      }

      // make sure that the contact name is proper
      if ((strlen(contact) >= MAX_NAME_SIZE) || (strlen(contact) == 0)) {
        fclose(pointer);
        return BAD_RECORD;
      }

      // check to ensure speed isn't 0 or negative
      if (n_speed <= 0) {
        fclose(pointer);
        return BAD_RECORD;
      }
      //if MAX_CONTACTS is exceeded, there is an error
      c_in = c_in + 1;
      if (c_in > MAX_CONTACTS) {
        fclose(pointer);
        return BAD_RECORD;
      }

      //store the contact
      strcpy(temp.contacts[c_in - 1], contact);
      temp.network_speeds[c_in - 1] = n_speed;
      word = fgetc(pointer);

      if (word == '\n') {
        break;
      }
      else {
        ungetc(word, pointer);
      }
    }

    g_user_array[count] = temp;
    count++;
  }

  fclose(pointer);

  // check for proper contacts
  for (int a = 0; a < count; a++) {
    for (int b = 0; b < MAX_CONTACTS; b++) {
      if (g_user_array[a].contacts[b][0] != '\0') {
        int checker = 0;
        for (int c = 0; c < count; c++) {
          if (strcmp(g_user_array[a].contacts[b],
              g_user_array[c].username) == 0) {
            checker = 1;
            break;
          }
        }
        if (checker == 0) {
          return NOT_FOUND;
        }
      }
    }
  }

  g_user_count = count;
  if (count == 0) {
    return NO_DATA;
  }
  else {
    return count;
  }
} /* read_users() */

/*
 * Finds nodes that have atleast 2 outgoing connections and 2
 * incoming connections
 */

int find_overloaded_nodes() {
  //ensure there are users in the array
  if (g_user_count == 0) {
    return NO_DATA;
  }

  for (int i = 0; i < g_user_count; i++) {
    for (int j = i + 1; j < g_user_count; j++) {
      if (strcmp(g_user_array[i].username,
          g_user_array[j].username) == 0) {
        return DUPLICATE_NAMES;
      }
    }
  }

  int overload = 0;

  //check if contacts in contact list exist in g_user_array
  for (int a = 0; a < g_user_count; a++) {
    for (int b = 0; b < MAX_CONTACTS; b++) {
      if (g_user_array[a].contacts[b][0] != '\0') {
        int found = 0;
        for (int c = 0; c < g_user_count; c++) {
          if (strcmp(g_user_array[a].contacts[b],
              g_user_array[c].username) == 0) {
            found = 1;
            break;
          }
        }
        if (found == 0) {
          //the contact doesn't exist so return NOT_FOUND
          return NOT_FOUND;
        }
      }
    }
  }

  //calculate overload nodes
  for (int c = 0; c < g_user_count; ++c) {
    user_t *user = &g_user_array[c];

    //count the amount of connections and calculate
    //the outgoing speed accordingly
    int o_count = 0;
    double o_sum = 0.0;
    for (int d = 0; d < MAX_CONTACTS; ++d) {
      if (user-> contacts[d][0] != '\0') {
        o_count = o_count + 1;
        o_sum += user -> network_speeds[d];
      }
    }

    //if the user has less than 2 outgoing
    //connections then continue
    if (o_count < 2) {
      continue;
    }

    //count incoming connections
    int i_count = 0;
    double i_sum = 0.0;
    for (int e = 0; e < g_user_count; ++e) {
      for (int f = 0; f < MAX_CONTACTS; ++f) {
        if ((g_user_array[e].contacts[f][0] != '\0') &&
            (strcmp(g_user_array[e].contacts[f], user->username) == 0)) {
          i_count = i_count + 1;
          i_sum = i_sum + (g_user_array[e].network_speeds[f]);
        }
      }
    }

    //continue if user has less than 2 incoming connections
    if (i_count < 2) {
      continue;
    }

    //time to calculate average outgoing and average incmoing speed
    double o_avg = 0.0;
    double i_avg = 0.0;
    o_avg = (o_sum / o_count);
    i_avg = (i_sum / i_count);

    //check for node overload
    if (o_avg < (0.5 * i_avg)) {
      overload = overload + 1;
    }
  }

  //NOT_FOUND is there are no overloads
  if (overload == 0) {
    return NOT_FOUND;
  }

  return overload;
} /* find_overloaded_nodes() */

/*
 * Finds the strength of user's encryuption key
 * based on criterias such as repeated characters and
 * length of encryption key
 */

int encryption_key_strength(char *username) {
  assert(username != NULL);

  if (g_user_count == 0) {
    return NO_DATA;
  }

  //finds the user index
  int index = -1;
  for (int a = 0; a < g_user_count; a++) {
    if (strncmp(g_user_array[a].username, username, MAX_NAME_SIZE) == 0) {
      index = a;
      break;
    }
  }
  if (index == -1) {
    return NOT_FOUND;
  }

  //find the length of key
  char *encryption = g_user_array[index].encryption_key;
  if (strlen(encryption) < 8) {
    return 1;
  }

  for (char * a = encryption; * a; a++) {
    int counter = 0;
    for (char * b = encryption; * b; b++) {
      if (* a == * b) {
        counter = counter + 1;
      }
      if (counter > 4) {
        return 1;
      }
    }
  }
  return 0;
} /* encryption_key_strength() */
