# Intro
Name: Nathaniel Levison.17

Date: 11/19/2026

This is the Red-Black tree final project report. This report has a couple of parts, which will all be explained. See the end of this report for my references. I will give extra details about certain design choices I made in order to prove that this is my original work. Ha, it's so human!

# Usage

## Requirements
* gcc
* java
* make
* a display server (you most likely do)
* Linux (hasn't been tested elsewhere)

## Compilation

* In your shell, in the folder with the project, run `make -r`.
* This will compile and create the `main` and `test` executables, and the `viewer.jar`.
* Then, run `./main`.

## Executables
* Run `main` to make an example tree and display it.
* Run `test` to run the test suite.
* Run `viewer.jar` to display the tree exported to `rb_tree_output.txt`.

# Explanation

This project has a few important sections. It is primarily composed of the following:
* A C implementation of a Red-Black tree
* A C testing script
* A Java program to view the tree
* A C program to run all of them

## C Implementation of Red-Black Tree

The Red-Black Tree is implemented in `rbtree.c` and documented in `rbtree.h`. It provides functions to insert, delete, rotate, fix, search, and manage the memory of the tree. It also provides functionality to output a string representation of the tree either to stdout, or a provided file.

In `main`, the file output functionality is used to output the tree to a file, then pass that file path to the java viewer, which will read that file back and load it in. The reason the string isn't directly passed to the java, is because to run the java, the main script uses `int system(const char *command)`, which is a constant string. Additionally, even if you could dynamically put strings here, there are tree length issues, and memory overflow, and a ton of other issues. This is the best way.

The Red-Black Tree is represented as two structures: `RBTree` and `RBNode`, both defined in `rbtree.h`. The `RBTree` merely holds one member: `RBNode *root`. Upon initialization, this root is null. Speaking of, there is no sentinel `NIL` value, it is instead null pointers (i.e. `NULL`). The `RBNode` is the important part; it is defined as follows:

```c
typedef struct RBNode {
    struct RBNode *left;
    struct RBNode *right;
    struct RBNode *parent;
    int data;
    RBColor color;
} RBNode;
```

_Note that `RBColor` is just a macro for `bool`, `RBRed` a macro for `1`, and `RBBlack` for `0`._

The `RBNode` is initialized as an orphan; that is, `*left`, `*right`, and `*parent` are all initialized as null pointers. It can later be inserted, or, for convenience, one may use the `void RBTreeInsertI(RBTree *T, int n)` function instead.

All of the location, insertion, deletion, fixing up, and transplantation are just translations of the pseudocode in the slides, with some minor changes for bug fixes. 

### RBTreeInsert

In `void RBTreeInsert(RBTree *T, RBNode **z)`, first, it handles the edge case where the tree is empty. In that case, it simply puts `z` in as the root and sets it to black.

In the general case, it begins by finding a suitable parent for the node. Using `RBLocateParent`, the tree is binary searched for a position that is empty and is in the correct order for a BST.

It sets the parent of `z` to that node, and after handling edge cases, either makes `z` the left or the right child of the parent. Lastly, it prepares for the fixup by setting `z` to red, and calling `RBInsertFixup`.

`RBInsertFixup` is meant to fix the ordering and coloring of a tree after an insertion. The insertion can break two rules:

1. A red node can not have a red child
2. Every path from the root to `NULL` has the same number of black nodes

The way to fix the tree depends on the new node's uncle. If the uncle is red, it begins with `RBInsertFixupA`, which recolors the uncle and grandparent, and then traverses upwards to continue recoloring.

`RBInsertFixupB` and `RBInsertFixupC` are called next if the first operation did not manage to fix the uncle. If `z` is an inner child (i.e. it is the right child of a left parent, or the left child of a right parent), then `RBInsertFixupB` is called. It rotates the parent of `z` appropriately to fix the ordering. Then, `RBInsertFixupC` is called. This rotates the grandparent of `z`, such that the parent becomes the root of the subtree. It recolors that parent black and the old grandparent red, which will fix the red-red conflict while preserving the black node count.

The loop then continues. Once the loop is done, the tree's root is set to black, and the function is done.

### RBDelete

In `void RBDelete(RBTree T, RBNode z)`, it saves the color of the node that is being removed in `c`, and sets `x` to the node that takes its place, with `xParent` as its parent. The parent is tracked separately because `x` can be `NULL` (this is the bug I talked about earlier).

If `z` has one child, or less, `RBTransplant` replaces `z` with that child, simply. If `z` has two children, `RBSearchMin` finds the successor in the right subtree, calls it `y`, and `y` is moved into the position of `z`. `y` takes the color of `z`, so the only color that actually disappears is the original color of `y`, which was saved earlier in `c`.

Lastly, if `c` is black, `RBDeleteFixup` is called. Either way, `z` is freed from memory, and then the fixup happens. `RBDeleteFixup` is meant to fix the coloring of a tree after a black node is removed. As mentioned earlier, the deletion can break two rules:

1. A red node can not have a red child
2. Every path from the root to `NULL` has the same number of black nodes

Every path through the removed spot is now one black node short.

If `w` is red, it is recolored black and the parent red, and the parent is rotated left. Then the next case also applies here.

If `w` is black and both of its children are black, `w` is colored red, and the black node is moved up by setting `x` to its parent. The loop then continues. This is the only case that moves up the tree.

If `w` is black, its right child is black, and its left child is red, `w` is rotated right and recolored. This converts the tree into the next case.

If `w` is black and its right child is red, `w` takes the color of the parent, the parent and the right child are colored black, and the parent is rotated left. This gets rid of the extra black node, so the loop ends.

Once the loop is done, it sets `x` to black, and the function is done.

### RBLeftRotate & RBRightRotate

The model for this functionality comes from wikipedia. The animation on that page is VERY helpful; if I may be so bold to suggest, I think using that animation could really help students understand what a tree rotation is.

I digress. It doesn't have to change alpha or gamma, so only beta gets tossed around, and the parents get moved around too. The code _was_ a lot simpler, but it had to be made more complex because the parent sometimes became a null reference and it was really stupid, I forgot how I fixed it. This function runs in $\Theta(1)$ time.

### RBPrintNode / RBPrint / RBFilePrintNode / RBFilePrint

This suite of functions outputs the contents of a tree to stdout or a file. It prints each node as its number, and then `B` for black or `R` for red. Its children are in parenthesis next to it, and if necessary, null children are represented as hyphens. For example, a RB tree containing 1, 2, 3, and 5 would be represented as `2B(1B,5B(3R,-))`. I chose this representation because we used something similar in Software II, and it was pretty easy for me to read for debugging purposes.

This representation is either printed to the console, or, printed to a file for use by the viewer.
By the way, whenever there are functions RBSomething and RBTreeSomething, the Tree version just calls the normal version on the root node.

I would do a full runtime analysis on this, but I don't know the runtime of the `printf` or file management system calls. If we say that `printf` runs in $\Theta(x)$ time, and the other system calls in constant time, then these functions run in $\Theta(\log(n))

### RBSearchTree / RBSearch / RBSearchMin

The search function recursively searches the tree until it finds the value.

### RBFree / RBFreeNode
This traverses the tree, and frees itself as it goes. The Tree version then frees itself. This runs in 

### RBDeleteFixup
This one broke a lot. The original pseudocode translation actually didn't work, so with the help of the internet, I modified the implementation, with a lot of copy-pasting... it's not good code but it works ;)

