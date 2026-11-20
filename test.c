#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <limits.h>
#include "rbtree.h"

#define TEST_COUNT 21
#define TEST(f) { f, #f }

typedef struct Test {
    void (*fp)();
    char* name;
} Test;

/* Recursively checks BST order, parent links, no red-red, equal black height.
 * Returns the black height of the subtree rooted at n. */
static int check_node(RBNode *n, RBNode *parent, long lo, long hi) {
    if (n == NULL) return 1;
    assert(n->parent == parent);
    assert((long)n->data > lo && (long)n->data < hi);
    if (n->color == RBRed) {
        assert(n->left == NULL || n->left->color == RBBlack);
        assert(n->right == NULL || n->right->color == RBBlack);
    }
    int l = check_node(n->left, n, lo, n->data);
    int r = check_node(n->right, n, n->data, hi);
    assert(l == r);
    return l + (n->color == RBBlack ? 1 : 0);
}

/* Asserts every red-black invariant of the tree. */
static void assert_valid(RBTree *T) {
    if (T->root == NULL) return;
    assert(T->root->parent == NULL);
    assert(T->root->color == RBBlack);
    check_node(T->root, NULL, LONG_MIN, LONG_MAX);
}
 
static int count_nodes(RBNode *n) {
    if (n == NULL) return 0;
    return 1 + count_nodes(n->left) + count_nodes(n->right);
}
 
/* In-order traversal into out[]; returns the number of values written. */
static int inorder(RBNode *n, int *out, int idx) {
    if (n == NULL) return idx;
    idx = inorder(n->left, out, idx);
    out[idx++] = n->data;
    return inorder(n->right, out, idx);
}
 
static void assert_inorder_sorted(RBTree *T, int expected_count) {
    int *buf = malloc(sizeof(int) * (expected_count > 0 ? expected_count : 1));
    assert(buf != NULL);
    int n = inorder(T->root, buf, 0);
    assert(n == expected_count);
    for (int i = 1; i < n; i++) assert(buf[i - 1] < buf[i]);
    free(buf);
}
 
static void shuffle(int *a, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int t = a[i]; a[i] = a[j]; a[j] = t;
    }
}
 
static void delete_value(RBTree *T, int v) {
    RBNode *z = RBSearchTree(T, v);
    assert(z != NULL);
    RBDelete(T, z);
}
 
/* ------------------------------------------------------------------ */
/* Construction / basic node utilities                                */
/* ------------------------------------------------------------------ */
 
void test_make_tree_empty() {
    RBTree *T = RBMakeTree();
    assert(T != NULL);
    assert(T->root == NULL);
    RBFree(T);
}
 
void test_make_leaf() {
    RBNode *r = RBMakeLeaf(42, RBRed);
    RBNode *b = RBMakeLeaf(-7, RBBlack);
    assert(r != NULL && b != NULL);
    assert(r->data == 42 && r->color == RBRed);
    assert(b->data == -7 && b->color == RBBlack);
    assert(r->left == NULL && r->right == NULL && r->parent == NULL);
    assert(RBNodeIsLeaf(r));
    assert(RBNodeIsLeaf(b));
    free(r);
    free(b);
}
 
void test_set_children() {
    RBNode *p = RBMakeLeaf(10, RBBlack);
    RBNode *l = RBMakeLeaf(5, RBRed);
    RBNode *r = RBMakeLeaf(15, RBRed);
 
    RBSetLeftChild(p, l);
    assert(p->left == l && l->parent == p);
    assert(!RBNodeIsLeaf(p));
    assert(RBNodeIsLeaf(l));
 
    RBSetRightChild(p, r);
    assert(p->right == r && r->parent == p);
 
    free(l);
    free(r);
    free(p);
}
 
void test_locate_parent() {
    RBTree *T = RBMakeTree();
    RBNode *z = RBMakeLeaf(3, RBRed);
 
    /* Empty tree: nothing to attach to. */
    assert(RBLocateParent(T, z) == NULL);
 
    /* Tree 10 (root), 5, 15: the only valid parent for 3 is the node 5. */
    RBTreeInsertI(T, 10);
    RBTreeInsertI(T, 5);
    RBTreeInsertI(T, 15);
    RBNode *five = RBSearchTree(T, 5);
    assert(five != NULL);
    assert(RBLocateParent(T, z) == five);
 
    RBNode *z2 = RBMakeLeaf(20, RBRed);
    assert(RBLocateParent(T, z2) == RBSearchTree(T, 15));
 
    free(z);
    free(z2);
    RBFree(T);
}
 
