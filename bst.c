#define _GNU_SOURCE
/**
 * @file bst.c
 * @author Nathaniel Muesing
 * @date 20JAN2018
 * @brief File contains functions to create and maipulate a bst bst.
 * The bst acted upon is focused on a share price for a given company.
 * The ticker symbol is the indicator for unique companies within the
 * BST. There are two modified functions cited within from geeksforgeeks.org
 * .*/


#include "bst.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>


/** @brief The following are defined for max length of ticker symbols and
 * company names respectfully.*/
#define SYMBOL_MAX 6
#define COMPANY_MAX 63


/** @brief Will create an empty bst to later become bst as nodes are added
 * .*/
bst *
bst_Create(void)
{
	bst *t = malloc(sizeof(*t));
	if(!t) {
		return NULL;
	}

	t->root = NULL;
	return t;
}


/** @brief Will add a node to bst if root exists. Share prices outside of
 * range are not accepted as new nodes. bst_search will take care of
 * modifying share prices of stocks already added.*/
void
bst_Add(bst *t,
         double value,
         char *tickSymbol,
         char *company)
{
	if(!t) {
		return;
	}

    if(bst_search(t, value, tickSymbol) == 1)
    {
        correctBSTTree(t);
        return;
    }

    if(value < .01 || value >= 1000000)
    {
        fprintf(stderr, "\nShare price would be out of bounds.\nValue of"
               "%.2lf to price not accepted for %s\n", value, tickSymbol);
        return;
    }

	if(!t->root) {
		t->root = calloc(1, sizeof(*t->root));
        if(!t->root)
        {
            return;
        }
		t->root->data = value;
        snprintf(t->root->symbol, 5, "%s", tickSymbol);
        if(company)
        {
            int sz = strnlen(company, 63);
            t->root->company = calloc(1, sz +1);
            if(!t->root->company)
            {
                free(t->root);
                return;
            }
            snprintf(t->root->company, 63, "%s", company);
        }
		return;
	}
	
	bstrecurse_Insert(t->root, value, tickSymbol, company);
}


/** @brief Called by bst_Add to handle adding when root exists.*/
void
bstrecurse_Insert(struct node *n,
                  double value,
                  char *tickSymbol,
                  char *company)
{
	if(n->data < value)
    {
		/** @brief Go to the right child*/
		if(n->right)
        {
        	bstrecurse_Insert(n->right,
                              value,
                              tickSymbol,
                              company);
		}
        else
        {
			n->right = calloc(1, sizeof(*n->right));
            if(!n->right)
            {
                return;
            }
			n->right->data = value;
            snprintf(n->right->symbol, SYMBOL_MAX, "%s", tickSymbol);
            if(company != NULL && strnlen(company, COMPANY_MAX) > 0)
            {
                /** brief Will leave a \0 byte to terminate string */
                n->right->company = calloc(1, (strnlen(company,
                                           COMPANY_MAX) + 1));
                if(!n->right->company)
                {
                    free(n->right);
                    return;
                }
                /** brief Dynamic memcpy because strncpy is dumb*/
                memcpy(n->right->company, company, strnlen(company,
                                                           COMPANY_MAX));
            }
		}
	}
    else
    {
		/** @brief Go to the left child*/
		if(n->left)
        {
        	bstrecurse_Insert(n->left,
                              value,
                              tickSymbol,
                              company);
		}
        else
        {
			n->left = calloc(1, sizeof(*n->left));
            if(!n->left)
            {
                return;
            }
			n->left->data = value;
            snprintf(n->left->symbol, SYMBOL_MAX, "%s", tickSymbol);
            if(company != NULL && strnlen(company, COMPANY_MAX) > 0)
            {
                /** Will leave a \0 byte to terminate string */
                n->left->company = calloc(1, (strnlen(company,
                                          COMPANY_MAX) + 1));
                if(!n->left->company)
                {
                    free(n->left);
                    return;
                }
                /** Dynamic memcpy because strncpy is dumb*/
                memcpy(n->left->company, company, strnlen(company,
                                                          COMPANY_MAX));
            }
		}
	}
}


/** @brief  Handles root wrapper to call recurse_search if root exists.*/
int
bst_search(bst *t,
           double value,
           char *tickSymbol)
{
    int match = -1;
    if(!t)
    {
        return match;
    }
	recurse_search(t->root,
                   value,
                   tickSymbol,
                   &match);
    return match;
}


/** @brief  Looks for a ticker symbol which is the indicator for when a
 * stock already has been added. Will also modify the share price within
 * the bounds allowed.*/
