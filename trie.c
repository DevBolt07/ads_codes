// Implement a trie supporting insertion, search, and prefix queries. 
// Tasks ● Insert a dictionary of words. ● Perform prefix matching. 
// Input Requirements: ● Number of strings ● Strings (lowercase alphabets) ● Prefix for search

#include <stdio.h>
#include<stdlib.h>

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
    struct node * p = root;
    int idx;
    for(int i = 0; word[i]!='\0'; i++){
        idx = word[i]-'a';
        if(p->child[idx]==NULL){
            p->child[idx]=createnode();
        }
        p = p->child[idx];
    }
    p->eow = 1;
}

void search(char *word){
    struct node * p = root;
    int idx;
    for(int i = 0; word[i]!='\0'; i++){
        idx = word[i]-'a';
        if(p->child[idx]==NULL){
            printf("\nword not found");
            return;
        }
        p = p->child[idx];
    }
    if(p->eow==1){
        printf("\nword founnd");
    }
    else{
        printf("\nword not found");
    }
}

void display(struct node *root , int level){
    struct node * p = root;

    for(int i = 0; i<26; i++){
        if(p->child[i]!=NULL){
            for(int j = 0; j<level; j++){
                printf(" ");
            }       
            printf("|--%c",i+'a');
            if(p->child[i]->eow == 1){
                printf("*");
            }  
            printf("\n");
            display(p->child[i],level+1);         
        }
    }
}

void prefix(char *preefixword){
    struct node *p = root;
    int idx;
    for(int i = 0; preefixword[i]!='\0'; i++){
        idx = preefixword[i] - 'a';
        if(p->child[idx]==NULL){
            printf("\nprefix not found");
            return;
        }
        p = p->child[idx];
    }
    
    printf("\nprefix found");
}

int main(){
    root = createnode();
    while(1){    
        printf("\n1.insert");
        printf("\n2.search");
        printf("\n3.display");
        printf("\n4.prefix");
        printf("\n5.exit");

        int choice;
        printf("\nenter choice : ");
        scanf("%d",&choice);

        switch(choice){
            case 1 : 
                printf("\nenter word : ");
                char word[100];
                scanf("%s",&word);
                insert(word);
                break;
            case 2 :
                printf("\nenter word to search : ");
                char query[100];
                scanf("%s",&query);
                search(query);
                break;
            case 3  : 
                display(root,0);
                break;
            case 4 : 
                printf("\nenter prefix to search : ");
                char preefixword[100];
                scanf("%s",&preefixword);
                prefix(preefixword);
                break;
            case 5 :
                exit(0);
                break;
            default : 
                printf("\ninvalid choice");
        }
    }

    
}