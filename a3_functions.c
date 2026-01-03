/*****************
   Student Name 	= Naomi Sandarage
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include <time.h>
#include <ctype.h> 
#include "a3_nodes.h"
#include "a3_functions.h"

// Your solution goes here

/*
   Function that creates a new user and adds it to a sorted (ascending order) linked list at
   the proper sorted location. Return the head of the list.
*/

user_t *add_user(user_t *users, const char *username, const char *password){
    if (username == NULL || password == NULL) {
        return users;
    }

    char lower_name[30];
    size_t i = 0;
    while (i < sizeof(lower_name) - 1 && username[i] != '\0') {
        lower_name[i] = (char)tolower((unsigned char)username[i]);
        i++;
    }
    lower_name[i] = '\0';

    user_t *curr = users;
    while (curr != NULL) {
        if (strcmp(curr->username, lower_name) == 0) {
            return users;
        }
        curr = curr->next;
    }

    user_t *new_user = malloc(sizeof(user_t));
    if (new_user == NULL) {
        return users;
    }

    strncpy(new_user->username, lower_name, 29);
    new_user->username[29] = '\0';

    strncpy(new_user->password, password, 14);
    new_user->password[14] = '\0';

    new_user->friends = NULL;
    new_user->posts = NULL;
    new_user->next = NULL;

    if (users == NULL || strcmp(new_user->username, users->username) < 0) {
        new_user->next = users;
        return new_user;
    }

    user_t *prev = users;
    curr = users->next;

    while (curr != NULL && strcmp(new_user->username, curr->username) > 0) {
        prev = curr;
        curr = curr->next;
    }

    new_user->next = curr;
    prev->next = new_user;

    return users;
}

/*
   Function that searches if the user is available in the database 
   Return a pointer to the user if found and NULL if not found.
*/
user_t *find_user(user_t *users, const char *username){
    if (users == NULL || username == NULL) {
        return NULL;
    }

    char lower_name[30];
    size_t i = 0;
    while (i < sizeof(lower_name) - 1 && username[i] != '\0') {
        lower_name[i] = (char)tolower((unsigned char)username[i]);
        i++;
    }
    lower_name[i] = '\0';

    user_t *curr = users;
    while (curr != NULL) {
        if (strcmp(curr->username, lower_name) == 0) {
            return curr;
        }
        curr = curr->next;
    }

    return NULL;
}

/*
   Function that creates a new friend's node.
   Return the newly created node.
*/
friend_t *create_friend(const char *username){
   if (username == NULL){
      return NULL;
   }

   friend_t *new_friend = malloc(sizeof(friend_t));
   if (new_friend == NULL){
      return NULL;
   }

   size_t i = 0;
   while (i < sizeof(new_friend->username) - 1 && username[i] != '\0'){
      new_friend->username[i] = (char)tolower((unsigned char)username[i]);
      i++;
   }
   new_friend->username[i] = '\0';

   new_friend->next = NULL;

   return new_friend;
}

/*
   Function that links a friend to a user. The friend's name should be added into
   a sorted (ascending order) linked list.
*/
void add_friend(user_t *user, const char *friend){
   if (user == NULL || friend == NULL){
      return;
   }

   friend_t *new_friend = create_friend(friend);
   if (new_friend == NULL){
      return;
   }

   friend_t *head = user->friends;

   if (head == NULL || strcmp(new_friend->username, head->username) < 0){
      new_friend->next = head;
      user->friends = new_friend;
      return;
   }

   friend_t *prev = head;
   friend_t *curr = head->next;

   while (curr != NULL && strcmp(new_friend->username, curr->username) > 0){
      prev = curr;
      curr = curr->next;
   }

   new_friend->next = curr;
   prev->next = new_friend;
}

/*
   Function that removes a friend from a user's friend list.
   Return true of the friend was deleted and false otherwise.
*/
_Bool delete_friend(user_t *user, char *friend_name){
   if (user == NULL || friend_name == NULL || user->friends == NULL){
      return 0;
   }

   char lower_name[30];
   size_t i = 0;
   while (i < sizeof(lower_name) - 1 && friend_name[i] != '\0'){
      lower_name[i] = (char)tolower((unsigned char)friend_name[i]);
      i++;
   }
   lower_name[i] = '\0';

   friend_t *curr = user->friends;
   friend_t *prev = NULL;

   while (curr != NULL){
      if (strcmp(curr->username, lower_name) == 0){
         if (prev == NULL){
            user->friends = curr->next;
         } else {
            prev->next = curr->next;
         }

         free(curr);
         return 1;
      }

      prev = curr;
      curr = curr->next;
   }

   return 0;
}

/*
   Function that creates a new user's post.
   Return the newly created post.
*/
post_t *create_post(const char *text){
   if (text == NULL){
      return NULL;
   }

   post_t *new_post = malloc(sizeof(post_t));
   if (new_post == NULL){
      return NULL;
   }

   strncpy(new_post->content, text, 249);
   new_post->content[249] = '\0';

   new_post->next = NULL;

   return new_post;
}

