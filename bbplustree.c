// Design B-Tree and B+ Tree structures with insertion and search operations. 
// Tasks ● Implement node splitting. ● Compare internal node structure. 
// Input Requirements: ● Order of the tree (m) ● Keys for insertion ● Search key

#include <stdio.h>
#include <stdlib.h>

#define MAX 3
#define MIN 2

struct BTreeNode{
    int keys[MAX];
    struct BTreeNode *child[MAX + 1];
    int count;
    int leaf;
};

struct BTreeNode *root = NULL;

// Create Node
struct BTreeNode *createNode(int leaf){

    struct BTreeNode *newnode =
        (struct BTreeNode *)malloc(sizeof(struct BTreeNode));

    newnode->count = 0;
    newnode->leaf = leaf;

    for(int i = 0; i < MAX + 1; i++){
        newnode->child[i] = NULL;
    }

    return newnode;
}

// Split Child
void splitChild(struct BTreeNode *parent, int i){

    struct BTreeNode *full = parent->child[i];

    struct BTreeNode *newnode = createNode(full->leaf);

    newnode->count = MIN - 1;

    // move keys
    for(int j = 0; j < MIN - 1; j++){
        newnode->keys[j] = full->keys[j + MIN];
    }

    // move children
    if(full->leaf == 0){

        for(int j = 0; j < MIN; j++){
            newnode->child[j] = full->child[j + MIN];
        }
    }

    full->count = MIN - 1;

    // shift children
    for(int j = parent->count; j >= i + 1; j--){
        parent->child[j + 1] = parent->child[j];
    }

    parent->child[i + 1] = newnode;

    // shift keys
    for(int j = parent->count - 1; j >= i; j--){
        parent->keys[j + 1] = parent->keys[j];
    }

    parent->keys[i] = full->keys[MIN - 1];

    parent->count++;
}

// Insert Non Full
void insertNonFull(struct BTreeNode *node, int key){

    int i = node->count - 1;

    // leaf node
    if(node->leaf){

        while(i >= 0 && key < node->keys[i]){

            node->keys[i + 1] = node->keys[i];

            i--;
        }

        node->keys[i + 1] = key;

        node->count++;
    }

    else{

        while(i >= 0 && key < node->keys[i]){
            i--;
        }

        i++;

        if(node->child[i]->count == MAX){

            splitChild(node, i);

            if(key > node->keys[i]){
                i++;
            }
        }

        insertNonFull(node->child[i], key);
    }
}

// Insert
void insert(int key){

    if(root == NULL){

        root = createNode(1);

        root->keys[0] = key;

        root->count = 1;

        return;
    }

    // root full
    if(root->count == MAX){

        struct BTreeNode *newroot = createNode(0);

        newroot->child[0] = root;

        splitChild(newroot, 0);

        int i = 0;

        if(key > newroot->keys[0]){
            i++;
        }

        insertNonFull(newroot->child[i], key);

        root = newroot;
    }

    else{
        insertNonFull(root, key);
    }
}

// Search
void search(struct BTreeNode *node, int key){

    int i = 0;

    while(i < node->count && key > node->keys[i]){
        i++;
    }

    if(i < node->count && key == node->keys[i]){

        printf("\nKey Found");

        return;
    }

    if(node->leaf){

        printf("\nKey Not Found");

        return;
    }

    search(node->child[i], key);
}

// Display
void display(struct BTreeNode *node){

    if(node != NULL){

        int i;

        for(i = 0; i < node->count; i++){

            if(node->leaf == 0){
                display(node->child[i]);
            }

            printf("%d ", node->keys[i]);
        }

        if(node->leaf == 0){
            display(node->child[i]);
        }
    }
}

int main(){

    int choice, key;

    while(1){

        printf("\n1. Insert");
        printf("\n2. Search");
        printf("\n3. Display");
        printf("\n4. Exit");

        printf("\nEnter Choice : ");
        scanf("%d", &choice);

        switch(choice){

            case 1:

                printf("\nEnter Key : ");
                scanf("%d", &key);

                insert(key);

                break;

            case 2:

                printf("\nEnter Search Key : ");
                scanf("%d", &key);

                search(root, key);

                break;

            case 3:

                printf("\nB-Tree Elements : ");

                display(root);

                break;

            case 4:

                exit(0);

            default:

                printf("\nInvalid Choice");
        }
    }

    return 0;
}