#include "rbtree.h"
#include <stdlib.h>
#include <stdio.h>

bool RBNodeIsLeaf(RBNode *x) {
    return x->left == NULL && x->right == NULL;
}

RBNode* RBLocateParent(RBTree *T, RBNode *z) {
    RBNode* y = NULL;
    RBNode* x = T->root;
    while (x != NULL) {
        y = x;
        if (z->data < x->data) {
            x = x->left;
        } else {
            x = x->right;
        }
    }
    return y;
}

RBNode* RBLocateSibling(RBTree *T, RBNode *z) {
    RBNode* p = z->parent;
    if (p->left == z) {
        return p->right;
    }
    return p->left;
}

void RBTreeInsert(RBTree *T, RBNode **z) {

    if (T->root == NULL) {
        T->root = *z;
        return;
    }

    RBNode* y = RBLocateParent(T, *z);
    (*z)->parent = y;
    if (y == NULL) {
        T->root = *z;
    } else if ((*z)->data < y->data) {
        y->left = *z;
    } else {
        y->right = *z;
    }
    (*z)->color = RBRed;
    RBInsertFixup(T, z);
}

void RBTreeInsertI(RBTree *T, int n) {
    RBNode *z = RBMakeLeaf(n, RBBlack);
    RBTreeInsert(T, &z);
}

void RBInsertFixupA(RBTree *T, RBNode **z) {
    while (*z != T->root && (*z)->parent->color == RBRed) {
        RBNode *y = RBLocateSibling(T, (*z)->parent);
        if (y == NULL || y->color == RBBlack) {
            return;
        }
        (*z)->parent->color = RBBlack;
        y->color = RBBlack;
        *z = (*z)->parent->parent;
        (*z)->color = RBRed;
    }
}

void RBInsertFixupB(RBTree *T, RBNode **z) {
    RBNode *x = (*z)->parent, *w = x->parent;
    if (*z == x->right && x == w->left) {
        *z = x;
        RBLeftRotate(T, x);
    } else if (*z == x->left && x == w->right) {
        *z = x;
        RBRightRotate(T, x);
    }
}

void RBInsertFixupC(RBTree *T, RBNode **z) {
    RBNode *x = (*z)->parent, *w = x->parent;
    if (*z == x->left && x == w->left) {
        RBRightRotate(T, w);
    } else {
        RBLeftRotate(T, w);
    }
    x->color = RBBlack;
    w->color = RBRed;
}

void RBInsertFixup(RBTree *T, RBNode **z) {
    while ((*z) != T->root && (*z)->parent->color == RBRed) {
        RBInsertFixupA(T, z);

        if ((*z) != T->root && (*z)->parent->color == RBRed) {
            RBInsertFixupB(T, z);
            RBInsertFixupC(T, z);
        }
    }
    T->root->color = RBBlack;
}

void RBLeftRotate(RBTree *T, RBNode *x) {
    RBNode *y = x->right;

    x->right = y->left;

    if (y->left != NULL)
        y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == NULL)
        T->root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->left = x;
    x->parent = y;
}

void RBRightRotate(RBTree *T, RBNode *x) {
    RBNode *y = x->left;

    x->left = y->right;

    if (y->right != NULL)
        y->right->parent = x;

    y->parent = x->parent;

    if (x->parent == NULL)
        T->root = y;
    else if (x == x->parent->right)
        x->parent->right = y;
    else
        x->parent->left = y;

    y->right = x;
    x->parent = y;
}

void RBPrintNode(RBNode *x) {
    if (x == NULL) {
        printf("-");
        return;
    }
    char color_char = (x->color == RBBlack) ? 'B' : 'R';
    printf("%d%c", x->data, color_char);
    if (RBNodeIsLeaf(x)) {
        return;
    }
    printf("(");
    RBPrintNode(x->left);
    printf(",");
    RBPrintNode(x->right);
    printf(")");
}

void RBPrint(RBTree *T) {
    RBPrintNode(T->root);
    printf("\n");
}

void RBFree(RBTree *T) {
    RBFreeNode(T->root);
    free(T);
}

void RBFreeNode(RBNode *x) {
    if (x == NULL) {
        return;
    }
    if (RBNodeIsLeaf(x)) {
        free(x);
        return;
    }
    RBFreeNode(x->left);
    RBFreeNode(x->right);
    free(x);
}

RBNode* RBMakeLeaf(int data, bool color) {
    RBNode* ptr = malloc(sizeof(RBNode));
    ptr->data = data;
    ptr->color = color;
    ptr->left = NULL;
    ptr->right = NULL;
    ptr->parent = NULL;
    return ptr;
}

RBTree* RBMakeTree() {
    RBTree* ptr = malloc(sizeof(RBTree));
    ptr->root = NULL;
    return ptr;
}

void RBSetLeftChild(RBNode *x, RBNode *child) {
    x->left = child;
    child->parent = x;
}

void RBSetRightChild(RBNode *x, RBNode *child) {
    x->right = child;
    child->parent = x;
}