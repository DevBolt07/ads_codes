// Implement a priority queue and apply it to problems such as job scheduling or Dijkstra’s algorithm. 
// Tasks ● Implement min/max heap. ● Solve one real-world application. 
// Input Requirements: 
// ● Elements with priority values 
// ● Operation choice (Insert / Delete / Peek)

#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int heap[MAX];
int size = -1;

void heapifyup(int k){
    while(k>0){
        int parent = (k-1)/2;
        if(heap[k]<heap[parent]){
            int t = heap[k];
            heap[k]=heap[parent];
            heap[parent]=t;
            k = parent;
        }
        else{
            break;
        }
    }
}

void heapifybelow(int k){
    while(1){
        int smallest = k;
        int left = 2*k + 1;
        int right = 2*k + 2;

        if(left <= size && heap[left]<heap[smallest]){
            smallest = left;
        }

        if(right <= size && heap[right]<heap[smallest]){
            smallest = right;
        }

        if(smallest != k){
            int t = heap[smallest];
            heap[smallest]=heap[k];
            heap[k]=t;
            k = smallest;
        }
        else{
            break;
        }
        
    }
}

void insert(int val){
    if(size==MAX-1){
        printf("\noverflow condition");
        return;
    }
    size++;
    heap[size]=val;
    heapifyup(size);
}



void deletemin(){
    if(size==-1){
        printf("\nunderflow condition");
        return;
    }
    printf("\ndeleted %d",heap[0]);
    heap[0]=heap[size];
    size--;
    heapifybelow(0);
}

void peek(){
    if(size == -1){
        printf("\nempty queue");
        return;
    }
    printf("\npeek element %d",heap[0]);
}

void display(){
    printf("\nelements : ");
    for(int i =0; i<=size; i++){
        printf("%d ",heap[i]);
    }
}

void jobscheduling(){
    if(size == -1){
        printf("\nempty queue");
        return;
    }
    while(size>=0){
        printf("\nhighest priority el : %d ",heap[0]);
        deletemin();
    }
}

int main(){
    while(1){
        printf("\n1.insert");
        printf("\n2.delete");
        printf("\n3.peek");
        printf("\n4.jobscheduling");
        printf("\n5.display");
        printf("\n6.exit");
    
        int choice;
        printf("\nenter choice : ");
        scanf("%d",&choice);
        int val;


    switch(choice){
        case 1 : 
            printf("\nenter val : ");
            scanf("%d",&val);
            insert(val);
            break;
        case 2 : 
            deletemin();
            break;
        case 3 : 
            peek();
            break;
        case 4 : 
            jobscheduling();
            break;
        case 5 : 
            display();
            break;
        case 6 :
            exit(0);
            break;
        default : 
            printf("\nenter valid choice");
        
    }
    }
    return 0;
}
