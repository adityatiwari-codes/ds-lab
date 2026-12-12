#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *create_node(int value) {
    struct Node *new_node = (struct Node *)malloc(sizeof(struct Node));
    if (new_node == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    new_node->data = value;
    new_node->next = NULL;
    return new_node;
}

void free_list(struct Node **head) {
    struct Node *curr = *head;
    while (curr != NULL) {
        struct Node *next = curr->next;
        free(curr);
        curr = next;
    }
    *head = NULL;
}

/* Stack operations (LIFO) */
void push(struct Node **top, int value) {
    struct Node *new_node = create_node(value);
    new_node->next = *top;
    *top = new_node;
    printf("%d pushed onto the stack.\n", value);
}

void pop(struct Node **top) {
    if (*top == NULL) {
        printf("Stack Underflow! Stack is empty.\n");
        return;
    }
    struct Node *temp = *top;
    *top = (*top)->next;
    printf("%d popped from the stack.\n", temp->data);
    free(temp);
}

void display_stack(const struct Node *top) {
    if (top == NULL) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack (top to bottom): ");
    const struct Node *temp = top;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

/* Queue operations (FIFO) */
void enqueue(struct Node **front, struct Node **rear, int value) {
    struct Node *new_node = create_node(value);
    if (*rear == NULL) {
        *front = new_node;
        *rear = new_node;
    } else {
        (*rear)->next = new_node;
        *rear = new_node;
    }
    printf("%d inserted into the queue.\n", value);
}

void dequeue(struct Node **front, struct Node **rear) {
    if (*front == NULL) {
        printf("Queue Empty! Cannot delete.\n");
        return;
    }
    struct Node *temp = *front;
    *front = (*front)->next;
    if (*front == NULL) {
        *rear = NULL;
    }
    printf("%d deleted from the queue.\n", temp->data);
    free(temp);
}

void display_queue(const struct Node *front) {
    if (front == NULL) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue (front to rear): ");
    const struct Node *temp = front;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main(void) {
    struct Node *top = NULL;
    struct Node *front = NULL;
    struct Node *rear = NULL;
    int choice, value;

    while (1) {
        printf("\n--- Stack & Queue using Singly Linked List ---\n");
        printf("1. Stack: Push\n");
        printf("2. Stack: Pop\n");
        printf("3. Stack: Display\n");
        printf("4. Queue: Insert (Enqueue)\n");
        printf("5. Queue: Delete (Dequeue)\n");
        printf("6. Queue: Display\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter value to push: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid value.\n");
                    free_list(&top);
                    free_list(&front);
                    return 1;
                }
                push(&top, value);
                break;
            case 2:
                pop(&top);
                break;
            case 3:
                display_stack(top);
                break;
            case 4:
                printf("Enter value to insert: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid value.\n");
                    free_list(&top);
                    free_list(&front);
                    return 1;
                }
                enqueue(&front, &rear, value);
                break;
            case 5:
                dequeue(&front, &rear);
                break;
            case 6:
                display_queue(front);
                break;
            case 7:
                free_list(&top);
                free_list(&front);
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice! Please select 1-7.\n");
        }
    }

    free_list(&top);
    free_list(&front);
    return 0;
}
