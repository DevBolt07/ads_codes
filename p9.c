#include <stdio.h>
#include <stdlib.h>

#define MAX 10  

typedef struct {
    int x1, y1, x2, y2;
    char name[10];
} Rectangle;

Rectangle tree[MAX];
int count = 0;

int isOverlap(Rectangle a, Rectangle b) {
    // If one rectangle is completely to left/right/top/bottom → no overlap
    if (a.x2 < b.x1 || a.x1 > b.x2 || 
        a.y2 < b.y1 || a.y1 > b.y2)
        return 0;

    return 1; // Overlap exists
}

void insert(Rectangle r) {
    if (count < MAX) {
        tree[count++] = r;
    } else {
        printf("Tree is full!\n");
    }
}

void search(Rectangle query) {
    printf("Rectangles overlapping with query:\n");

    for (int i = 0; i < count; i++) {
        if (isOverlap(tree[i], query)) {
            printf("%s ", tree[i].name);
        }
    }
    printf("\n");
}

int main() {

    Rectangle r1 = {1, 1, 3, 3, "R1"};
    Rectangle r2 = {4, 4, 6, 6, "R2"};
    Rectangle r3 = {2, 5, 5, 8, "R3"};
    Rectangle r4 = {7, 2, 9, 4, "R4"};

    insert(r1);
    insert(r2);
    insert(r3);
    insert(r4);

    Rectangle query = {2, 2, 5, 5, "Q"};

    search(query);

    return 0;
}