/**
 * @file bst.h
 * @author Nathaniel Muesing
 * @date 20JAN2018
 * @brief File contains functions definitions to create and maipulate
 * a bst bst. The bst acted upon is focused on a share price for a
 * given company. The ticker symbol is the indicator for unique
 * companies within the BST. There are two modified functions cited
 * within from geeksforgeeks.org. See bst.c for citation!*/
#ifndef TREE_H
 #define TREE_H

#include <stdbool.h>


/** @brief BST node for building BST tree.*/
typedef struct node {
	double data;            /** < Share price of stock*/
    char symbol[6];         /** < Ticker symbol for stock*/
    char *company;          /** < Name of company [optional]*/
	struct node *left;
	struct node *right;
}node;


/** @brief Root wrapper for empty BST tree goodness.*/
typedef struct bst {
	struct node *root;      /** < Points to root node*/
}bst;



/** #brief Following are core manipulation of BST functions.*/
bst *
bst_Create(void);


void
bst_Add(bst *t,
         double value,
         char *tickSymbol,
         char *name);


void
bst_print(bst *t);


void
bstrecurse_Insert(struct node *n,
                  double value,
                  char *tickSymbol,
                  char *company);

void
recurse_search(struct node *n,
                  double value,
                    char *tickSymbol,
                    int *match);

int
bst_search(bst *t,
                  double value,
             char *tickSymbol);


/** @brief swapNodes passes a pointer pointing to node.
 * Allows coding for pointer swaping or field value swapping.*/
void
swapNodes(node **one, node **two);


/** @brief */
void
correctBSTness(node *root,
               node **first,
               node **last,
               node **prev);
void
correctBSTTree(bst *t);


/** @brief compareTick compares stock tick markers.*/
int
compareTick(char *node, char *input);


void
recurse_print(struct node *n);


/** @brief Use to call recurse_free to free all nodes and allocated
 * fields.*/
void
bst_Disassemble(bst *t);


void
recurse_Free(struct node *n);


#endif
