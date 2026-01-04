# Text-Based-Facebook
This project is a text-based simulation of a social media platform implemented in C. This application allows users to register new accounts with username and password validation, update user profiles, create and delete posts (implemented as a stack LIFO), add or remove friends (stored as sorted linked lists), and display posts for a given user.

Features:
- Register users with username normalization and password validation
- Change user passwords with authentication
- Add and remove friends (stored as sorted linked lists)
- Add and remove posts (implemented as a stack)
- Display posts for a selected user with pagination
- Robust input validation and error handling
- Fully interactive command-line interface


main.c              # Application entry point and menu logic
a3_nodes.h          # Struct definitions for users, friends, and posts
a3_functions.h      # Function declarations and interfaces
a3_functions.c      # Function implementations


How To Compile and Run:
gcc -g *.c -o A03
./A03

Notes:
This repository is intended for educational and portfolio purposes.
The implementation follows strict academic constraints provided by the course.
No external libraries or advanced language features were used beyond course material.