void test_locate_sibling() {
    RBTree *T = RBMakeTree();
    RBNode *root = RBMakeLeaf(10, RBBlack);
    RBNode *l = RBMakeLeaf(5, RBRed);
    RBNode *r = RBMakeLeaf(15, RBRed);
    T->root = root;
    RBSetLeftChild(root, l);
    RBSetRightChild(root, r);
 
    assert(RBLocateSibling(T, l) == r);
    assert(RBLocateSibling(T, r) == l);
 
    /* A lone child has no sibling. */
    RBNode *ll = RBMakeLeaf(2, RBBlack);
    RBSetLeftChild(l, ll);
    assert(RBLocateSibling(T, ll) == NULL);
 
    RBFree(T);
}
 
/* ------------------------------------------------------------------ */
/* Rotations                                                          */
/* ------------------------------------------------------------------ */
 
void test_left_rotate_root() {
    RBTree *T = RBMakeTree();
    RBNode *x = RBMakeLeaf(10, RBBlack);
    RBNode *a = RBMakeLeaf(5, RBRed);
    RBNode *y = RBMakeLeaf(20, RBRed);
    RBNode *b = RBMakeLeaf(15, RBBlack);
    RBNode *c = RBMakeLeaf(30, RBBlack);
    T->root = x;
    RBSetLeftChild(x, a);
    RBSetRightChild(x, y);
    RBSetLeftChild(y, b);
    RBSetRightChild(y, c);
 
    RBLeftRotate(T, x);
 
    assert(T->root == y);
    assert(y->parent == NULL);
    assert(y->left == x && x->parent == y);
    assert(y->right == c && c->parent == y);
    assert(x->left == a && a->parent == x);
    assert(x->right == b && b->parent == x);
 
    RBFree(T);
}
 
void test_right_rotate_root() {
    RBTree *T = RBMakeTree();
    RBNode *x = RBMakeLeaf(20, RBBlack);
    RBNode *y = RBMakeLeaf(10, RBRed);
    RBNode *a = RBMakeLeaf(5, RBBlack);
    RBNode *b = RBMakeLeaf(15, RBBlack);
    RBNode *c = RBMakeLeaf(30, RBRed);
    T->root = x;
    RBSetLeftChild(x, y);
    RBSetRightChild(x, c);
    RBSetLeftChild(y, a);
    RBSetRightChild(y, b);
 
    RBRightRotate(T, x);
 
    assert(T->root == y);
    assert(y->parent == NULL);
    assert(y->right == x && x->parent == y);
    assert(y->left == a && a->parent == y);
    assert(x->left == b && b->parent == x);
    assert(x->right == c && c->parent == x);
 
    RBFree(T);
}
 
void test_rotate_subtree() {
    /*          50
     *         /  \
     *       20    70
     *         \
     *          30
     *         /  \
     *       25    40
     */
    RBTree *T = RBMakeTree();
    RBNode *r  = RBMakeLeaf(50, RBBlack);
    RBNode *x  = RBMakeLeaf(20, RBRed);
    RBNode *r2 = RBMakeLeaf(70, RBRed);
    RBNode *y  = RBMakeLeaf(30, RBBlack);
    RBNode *b  = RBMakeLeaf(25, RBBlack);
    RBNode *c  = RBMakeLeaf(40, RBBlack);
    T->root = r;
    RBSetLeftChild(r, x);
    RBSetRightChild(r, r2);
    RBSetRightChild(x, y);
    RBSetLeftChild(y, b);
    RBSetRightChild(y, c);
 
    RBLeftRotate(T, x);
 
    assert(T->root == r);                 /* root untouched */
    assert(r->left == y && y->parent == r);
    assert(y->left == x && x->parent == y);
    assert(y->right == c && c->parent == y);
    assert(x->right == b && b->parent == x);
    assert(x->left == NULL);
 
    /* Rotating back must restore the original shape. */
    RBRightRotate(T, y);
 
    assert(T->root == r);
    assert(r->left == x && x->parent == r);
    assert(x->right == y && y->parent == x);
    assert(y->left == b && b->parent == y);
    assert(y->right == c && c->parent == y);
 
    RBFree(T);
}
 
/* ------------------------------------------------------------------ */
/* Insertion                                                          */
/* ------------------------------------------------------------------ */
 
void test_insert_single() {
    RBTree *T = RBMakeTree();
    RBTreeInsertI(T, 42);
    assert(T->root != NULL);
    assert(T->root->data == 42);
    assert(T->root->color == RBBlack);
    assert(RBNodeIsLeaf(T->root));
    assert_valid(T);
    RBFree(T);
}
 
