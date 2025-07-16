#ifndef HW6_H
#define HW6_H

/*
 * hw6.h - Homework 6 header file
 * CS 240, Spring 2025
 * Purdue University
 */

/* Constant definitions */


#define MAX_USERS     (500)
#define MAX_NAME_SIZE (25)
#define MAX_KEY_SIZE  (30)
#define MAX_BUF_SIZE  (100)
#define MAX_CONTACTS  (10)

typedef struct user {
    char username[MAX_NAME_SIZE];
    char encryption_key[MAX_KEY_SIZE];
    char contacts[MAX_CONTACTS][MAX_NAME_SIZE];
    int network_speeds[MAX_CONTACTS];
} user_t;


/* Function prototypes */

int read_users(char *);
int find_overloaded_nodes(void);
int encryption_key_strength(char *username);

/* Global variables */

extern int g_user_count;
extern user_t g_user_array[MAX_USERS];

/* Error codes */

#define FILE_READ_ERR      (-1)
#define BAD_RECORD         (-2)
#define TOO_MUCH_DATA      (-3)
#define NO_DATA            (-4)
#define NOT_FOUND          (-5)
#define DUPLICATE_NAMES    (-6)

#endif // HW6_H
