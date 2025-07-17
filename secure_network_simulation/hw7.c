/*
 * Homework 7
 * Aneeshkrishna Parthasarathy
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw7.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int g_user_count = 0;
user_t g_user_array[MAX_USERS] = {0};
user_t *g_relays[MAX_RELAYS] =  {0};

/*
 * read the list of usesrs from in_file, stores in global user array
 * updates global user count and handles input errors accordingly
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
 * Links each user's contacts, populates contact pointer array
 * with user structures from global user array
 */

int connect_users() {
  if (g_user_count == 0) {
    return NO_DATA;
  }
  for (int a = 0; a < g_user_count; a++) {
    user_t *current = &g_user_array[a];
    for (int b = 0; b < MAX_CONTACTS; b++) {
      if (current -> contacts[b][0] == '\0') {
        current->contact_ptrs[b] = NULL;
      }
      else {
        for (int c = 0; c < g_user_count; c++) {
          if (strcmp(current->contacts[b], g_user_array[c].username) == 0) {
            current->contact_ptrs[b] = &g_user_array[c];
            break;
          }
        }
        if (current->contact_ptrs[b] == NULL) {
          return NOT_FOUND;
        }
      }
    }
  }
  return SUCCESS;
} /* connect_users() */

/*
 * creates relay path from sender to receiver
 * finds next contact with highest network speed and stores
 * it in global relays array
 */

int populate_relays(user_t *sender, user_t *receiver) {
  assert(sender != NULL);
  assert(receiver != NULL);
  assert(sender != receiver);

  if (g_user_count == 0) {
    return NO_DATA;
  }

  int found_sender = 0;
  int found_receiver = 0;
  for (int a = 0; a < g_user_count; ++a) {
    if (&g_user_array[a] == sender) {
      found_sender = 1;
    }
    if (&g_user_array[a] == receiver) {
      found_receiver = 1;
    }
  }

  if (found_sender == 0) return NOT_FOUND;
  if (found_receiver == 0) return NOT_FOUND;

  for (int a = 0; a < MAX_RELAYS; ++a) {
    g_relays[a] = NULL;
  }

  g_relays[0] = sender;
  int index = 0;
  user_t *current = sender;
  while (current != receiver) {
    int max = -1;
    user_t *next = NULL;
    char min[MAX_NAME_SIZE] = "";

    for (int a = 0; a < MAX_CONTACTS; a++) {
      if ((current->contact_ptrs[a] == NULL) ||
          (current->network_speeds[a] <= 0)) {
        continue;
      }
      int speed = current->network_speeds[a];
      user_t *user = current->contact_ptrs[a];
      if (((speed == max) && (strcmp(user->username, min) < 0)) ||
          (speed > max)) {
        max = speed;
        next = user;
        strncpy(min, user->username, MAX_NAME_SIZE);
        min[MAX_NAME_SIZE - 1] = '\0';
      }
    }

    if (next == NULL) {
      return NO_RELAYS;
    }

    index = index + 1;
    if (index >= MAX_RELAYS) {
      return NO_RELAYS;
    }

    g_relays[index] = next;
    current = next;

    if (current == receiver) break;
  }

  for (int a = index + 1; a < MAX_RELAYS; a++) {
    g_relays[a] = NULL;
  }
  return index + 1;
} /* populate_relays() */

/*
 * encrypts message using caesar cipher shift
 * which is based on relay's encryption key length
 */

int encrypt_message_through_relays(char *message, char *encrypted_message) {
  assert (message != NULL);
  assert (encrypted_message != NULL);

  if (g_user_count == 0) return NO_DATA;
  size_t length = strlen(message);
  if (length >= MAX_MESSAGE_SIZE) return INVALID_MESSAGE;
  int check_relays = 0;
  for (int a = 0; a < MAX_RELAYS; ++a) {
    if (g_relays[a] != NULL) {
      check_relays = 1;
      break;
    }
  }
  if (check_relays == 0) return NO_RELAYS;
  char buffer[MAX_MESSAGE_SIZE] = "";
  strcpy(buffer, message);
  for (int a = 0; (a < MAX_RELAYS) && (g_relays[a] != NULL); a++) {
    user_t *relay = g_relays[a];
    size_t key = strlen(relay->encryption_key);
    for (int b = 0; buffer[b] != '\0'; b++) {
      char charecter = buffer[b];
      if ((charecter >= 'a') && (charecter <= 'z')) {
        buffer[b] = (charecter - 'a' + key) % 26 + 'a';
      }
      else if ((charecter >= 'A') && (charecter <= 'Z')) {
        buffer[b] = (charecter - 'A' + key) % 26 + 'A';
      }
    }
  }
  strcpy(encrypted_message, buffer);
  return SUCCESS;
} /* encrypt_message_through_relays() */

/*
 * decrypts encrypted message through reversing caesar cipher shifts
 * processes relays in reverse order
 */

int decrypt_message_through_relays(char *encrypted_message,
                                   char *decrypted_message) {
  assert(encrypted_message != NULL);
  assert (decrypted_message != NULL);

  if (g_user_count == 0) {
    return NO_DATA;
  }

  size_t length = strlen(encrypted_message);

  if (length >= MAX_MESSAGE_SIZE) {
    return INVALID_MESSAGE;
  }

  int boolean = 0;
  for (int a = 0; a < MAX_RELAYS; a++) {
    if (g_relays[a] != NULL) {
      boolean = 1;
      break;
    }
  }

  if (boolean == 0) {
    return NO_RELAYS;
  }

  char buffer[MAX_MESSAGE_SIZE] = "";
  strcpy(buffer, encrypted_message);
  int index = -1;
  for (int a = 0; a < MAX_RELAYS; a++) {
    if (g_relays[a] != NULL) index = a;
  }

  for (int a = index; a >= 0; a--) {
    user_t *relay = g_relays[a];
    if (relay == NULL) continue;
    size_t key = strlen(relay->encryption_key);
    key = key % 26;
    int helper = 0;
    helper = (26 - key) % 26;
    for (int b = 0; buffer[b] != '\0'; b++) {
      char charecter = buffer[b];
      if ((charecter >= 'a') && (charecter <= 'z')) {
        buffer[b] = (charecter - 'a' + helper) % 26 + 'a';
      }
      else if ((charecter >= 'A') && (charecter <= 'Z')) {
        buffer[b] = (charecter - 'A' + helper) % 26 + 'A';
      }
    }
  }
  strcpy(decrypted_message, buffer);
  return SUCCESS;

} /* decrypt_message_through_relays() */

/*
 * checks user contacts, identifies and counts relays whose encryption
 * keys have the charaecter q more than 5 times, flags them as sus
 */

int find_suspicious_relays(user_t *user) {
  assert(user != NULL);
  if (g_user_count == 0) return NO_DATA;
  int exist = 0;
  for (int a = 0; a < g_user_count; a++) {
    if (&g_user_array[a] == user) {
      exist = 1;
      break;
    }
  }
  if (exist == 0) return NOT_FOUND;
  int counter = 0;
  for (int a = 0; a < MAX_CONTACTS; a++) {
    user_t *user_contact = user->contact_ptrs[a];
    if (user_contact == NULL) {
      continue;
    }
    int count = 0;
    for (int b = 0; user_contact->encryption_key[b] != '\0'; b++) {
      if (user_contact->encryption_key[b] == 'q') {
        count = count + 1;
      }
    }
    if (count > 5) {
      counter = counter + 1;
    }
  }
  return counter;
} /* find_suspicious_relays() */
