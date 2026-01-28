// Copyright 2025

#ifndef INPUT_H
#define INPUT_H

typedef enum user_input {
    INPUT_UP,
    INPUT_RIGHT,
    INPUT_DOWN,
    INPUT_LEFT,
    INPUT_EXIT,
    INPUT_START,
    INPUT_NONE
} user_input;

user_input GetUserInput(void);

#endif // INPUT_H
