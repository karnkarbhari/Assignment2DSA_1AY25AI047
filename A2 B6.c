
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *llink, *rlink;
};

struct Node* createNode(int x) {
    struct Node *newnode;
    newnode = (struct Node*)malloc(sizeof(struct Node));
    newnode->data = x;
    newnode->llink = NULL;
    newnode->rlink = NULL;
    return newnode;
}

void dinsert(struct Node *node, struct Node *newnode) {
    newnode->rlink = node->rlink;
    newnode->llink = node;
    node->rlink->llink = newnode;
    node->rlink = newnode;
}

void ddelete(struct Node *node, struct Node *deleted) {
    if (deleted == NULL || deleted == node->rlink->rlink) {
        printf("Invalid deletion\n");
        return;
    }

    if (deleted->data == -999) {
        printf("Cannot delete head node\n");
        return;
    }

    if (deleted->llink != node) {
        printf("Node is not adjacent\n");
        return;
    }

    node->rlink = deleted->rlink;
    deleted->rlink->llink = node;
    free(deleted);
    printf("Node deleted\n");
}

struct Node* search(struct Node *head, int x) {
    struct Node *temp;
    temp = head->rlink;

    while (temp != head) {
        if (temp->data == x)
            return temp;
        temp = temp->rlink;
    }
    return NULL;
}

void displayForward(struct Node *head) {
    struct Node *temp;
    temp = head->rlink;

    printf("Forward: HEAD");
    while (temp != head) {
        printf(" <-> %d", temp->data);
        temp = temp->rlink;
    }
    printf(" <-> HEAD\n");
}

void displayBackward(struct Node *head) {
    struct Node *temp;
    temp = head->llink;

    printf("Backward: HEAD");
    while (temp != head) {
        printf(" <-> %d", temp->data);
        temp = temp->llink;
    }
    printf(" <-> HEAD\n");
}

int verify(struct Node *head) {
    struct Node *ptr;
    ptr = head;

    do {
        if (ptr != ptr->llink->rlink ||
            ptr != ptr->rlink->llink)
            return 0;

        ptr = ptr->rlink;
    } while (ptr != head);

    return 1;
}

void deleteAll(struct Node *head) {
    struct Node *temp, *next;
    temp = head->rlink;

    while (temp != head) {
        next = temp->rlink;
        free(temp);
        temp = next;
    }

    head->rlink = head;
    head->llink = head;
}

int main() {
    struct Node *head, *newnode, *temp, *deleted;
    int choice, x, key;

    head = createNode(-999);
    head->rlink = head;
    head->llink = head;

    do {
        printf("\n1. Insert at end");
        printf("\n2. Insert after a value");
        printf("\n3. Delete a value");
        printf("\n4. Try deleting head");
        printf("\n5. Display forward and backward");
        printf("\n6. Verify list");
        printf("\n7. Delete all nodes");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &x);
                newnode = createNode(x);
                dinsert(head->llink, newnode);
                printf("Node inserted\n");
                break;

            case 2:
                printf("Enter key and new value: ");
                scanf("%d%d", &key, &x);
                temp = search(head, key);

                if (temp == NULL) {
                    printf("Key not found\n");
                } else {
                    newnode = createNode(x);
                    dinsert(temp, newnode);
                    printf("Node inserted\n");
                }
                break;
            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &x);
                deleted = search(head, x);

                if (deleted == NULL) {
                    printf("Value not found\n");
                } else {
                    ddelete(deleted->llink, deleted);
                }
                break;
            case 4:
                ddelete(head->llink, head);
                break;
            case 5:
                displayForward(head);
                displayBackward(head);
                break;
            case 6:
                if (verify(head))
                    printf("List verified successfully\n");
                else
                    printf("List verification failed\n");
                break;
            case 7:
                deleteAll(head);
                printf("All nodes deleted\n");
                break;
            case 0:
                deleteAll(head);
                free(head);
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }

    } while (choice != 0);

    return 0;
}

