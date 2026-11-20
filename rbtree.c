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
        T->root->color = RBBlack;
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

void RBFilePrintNode(FILE *f, RBNode *x) {
    if (x == NULL) {
        fprintf(f, "-");
        return;
    }
    char color_char = (x->color == RBBlack) ? 'B' : 'R';
    fprintf(f, "%d%c", x->data, color_char);
    if (RBNodeIsLeaf(x)) {
        return;
    }
    fprintf(f, "(");
    RBFilePrintNode(f, x->left);
    fprintf(f, ",");
    RBFilePrintNode(f, x->right);
    fprintf(f, ")");
}

void RBFilePrint(FILE *f, RBTree *T) {
    RBFilePrintNode(f, T->root);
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
    if (child != NULL) {
        child->parent = x;
    }
}

void RBSetRightChild(RBNode *x, RBNode *child) {
    x->right = child;
    if (child != NULL) {
        child->parent = x;
    }
}

void RBTransplant(RBTree *T, RBNode *u, RBNode *v) {
    if (u->parent == NULL) {
        T->root = v;
    } else if (u == u->parent->left) {
        u->parent->left = v;
    } else {
        u->parent->right = v;
    }
    if (v != NULL) {
        v->parent = u->parent;
    }
}

void RBDelete(RBTree *T, RBNode *z) {
    RBNode *x, *xParent, *y = z;
    int c = y->color;

    if (z->left == NULL) {
        x = z->right;
        xParent = z->parent;
        RBTransplant(T, z, z->right);
    } else if (z->right == NULL) {
        x = z->left;
        xParent = z->parent;
        RBTransplant(T, z, z->left);
    } else {
        y = RBSearchMin(z->right);
        c = y->color;
        x = y->right;
        if (y->parent == z) {
            xParent = y;                 /* was: x->parent = y */
        } else {
            xParent = y->parent;
            RBTransplant(T, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        RBTransplant(T, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    if (c == RBBlack) {
        RBDeleteFixup(T, x, xParent);    /* signature change */
    }
    free(z);                             /* header says Delete frees the node */
}

static bool IsBlack(RBNode *n) {
    return n == NULL || n->color == RBBlack;
}

void RBDeleteFixup(RBTree *T, RBNode *x, RBNode *parent) {
    while (x != T->root && IsBlack(x)) {
        if (x == parent->left) {
            RBNode *w = parent->right;

            if (w->color == RBRed) {                       /* case 1 */
                w->color = RBBlack;
                parent->color = RBRed;
                RBLeftRotate(T, parent);
                w = parent->right;
            }
            if (IsBlack(w->left) && IsBlack(w->right)) {   /* case 2 */
                w->color = RBRed;
                x = parent;
                parent = x->parent;
            } else {
                if (IsBlack(w->right)) {                   /* case 3 */
                    w->left->color = RBBlack;
                    w->color = RBRed;
                    RBRightRotate(T, w);
                    w = parent->right;
                }
                w->color = parent->color;                  /* case 4 */
                parent->color = RBBlack;
                w->right->color = RBBlack;
                RBLeftRotate(T, parent);
                x = T->root;
            }
        } else {
            RBNode *w = parent->left;

            if (w->color == RBRed) {                       /* case 1 */
                w->color = RBBlack;
                parent->color = RBRed;
                RBRightRotate(T, parent);
                w = parent->left;
            }
            if (IsBlack(w->left) && IsBlack(w->right)) {   /* case 2 */
                w->color = RBRed;
                x = parent;
                parent = x->parent;
            } else {
                if (IsBlack(w->left)) {                    /* case 3 */
                    w->right->color = RBBlack;
                    w->color = RBRed;
                    RBLeftRotate(T, w);
                    w = parent->left;
                }
                w->color = parent->color;                  /* case 4 */
                parent->color = RBBlack;
                w->left->color = RBBlack;
                RBRightRotate(T, parent);
                x = T->root;
            }
        }
    }
    if (x != NULL) x->color = RBBlack;
}

RBNode* RBSearchTree(RBTree *T, int value) {
    return RBSearch(T->root, value);
}

RBNode* RBSearch(RBNode *x, int value) {
    if (x == NULL) {
        return NULL;
    }

    if (x->data == value) {
        return x;
    } else if (x->data < value) {
        return RBSearch(x->right, value);
    } else {
        return RBSearch(x->left, value);
    }
}

RBNode* RBSearchMin(RBNode *x) {
    RBNode *y = x;
    while (y->left != NULL) {
        y = y->left;
    }
    return y;
}