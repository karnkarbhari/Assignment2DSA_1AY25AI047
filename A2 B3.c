
#include <stdio.h>
#define MEMORY_SIZE 12

int memory[MEMORY_SIZE];
int top[12], boundary[12];
int n;

int start(int i) {
    if (i == 0)
        return 0;
    return boundary[i - 1] + 1;
}

void display() {
    int i;
    printf("\nTop: ");
    for (i = 0; i < n; i++)
        printf("%d ", top[i]);

    printf("\nBoundary: ");
    for (i = 0; i < n; i++)
        printf("%d ", boundary[i]);

    printf("\nMemory: ");
    for (i = 0; i < MEMORY_SIZE; i++)
        printf("%d ", memory[i]);

    printf("\n");
}

int stack_full(int s) {
    int i, j, k, p;

    if (top[s] < boundary[s])
        return 0;

    for (j = s + 1; j < n; j++) {
        if (top[j] < boundary[j]) {
            for (i = j; i > s; i--) {
                p = top[i];
                while (p >= start(i)) {
                    memory[p + 1] = memory[p];
                    p--;
                }
                top[i]++;
                boundary[i - 1]++;
            }
            boundary[s]++;
            return 0;
        }
    }

    for (j = s - 1; j >= 0; j--) {
        if (start(j) > 0) {
            for (i = j; i < s; i++) {
                for (k = start(i); k <= top[i]; k++)
                    memory[k - 1] = memory[k];

                top[i]--;
                boundary[i]--;
            }
            return 0;
        }
    }

    return 1;
}

void add(int s, int item) {
    if (s < 0 || s >= n) {
        printf("Invalid stack number\n");
        return;
    }

    if (stack_full(s)) {
        printf("Memory full\n");
        return;
    }

    top[s]++;
    memory[top[s]] = item;
    printf("Inserted %d into stack %d\n", item, s);
    display();
}

void delete(int s) {
    int item;

    if (s < 0 || s >= n) {
        printf("Invalid stack number\n");
        return;
    }

    if (top[s] < start(s)) {
        printf("Stack is empty\n");
        return;
    }

    item = memory[top[s]];
    top[s]--;
    printf("Deleted item: %d\n", item);
    display();
}

int main() {
    int i, choice, s, item;

    printf("Enter number of stacks: ");
    scanf("%d", &n);

    if (n < 1 || n > MEMORY_SIZE) {
        printf("Invalid number of stacks\n");
        return 0;
    }

    for (i = 0; i < n; i++) {
        boundary[i] = ((i + 1) * MEMORY_SIZE / n) - 1;
        top[i] = (i == 0) ? -1 : boundary[i - 1];
    }

    for (i = 0; i < MEMORY_SIZE; i++)
        memory[i] = -1;

    do {
        printf("\n1. Add\n");
        printf("2. Delete\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter stack number (0 to %d): ", n - 1);
                scanf("%d", &s);
                printf("Enter item: ");
                scanf("%d", &item);
                add(s, item);
                break;

            case 2:
                printf("Enter stack number (0 to %d): ", n - 1);
                scanf("%d", &s);
                delete(s);
                break;

            case 3:
                display();
                break;

            case 4:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }
    } while (choice != 4);

    return 0;
}