## Testing Framework

The C implementation also comes with a testing executable, which will run some hard-coded tests. The utility functions used within were created with the _assistance_ of Claude; they were not entirely created by it. However, an explanation will follow.

The testing code is within `test.c`. It has a few helper functions, and about 20 test cases. Now, with Java, functions can have decorators and can be dynamically iterated over and all this fancy schmancy stuff. C doesn't do that. So, in order to make the tests easier to iterate over, I used function pointers.

I had recently learned about function pointers in Systems I, so I was eager to put them to work. Every test is stored with the following struct:

```c
typedef struct Test {
    void (*fp)();
    char* name;
} Test;
```
The `*fp` member is a pointer to a `void` function, with no parameters, that is the test case. It also stores a pointer to a string `*name` that is the name of the test case (which is printed to indicate the test is running). These tests are created using the `TEST` macro, seen below:

```c
#define TEST(f) { f, #f }
```

Thanks to the revolutionary World Wide Web, I found that using `#f` with a function macro would literally be the string passed in- even if it's a function! Using this macro, it becomes easy to make a list of test cases. With this list, the code iterates over it, prints out what its doing, runs the code, and if it doesn't fail (an assertion was false) then it prints "success", and continues. Afterwards, it will let you know that it succeeded with everything.

The test cases cover most of the functionality of the RB tree. Claude helped me by listing what I should be covering, and with a select few test cases (as outlined in the AI disclosure). They cover the api itself and some of the internal functionality, and there are a few integration tests as well.

## Viewer

The Java viewer may seem out of place... which is because it is out of place. Good eye. I had no idea how to open a window in C, let alone draw to it... so I just stole some code from my high school code folder and edited it.