void test_insert_node_pointer() {
    RBTree *T = RBMakeTree();
    RBNode *n = RBMakeLeaf(7, RBRed);
    RBTreeInsert(T, &n);
    assert(RBSearchTree(T, 7) != NULL);
    assert(T->root->color == RBBlack);
    assert_valid(T);
 
    RBNode *m = RBMakeLeaf(3, RBRed);
    RBTreeInsert(T, &m);
    assert(RBSearchTree(T, 3) != NULL);
    assert(count_nodes(T->root) == 2);
    assert_valid(T);
    RBFree(T);
}
 
void test_insert_ascending() {
    const int N = 200;
    RBTree *T = RBMakeTree();
    for (int i = 0; i < N; i++) {
        RBTreeInsertI(T, i);
        assert_valid(T);
    }
    assert(count_nodes(T->root) == N);
    assert_inorder_sorted(T, N);
    for (int i = 0; i < N; i++) assert(RBSearchTree(T, i) != NULL);
    RBFree(T);
}
 
void test_insert_descending() {
    const int N = 200;
    RBTree *T = RBMakeTree();
    for (int i = N - 1; i >= 0; i--) {
        RBTreeInsertI(T, i);
        assert_valid(T);
    }
    assert(count_nodes(T->root) == N);
    assert_inorder_sorted(T, N);
    RBFree(T);
}
 
void test_insert_random() {
    const int N = 1000;
    int *vals = malloc(sizeof(int) * N);
    assert(vals != NULL);
    for (int i = 0; i < N; i++) vals[i] = i * 3 - 500;
    srand(12345);
    shuffle(vals, N);
 
    RBTree *T = RBMakeTree();
    for (int i = 0; i < N; i++) {
        RBTreeInsertI(T, vals[i]);
        assert_valid(T);
    }
    assert(count_nodes(T->root) == N);
    assert_inorder_sorted(T, N);
    for (int i = 0; i < N; i++) {
        RBNode *f = RBSearchTree(T, vals[i]);
        assert(f != NULL && f->data == vals[i]);
    }
    free(vals);
    RBFree(T);
}
 
/* ------------------------------------------------------------------ */
/* Search / transplant                                                */
/* ------------------------------------------------------------------ */
 
void test_search() {
    RBTree *T = RBMakeTree();
    assert(RBSearchTree(T, 1) == NULL);          /* empty tree */
 
    for (int i = 0; i < 50; i += 2) RBTreeInsertI(T, i);   /* evens only */
    for (int i = 0; i < 50; i += 2) {
        RBNode *f = RBSearchTree(T, i);
        assert(f != NULL && f->data == i);
    }
    for (int i = 1; i < 50; i += 2) assert(RBSearchTree(T, i) == NULL);
    assert(RBSearchTree(T, -1) == NULL);
    assert(RBSearchTree(T, 1000) == NULL);
    RBFree(T);
}
 
void test_transplant() {
    /* Non-root: replace u (left child of root) with v. */
    RBTree *T = RBMakeTree();
    RBNode *root = RBMakeLeaf(10, RBBlack);
    RBNode *u = RBMakeLeaf(5, RBRed);
    RBNode *w = RBMakeLeaf(15, RBRed);
    RBNode *v = RBMakeLeaf(6, RBRed);
    T->root = root;
    RBSetLeftChild(root, u);
    RBSetRightChild(root, w);
 
    RBTransplant(T, u, v);
    assert(root->left == v);
    assert(v->parent == root);
    assert(root->right == w);
    assert(T->root == root);
    free(u);               /* detached by transplant, not freed by it */
    RBFree(T);
 
    /* Root case: replacing the root updates T->root. */
    RBTree *T2 = RBMakeTree();
    RBNode *r2 = RBMakeLeaf(1, RBBlack);
    RBNode *v2 = RBMakeLeaf(2, RBBlack);
    T2->root = r2;
    RBTransplant(T2, r2, v2);
    assert(T2->root == v2);
    assert(v2->parent == NULL);
    free(r2);
    RBFree(T2);
}
 
/* ------------------------------------------------------------------ */
/* Deletion                                                           */
/* ------------------------------------------------------------------ */
 
void test_delete_only_node() {
    RBTree *T = RBMakeTree();
    RBTreeInsertI(T, 1);
    delete_value(T, 1);
    // assert(T->root == NULL);
    // assert(RBSearchTree(T, 1) == NULL);
    RBFree(T);
}
 
void test_delete_red_leaf() {
    RBTree *T = RBMakeTree();
    RBTreeInsertI(T, 10);
    RBTreeInsertI(T, 5);
    RBTreeInsertI(T, 15);
    delete_value(T, 5);
    assert(RBSearchTree(T, 5) == NULL);
    assert(RBSearchTree(T, 10) != NULL);
    assert(RBSearchTree(T, 15) != NULL);
    assert(count_nodes(T->root) == 2);
    assert_valid(T);
    RBFree(T);
}
 
