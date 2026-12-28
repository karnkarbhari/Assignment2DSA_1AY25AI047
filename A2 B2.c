
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE 4
typedef struct {
    int id;
    char name[30];
} Job;
typedef struct {
    Job *a;
    int front, rear, count, capacity;
} Queue;
void init(Queue *q) {
    q->a = (Job*)malloc(SIZE * sizeof(Job));
    q->front = -1;
    q->rear = -1;
    q->count = 0;
    q->capacity = SIZE;
}
void resize(Queue *q) {
    int i, old;
    Job *temp;
    old = q->capacity;
    temp = (Job*)malloc(old * 2 * sizeof(Job));
    for (i = 0; i < q->count; i++)
        temp[i] = q->a[(q->front + i) % q->capacity];
    free(q->a);
    q->a = temp;
    q->capacity = old * 2;
    q->front = 0;
    q->rear = q->count - 1;
    printf("Queue grew from %d to %d\n", old, q->capacity);
}
void addJob(Queue *q) {
    Job j;
    printf("Enter job ID: ");
    scanf("%d", &j.id);
    printf("Enter job name: ");
    scanf("%29s", j.name);
    if (q->count == q->capacity)
        resize(q);
    if (q->count == 0)
        q->front = 0;
    q->rear = (q->rear + 1) % q->capacity;
    q->a[q->rear] = j;
    q->count++;
    printf("Job added successfully\n");
}
void processJob(Queue *q) {
    if (q->count == 0) {
        printf("Queue is empty\n");
        return;
    }
    printf("Processing Job: %d %s\n",
           q->a[q->front].id, q->a[q->front].name);
    q->front = (q->front + 1) % q->capacity;
    q->count--;
    if (q->count == 0) {
        q->front = -1;
        q->rear = -1;
    }
}
void display(Queue *q) {
    int i, pos;
    if (q->count == 0) {
        printf("Queue is empty\n");
        return;
    }
    printf("Jobs in queue:\n");
    for (i = 0; i < q->count; i++) {
        pos = (q->front + i) % q->capacity;
        printf("%d %s\n", q->a[pos].id, q->a[pos].name);
    }
}
void showDetails(Queue *q) {
    int i;
    printf("Front = %d\n", q->front);
    printf("Rear = %d\n", q->rear);
    printf("Capacity = %d\n", q->capacity);
    printf("Array contents:\n");
    for (i = 0; i < q->capacity; i++) {
        if (q->count > 0 &&
            ((q->front <= q->rear && i >= q->front && i <= q->rear) ||
             (q->front > q->rear && (i >= q->front || i <= q->rear))))
            printf("[%d:%s] ", q->a[i].id, q->a[i].name);
        else
            printf("[EMPTY] ");
    }
    printf("\n");
}
int main() {
    Queue q;
    int choice;
    init(&q);
    do {
        printf("\n1. Add Job\n");
        printf("2. Process Job\n");
        printf("3. Display Queue\n");
        printf("4. Show Front, Rear and Capacity\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                addJob(&q);
                break;
            case 2:
                processJob(&q);
                break;
            case 3:
                display(&q);
                break;
            case 4:
                showDetails(&q);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 5);
    free(q.a);
    return 0;
}

