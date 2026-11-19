#include "rbtree.h"
#include <stdio.h>
#include <stdlib.h>

void _wikipedia_test() {
    RBNode *t9 = RBMakeLeaf(9, RBBlack);
    RBNode *t23 = RBMakeLeaf(23, RBBlack);
    RBNode *t17 = RBMakeLeaf(17, RBBlack);
    RBSetLeftChild(t17, t9);
    RBSetRightChild(t17, t23);
    RBNode *t76 = RBMakeLeaf(76, RBBlack);
    RBNode *t50 = RBMakeLeaf(50, RBBlack);
    RBSetLeftChild(t50, t17);
    RBSetRightChild(t50, t76);
    
    RBTree *T = malloc(sizeof(RBTree));
    T->root = t50;
    
    RBPrint(T);
    RBRightRotate(T, T->root);
    RBPrint(T);
    RBFree(T);
}

void _slides_30_test() {
    RBNode *root = RBMakeLeaf(41, RBBlack);

    RBTree *T = malloc(sizeof(RBTree));
    T->root = root;

    int vals[5] = { 38, 31, 12, 19, 8 };
    for (int i = 0; i < 5; i++) {
        RBTreeInsertI(T, vals[i]);
        RBPrint(T);
    }

    RBFree(T);
}

void _slides_34_test() {
    RBTree *T = RBMakeTree();

    for (int i = 1; i <= 10; i++) {
        RBTreeInsertI(T, i);
        RBPrint(T);
    }

    RBFree(T);
}

int main() {
    _slides_34_test();
    return EXIT_SUCCESS;
}