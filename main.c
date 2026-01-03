/********* main.c ********
    Student Name 	= Naomi Sandarage
*/

// Includes go here
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "a3_nodes.h"
#include "a3_functions.h"

#define MAX_USERNAME_LEN 30
#define MAX_PASSWORD_LEN 15
#define MAX_POST_LEN 250
#define POSTS_PER_PAGE 3

int main(){
    FILE *csv_file = fopen("user_details.csv", "r");
    if (csv_file == NULL){
        perror("Error opening the CSV file");
        return 1;
    }
    // Parse CSV data and create users
    user_t *users = read_CSV_and_create_users(csv_file, 50);

    fclose(csv_file);

    int choice = 0;

    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
    char friend_name[MAX_USERNAME_LEN];
    char post_content[MAX_POST_LEN];

    printf("**** Welcome to Text-Based Facebook! ****\n");

    while (1){
        print_menu();

        if (scanf("%d", &choice) != 1){
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        if (choice < 1 || choice > 6){
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        /* ====================================================================== */
        /* CASE 1: REGISTER A NEW USER */
        /* ====================================================================== */
        if (choice == 1){
            printf("Enter a username: ");
            scanf("%29s", username);

            user_t *existing = find_user(users, username);
            if (existing != NULL){
                printf("Error: user already exists.\n");
                continue;
            }

            do{
                printf("Enter an up to 15 characters password: ");
                scanf("%14s", password);

                if (strlen(password) < 8)
                    printf("Password must be at least 8 characters long.\n");

            } while (strlen(password) < 8);

            users = add_user(users, username, password);
            printf("**** User Added! ****\n");
        }

        /* ====================================================================== */
        /* CASE 2: CHANGE PASSWORD */
        /* ====================================================================== */
        else if (choice == 2){
            printf("Enter a username to update their password: ");
            scanf("%29s", username);

            user_t *u = find_user(users, username);
            if (u == NULL){
                printf("Error: username not found.\n");
                continue;
            }

            printf("Enter the password: ");
            scanf("%14s", password);

            if (strcmp(u->password, password) != 0){
                printf("Error: incorrect password.\n");
                continue;
            }

            do {
                printf("Enter a new password, up to 15 characters: ");
                scanf("%14s", password);

                if (strlen(password) < 8)
                    printf("Password must be at least 8 characters long.\n");

            } while (strlen(password) < 8);

            strncpy(u->password, password, MAX_PASSWORD_LEN - 1);
            u->password[MAX_PASSWORD_LEN - 1] = '\0';

            printf("**** Password changed! ****\n");
        }

        /* ====================================================================== */
        /* CASE 3: MANAGE POSTS */
        /* ====================================================================== */
        else if (choice == 3){
            printf("Enter a username to manage their posts: ");
            scanf("%29s", username);

            user_t *u = find_user(users, username);
            if (u == NULL){
                printf("Error: username not found.\n");
                continue;
            }

            int post_choice = 0;

            while (1){
                printf("-----------------------------------------------------------------------\n");
                printf("Managing %s's posts\n", u->username);
                printf("-----------------------------------------------------------------------\n");

                if (u->posts == NULL){
                    printf("Note: No posts available for %s\n", u->username);
                }
                else {
                    display_all_user_posts(u);
                }

                printf("1. Add a new post\n");
                printf("2. Remove a post\n");
                printf("3. Return to main menu\n");
                printf("Enter your choice: ");

                if (scanf("%d", &post_choice) != 1){
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    printf("Invalid choice. Please try again.\n");
                    continue;
                }

                if (post_choice == 1){
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}

                    printf("Enter your post content: ");
                    scanf(" %249[^\n]s", post_content);

                    add_post(u, post_content);

                    printf("-----------------------------------------------------------------------\n");
                    printf("%s's posts\n", u->username);
                    display_all_user_posts(u);
                    printf("-----------------------------------------------------------------------\n");
                }
                else if (post_choice == 2){
                    if (delete_post(u)){
                        if (u->posts != NULL) {
                            printf("Updated list of %s's posts\n", u->username);
                            display_all_user_posts(u);
                        }
                        else {
                            printf("No posts available for %s\n", u->username);
                        }
                    }
                    else {
                        printf("No posts to delete for %s\n", u->username);
                    }
                }
                else if (post_choice == 3) {
                    break;
                }
                else {
                    printf("Invalid choice. Please try again.\n");
                }
            }
        }

        /* ====================================================================== */
        /* CASE 4: MANAGE FRIENDS */
        /* ====================================================================== */
        else if (choice == 4) {
            printf("Enter a username to update their friends: ");
            scanf("%29s", username);

            user_t *u = find_user(users, username);
            if (u == NULL){
                printf("Error: username not found.\n");
                continue;
            }

            int friend_choice = 0;

            while (1){
                printf("-----------------------------------------------------------------------\n");
                printf("Managing %s's friends\n", u->username);
                printf("-----------------------------------------------------------------------\n");
                printf("1. Add a new friend\n");
                printf("2. Remove a friend\n");
                printf("3. Return to main menu\n");
                printf("Enter your choice: ");

                if (scanf("%d", &friend_choice) != 1){
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    printf("Invalid choice. Please try again.\n");
                    continue;
                }

                if (friend_choice == 1){
                    printf("Enter a new friend's name: ");
                    scanf("%29s", friend_name);

                    add_friend(u, friend_name);
                    printf("Friend added to the list.\n");
                }
                else if (friend_choice == 2) {
                    if (u->friends == NULL){
                        printf("No friends available for %s\n", u->username);
                    }
                    else {
                        printf("List of %s's friends:\n", u->username);
                        display_user_friends(u);

                        printf("Enter a friend's name to delete: ");
                        scanf("%29s", friend_name);

                        if (delete_friend(u, friend_name)){
                            if (u->friends != NULL){
                                printf("Updated list of %s's friends\n", u->username);
                                display_user_friends(u);
                            }
                            else {
                                printf("No friends available for %s\n", u->username);
                            }
                        }
                        else {
                            printf("Friend not found.\n");
                        }
                    }
                }
                else if (friend_choice == 3){
                    break;
                }
                else {
                    printf("Invalid choice. Please try again.\n");
                }
            }
        }

        else if (choice == 5){
            printf("Enter a username to display their posts: ");
            scanf("%29s", username);

            user_t *u = find_user(users, username);
            if (u == NULL)
            {
                printf("Error: username not found.\n");
                continue;
            }

            display_posts_by_n(u, POSTS_PER_PAGE);
        }

        else if (choice == 6){
            printf("**** Bye bye! ****\n");
            teardown(users);
            return 0;
        }
    }

    return 0;
 

}