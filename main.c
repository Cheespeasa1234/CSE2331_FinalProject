#include "rbtree.h"
#include <stdio.h>
#include <stdlib.h>

void ShowTree(RBTree *T) {
    // open the file
    FILE *output_file = fopen("./rb_tree_output.txt", "w");
    if (output_file == NULL) {
        printf("ERROR: Could not open output file.\n");
        exit(EXIT_FAILURE);
    }
    
    RBFilePrint(output_file, T);
    
    // close the file
    if (fclose(output_file) != 0) {
        printf("ERROR: Failed to close file.\n");
        exit(EXIT_FAILURE);
    }

    system("java -jar viewer.jar ./rb_tree_output.txt");
}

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
    
    ShowTree(T);
    RBRightRotate(T, T->root);
    ShowTree(T);
    RBFree(T);
}

void _slides_30_test() {
    RBNode *root = RBMakeLeaf(41, RBBlack);

    RBTree *T = malloc(sizeof(RBTree));
    T->root = root;

    int vals[21] = { 3, 7, 10, 12, 14, 15, 16, 17, 19, 20, 21, 23, 26, 28, 30, 35, 38, 39, 41, 47, 69};
    for (int i = 0; i < 21; i++) {
        RBTreeInsertI(T, vals[i]);
        RBPrint(T);
    }

    ShowTree(T);
    RBFree(T);
}

static void shuffle(int *a, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int t = a[i]; a[i] = a[j]; a[j] = t;
    }
}

void _slides_34_test() {
    RBTree *T = RBMakeTree();

    int count = 20;
    int* vals = calloc(sizeof(int), count);
    for (int i = 0; i < count; i++) {
        vals[i] = i + 1;
    }
    shuffle(vals, count);
    for (int i = 0; i < count; i++) {
        RBTreeInsertI(T, vals[i]);
        RBPrint(T);
    }
    ShowTree(T);
    RBFree(T);
    free(vals);
}

int main() {
    _wikipedia_test();
    return EXIT_SUCCESS;
}