#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

struct Node *create_node(int value) {
    struct Node *new_node = (struct Node *)malloc(sizeof(struct Node));
    if (new_node == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    new_node->data = value;
    new_node->prev = NULL;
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
            new_node->prev = tail;
        }
        tail = new_node;
    }
    printf("Doubly linked list created with %d node(s).\n", n);
}

void insert_left(struct Node **head, int target, int new_val) {
    if (*head == NULL) {
        printf("Doubly linked list is empty.\n");
        return;
    }

    struct Node *curr = *head;
    while (curr != NULL && curr->data != target) {
        curr = curr->next;
    }

    if (curr == NULL) {
        printf("Target node %d not found in the list.\n", target);
        return;
    }

    struct Node *new_node = create_node(new_val);
    new_node->next = curr;
    new_node->prev = curr->prev;

    if (curr->prev != NULL) {
        curr->prev->next = new_node;
    } else {
        *head = new_node;
    }
    curr->prev = new_node;

    printf("%d inserted to the left of %d.\n", new_val, target);
}

void delete_by_value(struct Node **head, int value) {
    if (*head == NULL) {
        printf("Doubly linked list is empty. Cannot delete.\n");
        return;
    }

    struct Node *curr = *head;
    while (curr != NULL && curr->data != value) {
        curr = curr->next;
    }

    if (curr == NULL) {
        printf("Value %d not found in the list.\n", value);
        return;
    }

    if (curr->prev != NULL) {
        curr->prev->next = curr->next;
    } else {
        *head = curr->next;
    }

    if (curr->next != NULL) {
        curr->next->prev = curr->prev;
    }

    printf("%d deleted from the list.\n", curr->data);
    free(curr);
}

void display(const struct Node *head) {
    if (head == NULL) {
        printf("Doubly linked list is empty.\n");
        return;
    }
    printf("Doubly linked list: NULL <-> ");
    const struct Node *temp = head;
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main(void) {
    struct Node *head = NULL;
    int choice, target, value;

    while (1) {
        printf("\n--- Doubly Linked List Operations ---\n");
        printf("1. Create Doubly Linked List\n");
        printf("2. Insert New Node to the Left of a Node\n");
        printf("3. Delete Node by Value\n");
        printf("4. Display List\n");
        printf("5. Exit\n");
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
                printf("Enter target node value and new value to insert left: ");
                if (scanf("%d %d", &target, &value) != 2) {
                    printf("Invalid input.\n");
                    free_list(&head);
                    return 1;
                }
                insert_left(&head, target, value);
                break;
            case 3:
                printf("Enter value to delete: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid value.\n");
                    free_list(&head);
                    return 1;
                }
                delete_by_value(&head, value);
                break;
            case 4:
                display(head);
                break;
            case 5:
                free_list(&head);
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice! Please select 1-5.\n");
        }
    }

    free_list(&head);
    return 0;
}