The viewer is run by a system call in the C code, which opens the jar and provides the file path to `rb_tree_output.txt`. This file contains a tree in the format of `{data}{color}({left},{right})`. An example:

![a red-black tree](img/wikipedia_rbtree_example.png)

This tree is represented as `26B(24R(22B,25B),29B(-,30R))`. The hyphen means there is no left child but there is a right child. It's technically not needed but it made it easier to read at a glance. I used this representation because it's what I learned in Software II, thus I used it as the string representation for my debugging code.

Anyway, the java program opens this file, reads in the line, and creates a tree from it. It then just draws the tree, layer by layer. The aforementioned tree appears as follows:

![the same red-black tree as seen in the viewer](img/wikipedia_rbtree_result.png)

By the way, if you try to run this, you may not have the `FreeMono` font. To change this, go to line 55 of `viewer/Viewer.java`, and change the name of that font. To see the list of fonts, you can look in the terminal after you ran the viewer.

# References

### AI
Whenever AI was used, I usally explain so in this report, but I will also list the uses here. Generally, when I needed advice I used ChatGPT, and when I needed code snippets I used Claude.

1. Used Claude to find a bug in `RBDelete`, where it pointed out that the parent should be stored in a variable so that when its child's pointer variable is changed, the code doesn't mistakenly operate on the new node's parents.
2. Used Claude to find and fix a bug in `RBDeleteFixup`. I was improperly handling the case where neither the left nor right sibling are black, both when the node to delete is the left child and when it is the right child. Claude rewrote my original code to handle the three cases properly- its comments can be seen in line 296 and on in `rbtree.c`.
3. Used ChatGPT to decide what functionality to test in the test program, and how to do so.
4. Used Claude to help create the `check_node`, `assert_valid`, `count_nodes`, `inorder`, and `assert_inorder_sorted` helper functions in `test.c`.
5. Used Claude to help create the `test_rotate_subtree`, `test_insert_random`, and `test_delete_all_random` tests.
6. Used ChatGPT to figure out how to get the Java executable to be in a different directory, because I was having a strange bug. It told me to use a jar instead. It was right, I was being dumb

I also want to point something out. Whoever is reading this, do _not_ take this personally, but I find it curious that we are required to very carefully disclose our AI use and are heavily restricted on what we can use it for, when the project description itself is most certainly AI generated.

First of all, it's clearly outputted in the format responding to a question like "give me a lesson layout for a final project where students do blah blah blah", because first, it says "Project Title" and "Project Description", and... it's just obvious! The way it bolds things, and the way it puts it in an ordered list, and hte way it talks about deliverables and benefits is really obvious. I've been studying and following the developments of AI since GPT 2, and thus it is beyond obvious to me.

It makes me feel like this final project is just busy work. I learned about red-black trees, sure, but half of the deliverables and requirements of this project are clearly empty padding. The visualization tool adds nothing to the learning experience and does nothing to demonstrate understanding of the data structure. Same applies with the testing suite.

Oh, and lastly, GPTZero is 100% confident the project description was AI generated.

![gptzero is 100 confident that the description is ai](img/gptzero_proj_desc.png)

This whole final project is slightly insulting. I responsibly used and disclosed AI, and carefully wrote all of this code to finish this project OVER BREAK, and yet I know most of my classmates will just have Claude do the whole thing for them... and now I learned that the project itself is AI. What am I learning here? I'm paying tens of thousands of dollars in out-of-state tuition fees. If I wanted to learn from AI, I wouldn't be here. So please, in the future, at least disclose that the project was made from AI. Please.

### Other

These sources are ordered by how important they were to this project. Any courses mentioned are either from The Ohio State University, or from my high school.

- Lecture slides from Foundations II
- https://en.wikipedia.org/wiki/Tree_rotation
- https://en.wikipedia.org/wiki/Red%E2%80%93black_tree
- https://en.wikipedia.org/wiki/Red%E2%80%93black_tree#/media/File:BulkInsert_JoinBased_SplitTree.svg
- Lecture slides from Systems I
- https://www.geeksforgeeks.org/dsa/introduction-to-red-black-tree/
- https://www.geeksforgeeks.org/dsa/red-black-tree-vs-avl-tree/
- Code snippets from my Honors Computer Science class back in HS
- https://stackoverflow.com/questions/24278648/how-to-change-font-in-java-gui-application
- https://stackoverflow.com/questions/10507264/how-to-use-macro-argument-as-string-literal
- https://nothingleaves.com/tools/memory-layout-visualizer/
- https://en.wikipedia.org/wiki/C_dynamic_memory_allocation