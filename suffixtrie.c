// Implement a suffix tree for a given string and perform pattern matching. 
// Tasks ● Build suffix tree. ● Perform substring queries. 
// Input Requirements: ● Input string ● Pattern to search

#include <stdio.h>
#include <stdlib.h>
#include<string.h>

struct node{
    struct node *child[26];
    int eow;
};

struct node *root = NULL;

struct node *createnode(){
    struct node *newnode = (struct node *)malloc(sizeof(struct node));
    for(int i =0; i<26; i++){
        newnode->child[i]=NULL;
    }
    newnode->eow = 0;
    return newnode;
}

void insert(char *word){
    struct node *p = root;
    int idx;
    for(int i = 0; word[i]!='\0'; i++){
        idx = word[i] - 'a';
        if(p->child[idx]==NULL){
            p->child[idx]=createnode();
        }
        p = p->child[idx];
    }
    p->eow = 1;
}

void buildsuffix(char *word){
    int n = strlen(word);

    for(int i = 0; i<n; i++){
        insert(word+i);
    }
}

void search(char *word){
    struct node *p = root;
    int idx;
    for(int i = 0; word[i]!='\0'; i++){
        idx = word[i]-'a';
        if(p->child[idx]==NULL){
            printf("\nsuffix not found");
            return;
        }
        p = p->child[idx];
    }
    printf("\nsuffix found");
}

void display(struct node *root,int level){
    struct node *p = root;
    for(int i = 0; i<26; i++){
        if(p->child[i]!=NULL){
            for(int j = 0; j<level; j++){
                printf(" ");
            }
            printf("|--%c",i+'a');
            if(p->child[i]->eow==1){
                printf("$");
            }
            printf("\n");
            display(p->child[i],level+1);
        }
    }
}


int main(){
    root = createnode();
    while(1){    
        printf("\n1.insert");
        printf("\n2.search suffix");
        printf("\n3.display");
        printf("\n4.exit");

        int choice;
        printf("\nenter choice : ");
        scanf("%d",&choice);

        switch(choice){
            case 1 : 
                printf("\nenter word : ");
                char word[100];
                scanf("%s",word);
                buildsuffix(word);
                break;
            case 2 :
                printf("\nenter suffix to search : ");
                char query[100];
                scanf("%s",query);
                search(query);
                break;
            case 3  : 
                display(root,0);
                break;
            case 4 :
                exit(0);
                break;
            default : 
                printf("\ninvalid choice");
        }
    }
    return 0;
}