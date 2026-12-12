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

void insert_at_first(struct Node **head, int value) {
    struct Node *new_node = create_node(value);
    new_node->next = *head;
    *head = new_node;
    printf("%d inserted at the beginning.\n", value);
}

void insert_at_end(struct Node **head, int value) {
    struct Node *new_node = create_node(value);
    if (*head == NULL) {
        *head = new_node;
    } else {
        struct Node *temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
    printf("%d inserted at the end.\n", value);
}

void insert_at_position(struct Node **head, int value, int pos) {
    if (pos < 1) {
        printf("Invalid position! Position must be >= 1.\n");
        return;
    }
    if (pos == 1) {
        insert_at_first(head, value);
        return;
    }

    struct Node *temp = *head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Position %d is out of range.\n", pos);
        return;
    }

    struct Node *new_node = create_node(value);
    new_node->next = temp->next;
    temp->next = new_node;
    printf("%d inserted at position %d.\n", value, pos);
}

void create_list(struct Node **head) {
    int n, value;
    free_list(head);

    printf("Enter the number of nodes: ");
    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Invalid count.\n");
        return;
    }

    struct Node *tail = NULL;
    for (int i = 0; i < n; i++) {
        printf("Enter value for node %d: ", i + 1);
        if (scanf("%d", &value) != 1) {
            printf("Invalid value.\n");
            return;
        }
        struct Node *new_node = create_node(value);
        if (*head == NULL) {
            *head = new_node;
        } else {
            tail->next = new_node;
        }
        tail = new_node;
    }
    printf("Linked list created with %d node(s).\n", n);
}

void display(const struct Node *head) {
    if (head == NULL) {
        printf("Linked list is empty.\n");
        return;
    }
    printf("Linked list: ");
    const struct Node *temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main(void) {
    struct Node *head = NULL;
    int choice, value, pos;

    while (1) {
        printf("\n--- Singly Linked List Operations ---\n");
        printf("1. Create Linked List\n");
        printf("2. Insert at First Position\n");
        printf("3. Insert at Any Position\n");
        printf("4. Insert at End\n");
        printf("5. Display List\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                create_list(&head);
                break;
            case 2:
                printf("Enter value to insert at first: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid value.\n");
                    free_list(&head);
                    return 1;
                }
                insert_at_first(&head, value);
                break;
            case 3:
                printf("Enter value and position (1-based): ");
                if (scanf("%d %d", &value, &pos) != 2) {
                    printf("Invalid input.\n");
                    free_list(&head);
                    return 1;
                }
                insert_at_position(&head, value, pos);
                break;
            case 4:
                printf("Enter value to insert at end: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid value.\n");
                    free_list(&head);
                    return 1;
                }
                insert_at_end(&head, value);
                break;
            case 5:
                display(head);
                break;
            case 6:
                free_list(&head);
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice! Please select 1-6.\n");
        }
    }

    free_list(&head);
    return 0;
}
