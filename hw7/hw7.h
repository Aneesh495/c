#ifndef HW7_H
#define HW7_H

/*
 * hw7.h - Homework 7 header file
 * CS 240, Spring 2025
 * Purdue University
 */

/* Constant definitions */

#define MAX_USERS         (500)
#define MAX_NAME_SIZE     (25)
#define MAX_KEY_SIZE      (30)
#define MAX_BUF_SIZE      (100)
#define MAX_CONTACTS      (10)
#define MAX_RELAYS        (10)
#define MAX_MESSAGE_SIZE  (50)

typedef struct user {
    char username[MAX_NAME_SIZE];
    char encryption_key[MAX_KEY_SIZE];
    char contacts[MAX_CONTACTS][MAX_NAME_SIZE];
    int network_speeds[MAX_CONTACTS];
    struct user *contact_ptrs[MAX_CONTACTS];
} user_t;

/* Function Prototypes */

int read_users(char *);
int connect_users();
int populate_relays(user_t *, user_t *);
int encrypt_message_through_relays(char *, char *);
int decrypt_message_through_relays(char *, char *);
int find_suspicious_relays(user_t *);

/* Global variables */

extern int g_user_count;
extern user_t g_user_array[MAX_USERS];
extern user_t *g_relays[MAX_RELAYS];

/* Error codes */

#define SUCCESS            (0)
#define FILE_READ_ERR      (-1)
#define BAD_RECORD         (-2)
#define TOO_MUCH_DATA      (-3)
#define NO_DATA            (-4)
#define NOT_FOUND          (-5)
#define DUPLICATE_NAMES    (-6)
#define NO_RELAYS          (-7)
#define INVALID_MESSAGE    (-8)

#endif // HW7_H
