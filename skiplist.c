#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX_LEVEL 4

// Node Structure
struct node{
    int val;
    struct node *forward[MAX_LEVEL + 1];
};

// Create Node
struct node *createNode(int data){

    struct node *newnode =
        (struct node *)malloc(sizeof(struct node));

    newnode->val = data;

    for(int i = 0; i <= MAX_LEVEL; i++){
        newnode->forward[i] = NULL;
    }

    return newnode;
}

// Random Level Generator
int randomLevel(){

    int level = 0;

    while(rand() % 2 && level < MAX_LEVEL){
        level++;
    }

    return level;
}

// Insert Function
void insert(struct node *header, int *level, int val){

    struct node *update[MAX_LEVEL + 1];

    struct node *current = header;

    // Traverse from highest level
    for(int i = *level; i >= 0; i--){

        while(current->forward[i] != NULL &&
              current->forward[i]->val < val){

            current = current->forward[i];
        }

        update[i] = current;
    }

    current = current->forward[0];

    // Insert only if not duplicate
    if(current == NULL || current->val != val){

        int rlevel = randomLevel();

        // Update list level
        if(rlevel > *level){

            for(int i = *level + 1; i <= rlevel; i++){
                update[i] = header;
            }

            *level = rlevel;
        }

        struct node *newnode = createNode(val);

        // Insert node at all levels
        for(int i = 0; i <= rlevel; i++){

            newnode->forward[i] =
                update[i]->forward[i];

            update[i]->forward[i] = newnode;
        }
    }
}

// Display Skip List
void display(struct node *header, int level){

    printf("\nSkip List:\n");

    for(int i = 0; i <= level; i++){

        struct node *node = header->forward[i];

        printf("Level %d : ", i);

        while(node != NULL){

            printf("%d ", node->val);

            node = node->forward[i];
        }

        printf("\n");
    }
}

int main(){

    int n, seed;

    int level = 0;

    struct node *header = createNode(-1);

    printf("Enter Number of Elements : ");
    scanf("%d", &n);

    printf("Enter Random Seed : ");
    scanf("%d", &seed);

    srand(seed);

    printf("Enter Elements :\n");

    for(int i = 0; i < n; i++){

        int val;

        scanf("%d", &val);

        insert(header, &level, val);
    }

    display(header, level);

    printf("\nExpected Average Complexity:\n");
    printf("Insertion : O(log n)\n");
    printf("Search : O(log n)\n");

    return 0;
}