#ifndef NODE_H
#define NODE_H

typedef struct Node {
    int nodetype; /* 'D','A','O','+','*','-','/','~','I','N','C','S','i','c',',',';' */
    char* name;   /* for identifiers and strings */
    int value;    /* for numbers and char literals */
    struct Node* left;
    struct Node* mid;
    struct Node* right;
} Node;

#endif