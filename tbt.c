#include<stdio.h>
#include<stdlib.h>
#include<time.h>

// Construct a TBT. 
// ● Implement inorder and preorder traversals without recursion. 
// ● Analyze time complexity.
// ● Number of nodes (n) ● Node values (integers) ● Traversal choice (inorder / preorder)


struct node{
    int data;
    struct node *left , *right;
    int lthread , rthread;
};

struct node *root = NULL;

void insertTBT(int val){
    struct node *ptr = root;
    struct node *parent = NULL;

    while(ptr != NULL){
        if(val == ptr->data){
            return;
        }

        parent = ptr;

        if(val < ptr->data){
            if(ptr->lthread==0){
                ptr = ptr->left;
            }
            else{
                break;
            }
        }
        else{
            if(ptr->rthread==0){
                ptr = ptr->right;
            }
            else{
                break;
            }
        }
    }


    struct node *newnode = (struct node *)malloc(sizeof(struct node));  
    newnode->data = val;
    newnode->lthread = 1;
    newnode->rthread = 1;
    newnode->left = NULL;
    newnode->right = NULL;

    if(parent == NULL){
        root = newnode;
        newnode->left = NULL;
        newnode->right = NULL;
    }
    else if(val < ptr->data){
        newnode->left = parent->left;
        newnode->right = parent;
        parent->left = newnode;
        parent->lthread = 0;
    }
    else{
        newnode->right = parent->right;
        newnode->left = parent;
        parent->right = newnode;
        parent->rthread = 0;
    }  

}

struct node * leftmost(struct node *n){
    while(n!=NULL && n->lthread==0){
        n = n->left;
    }
    return n;
}

void inorderTBT(){
    struct node *cur = leftmost(root);

    while(cur!=NULL){
        printf("%d ",cur->data);
        if(cur->rthread == 1){
            cur = cur->right;
        }
        else{
            cur = leftmost(cur->right);
        }
    }
}

void preorderTBT(){
    struct node *cur = root;

    while(cur!=NULL){
        printf("%d ",cur->data);

        if(cur->lthread==0){
            cur = cur->left;
        }
        else if(cur->rthread==0){
            cur = cur->right;
        }
        else{
            while(cur != NULL && cur->rthread == 1){
                cur = cur->right;
            }
            if(cur != NULL){
                cur = cur->right;
            }
        }
    }
}

int main(){
    int n;
    printf("enter number of nodes : ");
    scanf("%d",&n);

    int val;
    // printf("\nenter node values : ");
    // for(int i = 0; i<n; i++){
    //     scanf("%d",&val);
    //     insertTBT(val);
    // }

    for(int i =0; i<n; i++){
        val = rand()%1000;
        insertTBT(val);
    }

    clock_t start;
    clock_t end;


    while(1){
        printf("\n1.inroder traversal");
        printf("\n2.preorder traversal");
        printf("\nexit");

        int choice;
        printf("\nenter choice : ");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                start = clock();
                inorderTBT();
                end = clock();
                printf("\ntime complexity : %lf",(double)(end-start)/CLOCKS_PER_SEC);
                break;
            case 2:
                start = clock();
                preorderTBT();
                end = clock();
                printf("\ntime complexity : %lf",(double)(end-start)/CLOCKS_PER_SEC);
                break;
            case 3:
                exit(0);
            default :
                printf("envalid choice");
        }
    }

}