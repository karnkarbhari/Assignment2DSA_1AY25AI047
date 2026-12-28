
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    int data;
    struct Node *next;
};

struct CharNode {
    char data;
    struct CharNode *next;
};

struct Node* insertFront(struct Node *head, int x) {
    struct Node *newNode;
    newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = x;
    newNode->next = head;
    return newNode;
}

struct Node* insertEnd(struct Node *head, int x) {
    struct Node *newNode, *temp;
    newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = x;
    newNode->next = NULL;
    if (head == NULL) return newNode;
    temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
    return head;
}

struct Node* insertAfter(struct Node *head, int key, int x) {
    struct Node *temp, *newNode;
    temp = head;
    while (temp != NULL && temp->data != key)
        temp = temp->next;
    if (temp == NULL) {
        printf("Key not found\n");
        return head;
    }
    newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = x;
    newNode->next = temp->next;
    temp->next = newNode;
    return head;
}

struct Node* deleteKey(struct Node *head, int key) {
    struct Node *temp, *prev;
    temp = head;
    prev = NULL;
    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Key not found\n");
        return head;
    }
    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;
    free(temp);
    printf("Node deleted\n");
    return head;
}

void search(struct Node *head, int key) {
    int pos;
    pos = 1;
    while (head != NULL) {
        if (head->data == key) {
            printf("Found at position %d\n", pos);
            return;
        }
        head = head->next;
        pos++;
    }
    printf("Key not found\n");
}

void display(struct Node *head) {
    if (head == NULL) {
        printf("Chain is empty\n");
        return;
    }
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int length(struct Node *head) {
    int count;
    count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

struct Node* invert(struct Node *head) {
    struct Node *lead, *middle, *trail;
    lead = NULL;
    middle = head;
    trail = NULL;
    while (middle != NULL) {
        trail = middle->next;
        middle->next = lead;
        lead = middle;
        middle = trail;
    }
    return lead;
}

struct Node* concatenate(struct Node *head1, struct Node *head2) {
    struct Node *temp;
    if (head1 == NULL) return head2;
    temp = head1;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = head2;
    return head1;
}

void freeChain(struct Node *head) {
    struct Node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void push(struct CharNode **top, char x) {
    struct CharNode *newNode;
    newNode = (struct CharNode*)malloc(sizeof(struct CharNode));
    newNode->data = x;
    newNode->next = *top;
    *top = newNode;
}

char pop(struct CharNode **top) {
    struct CharNode *temp;
    char x;
    temp = *top;
    x = temp->data;
    *top = temp->next;
    free(temp);
    return x;
}

void enqueue(struct CharNode **front, struct CharNode **rear, char x) {
    struct CharNode *newNode;
    newNode = (struct CharNode*)malloc(sizeof(struct CharNode));
    newNode->data = x;
    newNode->next = NULL;
    if (*rear == NULL)
        *front = newNode;
    else
        (*rear)->next = newNode;
    *rear = newNode;
}

char dequeue(struct CharNode **front, struct CharNode **rear) {
    struct CharNode *temp;
    char x;
    temp = *front;
    x = temp->data;
    *front = temp->next;
    if (*front == NULL)
        *rear = NULL;
    free(temp);
    return x;
}

void palindromeCheck() {
    struct CharNode *top, *front, *rear;
    char word[100], a, b;
    int i, flag;
    top = NULL;
    front = NULL;
    rear = NULL;
    flag = 1;
    printf("Enter a word: ");
    scanf("%99s", word);
    for (i = 0; word[i] != '\0'; i++) {
        push(&top, word[i]);
        enqueue(&front, &rear, word[i]);
    }
    while (top != NULL && front != NULL) {
        a = pop(&top);
        b = dequeue(&front, &rear);
        if (a != b)
            flag = 0;
    }
    if (flag)
        printf("%s is a palindrome\n", word);
    else
        printf("%s is not a palindrome\n", word);
}

int main() {
    struct Node *head, *head2;
    int choice, x, key, n, i;
    head = NULL;
    head2 = NULL;
    do {
        printf("\n1. Insert at front");
        printf("\n2. Insert at end");
        printf("\n3. Insert after a key");
        printf("\n4. Delete by key");
        printf("\n5. Search");
        printf("\n6. Display");
        printf("\n7. Length");
        printf("\n8. Invert");
        printf("\n9. Concatenate two chains");
        printf("\n10. Palindrome check");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &x);
                head = insertFront(head, x);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &x);
                head = insertEnd(head, x);
                break;

            case 3:
                printf("Enter key and value: ");
                scanf("%d%d", &key, &x);
                head = insertAfter(head, key, x);
                break;

            case 4:
                printf("Enter key to delete: ");
                scanf("%d", &key);
                head = deleteKey(head, key);
                break;

            case 5:
                printf("Enter key to search: ");
                scanf("%d", &key);
                search(head, key);
                break;

            case 6:
                display(head);
                break;

            case 7:
                printf("Length = %d\n", length(head));
                break;

            case 8:
                head = invert(head);
                printf("Chain inverted\n");
                break;

            case 9:
                head2 = NULL;
                printf("Enter number of nodes in second chain: ");
                scanf("%d", &n);
                for (i = 0; i < n; i++) {
                    printf("Enter value: ");
                    scanf("%d", &x);
                    head2 = insertEnd(head2, x);
                }
                head = concatenate(head, head2);
                head2 = NULL;
                printf("Chains concatenated\n");
                break;

            case 10:
                palindromeCheck();
                break;

            case 0:
                freeChain(head);
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }
    } while (choice != 0);

    return 0;
}

