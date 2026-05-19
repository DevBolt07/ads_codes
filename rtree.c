// Design an R-Tree for storing rectangles and perform spatial queries. 
// Tasks ● Implement insertion. ● Perform overlap queries. 
// Input Requirements: ● Rectangles defined by coordinates ● Query window

#include<stdio.h>
#include<stdlib.h>

#define MAX 10

typedef struct{
    int x1,y1,x2,y2;
    char name[10];
}Rectangle;

Rectangle tree[MAX];
int count = 0;

void insert(Rectangle r){
    if(count==MAX){
        printf("\ntree is full");  
        return; 
    }
    tree[count]=r;
    count++;
}

void display(){
    printf("\nStored Rectangles:");
    for(int i = 0; i<count; i++){
        printf("\n%s ",tree[i].name);
        printf("%d,%d,%d,%d",tree[i].x1,tree[i].x2,tree[i].y1,tree[i].y2);
    }
    printf("\n");
}


int isoverlap(Rectangle a, Rectangle b){
    if(a.x1 > b.x2 || a.x2 < b.x1 || a.y1 > b.y2 || a.y2 < b.y1){
        return 0;
    }
    return 1;
}

void overlapQuery(Rectangle r){
    for(int i = 0; i<count; i++){
        if(isoverlap(tree[i],r)){
            printf("\noverlaping");
            return;
        }
    }
    printf("\nno overlap");
}

int main(){
    Rectangle r;
    while(1){
        printf("\n1.insert : ");
        printf("\n2.overlap : ");
        printf("\n3.display : ");
        printf("\n4.exit");

        int choice;
        printf("\nenter choice : ");
        scanf("%d",&choice);
        switch(choice){
            case 1 :
                printf("enter rectangle values (x1,x2,y1,y2)");
                scanf("%d,%d,%d,%d",&r.x1,&r.x2,&r.y1,&r.y2);
                printf("enter name : ");
                char name[10];
                scanf("%s",r.name);
                insert(r);
                break;
            case 2 :
            Rectangle q;

                printf("\nEnter Query Window Coordinates:\n");

                printf("Enter x1 y1 x2 y2 : ");

                scanf("%d%d%d%d",
                      &q.x1,
                      &q.y1,
                      &q.x2,
                      &q.y2);
                overlapQuery(q);
                break;
            case 3 :
                    display();
                    break;
            case 4 : 
                    exit(0);
                    break;
            case 5 :
                    printf("\ninvalid input");
        }
        
    }
    return 0;
}