/*
   Function that adds a post to a user's timeline following a stack.
*/
void add_post(user_t *user, const char *text){
   if (user == NULL || text == NULL){
      return;
   }

   post_t *new_post = create_post(text);
   if (new_post == NULL){
      return;
   }

   new_post->next = user->posts;
   user->posts = new_post;
}

/*
   Function that removes a post from a user's list of posts.
   Return true if the post was deleted and false otherwise.
*/
_Bool delete_post(user_t *user){
   if (user == NULL || user->posts == NULL){
      return 0;
   }

   post_t *head = user->posts;
   user->posts = head->next;

   free(head);

   return 1;
}

/*
   Function that  displays a specific user's posts (All posts)
*/
void display_all_user_posts(user_t *user){
   if (user == NULL){
      return;
   }

   if (user->posts == NULL){
      printf("No posts available for %s\n", user->username);
      return;
   }

   printf("%s's posts\n", user->username);

   post_t *curr = user->posts;
   int index = 1;

   while (curr != NULL){
      printf("%d - %s\n", index, curr->content);
      curr = curr->next;
      index++;
   }
}

/*
   Function that displays a specific user's friends (All friends)
*/
void display_user_friends(user_t *user){
   if (user == NULL) {
        return;
   }

   if (user->friends == NULL) {
      printf("No friends available for %s\n", user->username);
      return;
   }

   printf("List of %s's friends:\n", user->username);

   friend_t *curr = user->friends;
   int index = 1;

   while (curr != NULL) {
      printf("%d- %s\n", index, curr->username);
      curr = curr->next;
      index++;
   }
}

/*
   Function that displays "number" of posts for a given user.
   After displaying "number" posts, it prompts if you want to display
   more posts.
   If there are no more post or the user types “n” or “N”, the function returns. 
*/
void display_posts_by_n(user_t *users, int number){
   if (users == NULL) {
      return;
   }

   if (users->posts == NULL) {
      printf("No posts available for %s\n", users->username);
      return;
   }

   post_t *curr = users->posts;
   int shown_in_batch = 0;
   int total_index = 1;
   char choice;

   while (curr != NULL) {
      shown_in_batch = 0;
      while (curr != NULL && shown_in_batch < number) {
         printf("%d - %s\n", total_index, curr->content);
         curr = curr->next;
         shown_in_batch++;
         total_index++;
      }

      if (curr == NULL) {
         printf("All posts have been displayed.\n");
         return;
      }

      printf("Do you want to display more posts? (Y/N): ");
      if (scanf(" %c", &choice) != 1) {
         return;
      }

      if (choice == 'n' || choice == 'N') {
         return;
      }
   }
}

/*
   Function that free all users from the database before quitting the application.
*/
void teardown(user_t *users){
   user_t *curr_user = users;

   while (curr_user != NULL){
      post_t *curr_post = curr_user->posts;
      while (curr_post != NULL){
         post_t *next_post = curr_post->next;
         free(curr_post);
         curr_post = next_post;
      }

      friend_t *curr_friend = curr_user->friends;
      while (curr_friend != NULL){
         friend_t *next_friend = curr_friend->next;
         free(curr_friend);
         curr_friend = next_friend;
      }

      user_t *next_user = curr_user->next;
      free(curr_user);
      curr_user = next_user;
   }
}

/*
   Function that prints the main menu with a list of options for the user to choose from
*/
void print_menu(){
   printf("***********************************************\n");
   printf("MAIN MENU:\n");
   printf("***********************************************\n");
   printf("1. Register a new user\n");
   printf("2. Manage a user's profile (change password)\n");
   printf("3. Manage a user's posts (add/remove)\n");
   printf("4. Manage a user's friends (add/remove)\n");
   printf("5. Display a user's posts\n");
   printf("6. Exit\n");
   printf("Enter your choice: ");
}


/*
   ******** DONT MODIFY THIS FUNCTION ********
   Function that reads users from the text file.
   IMPORTANT: This function shouldn't be modified and should be used as is
   ******** DONT MODIFY THIS FUNCTION ********
*/
user_t *read_CSV_and_create_users(FILE *file, int num_users)
{
    srand(time(NULL));
    user_t *users = NULL;
    char buffer[500];
    fgets(buffer, sizeof(buffer), file); // Read and discard the header line
    int count = 0;
    for (int i = 0; i < num_users; i++)
    {
        fgets(buffer, sizeof(buffer), file);
        buffer[strcspn(buffer, "\r\n")] = 0; // Remove newline characters

        char *token = strtok(buffer, ",");
        char *token2 = strtok(NULL, ",");
        users = add_user(users, token, token2);
        char *username = token;

        token = strtok(NULL, ",");

        user_t *current_user = users;
        for (; current_user != NULL && strcmp(current_user->username, username) != 0; current_user = current_user->next)
            ;

        while (token != NULL && strcmp(token, ",") != 0 && count < 3)
        {
            if (strcmp(token, " ") != 0)
            {
                add_friend(current_user, token);
            }
            token = strtok(NULL, ",");
            count++;
        }
        count = 0;

        // token = strtok(NULL, ",");
        while (token != NULL && strcmp(token, ",") != 0)
        {
            add_post(current_user, token);
            token = strtok(NULL, ",");
        }
    }
    return users;
}