void
recurse_search(struct node *n,
               double value,
               char *tickSymbol,
               int *match)
{
    if(!n)
    {
        return;
    }
    recurse_search(n->left, value, tickSymbol, match);
    if(compareTick(n->symbol, tickSymbol) == 0)
    {
        *match = 1;
        double tmp = n->data;
        tmp = tmp + value;
        /** The following is the check if modification should occur*/
        if(tmp >= 0.01 && tmp <= 1000000.00999)
        {
            n->data = tmp;
        }
        else
        {
            fprintf(stderr, "\nShare price would be out of bounds."
                    "\nChange of %.2lf to price not accepted for %s\n",
                    value, n->symbol);
        }

    }
    recurse_search(n->right, value, tickSymbol, match);
}

/** @brief Will swap values between two nodes. Allows BST to stay a BST.
 * Conditionals are used to move a company name to the new node space.
 * Originally planned to move via pointers due to multiple fields using a
 * pointer to the node itself. Too many pointers pointing pointedly in that
 * case. The following is easier as its just a shuffle using tmp variables.
 * */
void
swapNodes(node **one, node **two)
{
    char tmpSymbol[6] = {0};
    char *tmpCompany = NULL;

    double tmpShare = (*one)->data;
    snprintf(tmpSymbol, SYMBOL_MAX, "%s", (*one)->symbol);
    if((*one)->company != NULL)
    {
        tmpCompany = (*one)->company;
        if(!(*two)->company) /** < Assignment of NULL for easy following.*/
        {
            (*one)->company = NULL;
        }
    }

    (*one)->data = (*two)->data;
    snprintf((*one)->symbol, SYMBOL_MAX, "%s", (*two)->symbol);
    if((*two)->company != NULL)
    {
        (*one)->company = (*two)->company;
        if(!tmpCompany)
        {
            (*two)->company = NULL;
        }
    }

    (*two)->data = tmpShare;
    snprintf((*two)->symbol, SYMBOL_MAX, "%s", tmpSymbol);
    if(tmpCompany != NULL)
    {
        (*two)->company = tmpCompany;
    }


}


/** 
    @brief Following function seen at:
    https://www.geeksforgeeks.org/fix-two-swapped-nodes-of-bst/
    Author not listed on page. Date is not present,
    however first comment is from 5+ years ago.
    It does a correction while doing an reverse inorder traverse.
    Starts with the highest data value and walks backward.
    While attempting to use just the concept "my" version was
    , to me, still similar. Thus me going back and using the code.
*/
void
correctBSTness(node *root,
               node **first,
               node **last,
               node **prev)
{
    if(root)
    {
        /** Is an inorder walk correction.*/
        correctBSTness(root->left, first, last, prev);

        if(*prev && root->data < (*prev)->data)
        {
                *first = *prev;
                *last = root;
        }
        *prev = root;
        correctBSTness(root->right, first, last, prev);
    }
}


/** 
    @brief Following function seen at:
    https://www.geeksforgeeks.org/fix-two-swapped-nodes-of-bst/
    Author not listed on page. Date is not present,
    however first comment is from 5+ years ago.
    It does a correction while doing an reverse inorder traverse.
    Starts with the highest data value and walks backward.
    While attempting to use just the concept "my" version was
    , to me, still similar. Thus me going back and using the code.
*/
void
correctBSTTree(bst *t)
{
    node *first, *last, *prev;
    first = last = prev = NULL;

    correctBSTness(t->root, &first, &last, &prev);
    if(first && last)
    {
        swapNodes(&first, &last);
    }
}


/** @brief Compare function for stock ticks.*/
int
compareTick(char *node, char *input)
{
    return strncmp(node, input, 6);
}


/** @brief Wrapper for recursive print function. Calls the correct BST
 * function again because I am paranoid.*/
void
bst_print(bst *t)
{
    correctBSTTree(t);
	recurse_print(t->root);
}


/** @brief Recursive print that prints out node information in order.*/
void
recurse_print(struct node *n)
{
	if(!n) {
		return;
	}
    if(n->left)
    {
	    recurse_print(n->left);
    }
    if(n->company != NULL)
    {
        printf("%s %.2lf %s\n", n->symbol, n->data, n->company);
    }
    else
    {
	    printf("%s %.2lf\n", n->symbol, n->data);
    }
    if(n->right)
    {
	    recurse_print(n->right);
    }
}


/** @brief Wrapper for freeing each node of the bst and root.*/
void
bst_Disassemble(bst *t)
{
	recurse_Free(t->root);

	free(t);
}


/** @brief Goes through freeing company name if allocated and then node.*/
void
recurse_Free(struct node *n)
{
	if(!n)
    {
		return;
	}
    if(n->company)
    {
        free(n->company);
    }
	recurse_Free(n->left);
	recurse_Free(n->right);
	free(n);
}
