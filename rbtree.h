#ifndef _RBTREE_H
#define _RBTREE_H

#include <stdbool.h>
#include <stdio.h>

#define RBColor bool
#define RBRed 1
#define RBBlack 0

typedef struct RBNode {
    struct RBNode *left;
    struct RBNode *right;
    struct RBNode *parent;
    int data;
    bool color;
} RBNode;

typedef struct RBTree { 
    RBNode* root;
} RBTree;

/**
 * Returns whether the node is a leaf (that is, it has no children)
 */
bool RBNodeIsLeaf(RBNode *x);

/**
 * Returns a pointer to a valid parent location for z to be a child.
 * Returns NULL if the tree is a leaf.
 */
RBNode* RBLocateParent(RBTree *T, RBNode *z);

/**
 * Returns a pointer to the sibling of z, or a NULL pointer if there is none.
 * Precondition: z != T->root
 */
RBNode* RBLocateSibling(RBTree *T, RBNode *z);

/**
 * Inserts a node into the tree.
 */
void RBTreeInsert(RBTree *T, RBNode **z);

/**
 * Inserts the given integer into the tree.
 */
void RBTreeInsertI(RBTree *T, int n);

/**
 * Repairs the red-black tree following an insertion.
 */
void RBInsertFixup(RBTree *T, RBNode **z);

/**
 * Performs a left rotation on x and replaces the root of T if needed.
 */
void RBLeftRotate(RBTree *T, RBNode *x);

/**
 * Performs a right rotation on x and replaces the root of T if needed.
 */
void RBRightRotate(RBTree *T, RBNode *x);

/**
 * Prints the tree to stdout.
 */
void RBPrint(RBTree *T);

/**
 * Prints the tree to a file.
 */
void RBFilePrint(FILE *f, RBTree *T);

/**
 * Free memory used in a tree.
 */
void RBFree(RBTree *T);

/**
 * Free a node and its children.
 */
void RBFreeNode(RBNode *x);

/**
 * Allocate and return a pointer to an orphan leaf node.
 */
RBNode* RBMakeLeaf(int data, bool color);

/**
 * Allocate and return a pointer to an empty tree.
 */
RBTree* RBMakeTree();

/**
 * Set the left child of a node, and set the child's parent.
 */
void RBSetLeftChild(RBNode *x, RBNode *child);

/**
 * Set the right child of a node, and set the child's parent.
 */
void RBSetRightChild(RBNode *x, RBNode *child);


/**
 * Replace the node u with the node v in the tree.
 */
void RBTransplant(RBTree *T, RBNode *u, RBNode *v);

/**
 * Delete, then free a node, and reorganize the tree.
 */
void RBDelete(RBTree *T, RBNode *z);

/**
 * Fixup the tree after deletion.
 */
void RBDeleteFixup(RBTree *T, RBNode *x, RBNode *parent);

/**
 * Returns a pointer to a node with the given value, or NULL if none exists.
 */
RBNode* RBSearchTree(RBTree *T, int value);

RBNode* RBSearch(RBNode *x, int value);

RBNode* RBSearchMin(RBNode *x);

#endif