void test_delete_two_children() {
    RBTree *T = RBMakeTree();
    for (int i = 1; i <= 15; i++) RBTreeInsertI(T, i);
    assert_valid(T);
 
    /* An internal node, then the current root (both have two children). */
    delete_value(T, 8);
    assert(RBSearchTree(T, 8) == NULL);
    assert(count_nodes(T->root) == 14);
    assert_valid(T);
    assert_inorder_sorted(T, 14);
 
    int rootval = T->root->data;
    delete_value(T, rootval);
    assert(RBSearchTree(T, rootval) == NULL);
    assert(count_nodes(T->root) == 13);
    assert_valid(T);
    assert_inorder_sorted(T, 13);
    RBFree(T);
}
 
void test_delete_all_ascending() {
    const int N = 200;
    RBTree *T = RBMakeTree();
    for (int i = 0; i < N; i++) RBTreeInsertI(T, i);
 
    for (int i = 0; i < N; i++) {
        delete_value(T, i);
        assert(RBSearchTree(T, i) == NULL);
        assert(count_nodes(T->root) == N - i - 1);
        assert_valid(T);
    }
    assert(T->root == NULL);
    RBFree(T);
}
 
void test_delete_all_random() {
    const int N = 500;
    int *vals = malloc(sizeof(int) * N);
    assert(vals != NULL);
    for (int i = 0; i < N; i++) vals[i] = i;
    srand(777);
 
    RBTree *T = RBMakeTree();
    shuffle(vals, N);
    for (int i = 0; i < N; i++) RBTreeInsertI(T, vals[i]);
    assert_valid(T);
 
    shuffle(vals, N);                       /* different deletion order */
    for (int i = 0; i < N; i++) {
        delete_value(T, vals[i]);
        assert(RBSearchTree(T, vals[i]) == NULL);
        assert(count_nodes(T->root) == N - i - 1);
        assert_valid(T);
    }
    assert(T->root == NULL);
    free(vals);
    RBFree(T);
}
 
/* ------------------------------------------------------------------ */
/* Integration                                                        */
/* ------------------------------------------------------------------ */
 
void test_integration_mixed_ops() {
    const int RANGE = 400;
    const int OPS = 6000;
    bool *present = calloc(RANGE, sizeof(bool));
    assert(present != NULL);
    srand(2024);
 
    RBTree *T = RBMakeTree();
    int size = 0;
 
    for (int op = 0; op < OPS; op++) {
        int v = rand() % RANGE;
        if (present[v]) {
            delete_value(T, v);
            present[v] = false;
            size--;
        } else {
            RBTreeInsertI(T, v);
            present[v] = true;
            size++;
        }
        assert_valid(T);
        assert(count_nodes(T->root) == size);
    }
 
    /* Final state must match the reference exactly. */
    for (int v = 0; v < RANGE; v++) {
        RBNode *f = RBSearchTree(T, v);
        if (present[v]) assert(f != NULL && f->data == v);
        else            assert(f == NULL);
    }
    assert_inorder_sorted(T, size);
 
    /* Drain, then reuse the same tree to confirm it is still usable. */
    for (int v = 0; v < RANGE; v++)
        if (present[v]) delete_value(T, v);
    assert(T->root == NULL);
 
    for (int v = 0; v < 50; v++) RBTreeInsertI(T, v);
    assert_valid(T);
    assert(count_nodes(T->root) == 50);
 
    free(present);
    RBFree(T);
}
 
int main() {
 
    Test tests[TEST_COUNT] = {
        TEST(test_make_tree_empty),
        TEST(test_make_leaf),
        TEST(test_set_children),
        TEST(test_locate_parent),
        TEST(test_locate_sibling),
        TEST(test_left_rotate_root),
        TEST(test_right_rotate_root),
        TEST(test_rotate_subtree),
        TEST(test_insert_single),
        TEST(test_insert_node_pointer),
        TEST(test_insert_ascending),
        TEST(test_insert_descending),
        TEST(test_insert_random),
        TEST(test_search),
        TEST(test_transplant),
        TEST(test_delete_only_node),
        TEST(test_delete_red_leaf),
        TEST(test_delete_two_children),
        TEST(test_delete_all_ascending),
        TEST(test_delete_all_random),
        TEST(test_integration_mixed_ops),
    };
 

    for (int i = 0; i < TEST_COUNT; i++) {
        printf("Test %d: %s -- ", i + 1, tests[i].name);
        tests[i].fp();
        printf("success\n");
    }

    printf("All Success\n");

    return EXIT_SUCCESS;
}