#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef enum { HEAD, ENTRY } Tag;

typedef struct MatrixNode *MatrixPointer;

typedef struct MatrixNode {
    Tag tag;
    union {
        struct {
            int row, col, value;
            MatrixPointer right, down;
        } entry;
        struct {
            MatrixPointer next;
        } head;
    } u;
} MatrixNode;

int main() {
    MatrixPointer hdnode[MAX + 1], temp, last;
    MatrixPointer rowLast[MAX], colLast[MAX];
    int rows, cols, terms, max;
    int i, j, r, c, value, count, sum;

    printf("Enter rows, columns and terms: ");
    scanf("%d%d%d", &rows, &cols, &terms);

    if (rows <= 0 || cols <= 0 || rows > MAX || cols > MAX ||
        terms < 0 || terms > rows * cols) {
        printf("Invalid matrix size or number of terms\n");
        return 0;
    }

    max = rows > cols ? rows : cols;
    count = 0;

    for (i = 0; i <= max; i++) {
        hdnode[i] = (MatrixPointer)malloc(sizeof(MatrixNode));
        if (hdnode[i] == NULL) {
            printf("Memory allocation failed\n");
            return 0;
        }
        count++;
    }

    for (i = 0; i < max; i++) {
        hdnode[i]->tag = HEAD;
        hdnode[i]->u.head.next = hdnode[i];
        rowLast[i] = hdnode[i];
        colLast[i] = hdnode[i];
    }

    hdnode[max]->tag = HEAD;
    hdnode[max]->u.head.next = hdnode[0];

    printf("Enter row, column and value of each nonzero term:\n");

    for (i = 0; i < terms; i++) {
        scanf("%d%d%d", &r, &c, &value);

        if (r < 0 || r >= rows || c < 0 || c >= cols || value == 0) {
            printf("Invalid nonzero term\n");
            return 0;
        }

        temp = (MatrixPointer)malloc(sizeof(MatrixNode));
        if (temp == NULL) {
            printf("Memory allocation failed\n");
            return 0;
        }
        count++;

        temp->tag = ENTRY;
        temp->u.entry.row = r;
        temp->u.entry.col = c;
        temp->u.entry.value = value;

        temp->u.entry.right = rowLast[r]->u.entry.right;
        rowLast[r]->u.entry.right = temp;
        rowLast[r] = temp;

        temp->u.entry.down = colLast[c]->u.entry.down;
        colLast[c]->u.entry.down = temp;
        colLast[c] = temp;
    }

    for (i = 0; i < rows; i++)
        rowLast[i]->u.entry.right = hdnode[i];

    for (i = 0; i < cols; i++)
        colLast[i]->u.entry.down = hdnode[i];

    printf("\nSparse Matrix:\n");

    for (i = 0; i < rows; i++) {
        temp = hdnode[i]->u.entry.right;
        for (j = 0; j < cols; j++) {
            if (temp != hdnode[i] && temp->u.entry.col == j) {
                printf("%5d", temp->u.entry.value);
                temp = temp->u.entry.right;
            } else {
                printf("%5d", 0);
            }
        }
        printf("\n");
    }

    printf("\nTotal allocated nodes = %d\n", count);
    printf("Expected nodes = %d\n", max + terms + 1);

    if (count == max + terms + 1)
        printf("Node count verified\n");
    else
        printf("Node count mismatch\n");

    printf("\nColumn sums:\n");

    for (i = 0; i < cols; i++) {
        sum = 0;
        temp = hdnode[i]->u.entry.down;

        while (temp != hdnode[i]) {
            sum += temp->u.entry.value;
            temp = temp->u.entry.down;
        }

        printf("Column %d sum = %d\n", i, sum);
    }

    for (i = 0; i < rows; i++) {
        temp = hdnode[i]->u.entry.right;
        while (temp != hdnode[i]) {
            last = temp;
            temp = temp->u.entry.right;
            free(last);
        }
    }

    for (i = 0; i <= max; i++)
        free(hdnode[i]);

    return 0;
}

