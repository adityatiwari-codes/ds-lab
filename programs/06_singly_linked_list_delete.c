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

void delete_first(struct Node **head) {
    if (*head == NULL) {
        printf("Linked list is empty. Cannot delete.\n");
        return;
    }
    struct Node *temp = *head;
    *head = (*head)->next;
    printf("%d deleted from the beginning.\n", temp->data);
    free(temp);
}

void delete_specified(struct Node **head, int value) {
    if (*head == NULL) {
        printf("Linked list is empty. Cannot delete.\n");
        return;
    }

    struct Node *curr = *head;
    struct Node *prev = NULL;

    while (curr != NULL && curr->data != value) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) {
        printf("Element %d not found in the list.\n", value);
        return;
    }

    if (prev == NULL) {
        *head = curr->next;
    } else {
        prev->next = curr->next;
    }
    printf("%d deleted from the list.\n", curr->data);
    free(curr);
}

void delete_last(struct Node **head) {
    if (*head == NULL) {
        printf("Linked list is empty. Cannot delete.\n");
        return;
    }

    if ((*head)->next == NULL) {
        printf("%d deleted from the end.\n", (*head)->data);
        free(*head);
        *head = NULL;
        return;
    }

    struct Node *curr = *head;
    struct Node *prev = NULL;
    while (curr->next != NULL) {
        prev = curr;
        curr = curr->next;
    }

    prev->next = NULL;
    printf("%d deleted from the end.\n", curr->data);
    free(curr);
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
    int choice, value;

    while (1) {
        printf("\n--- Singly Linked List Deletion Operations ---\n");
        printf("1. Create Linked List\n");
        printf("2. Delete First Element\n");
        printf("3. Delete Specified Element\n");
        printf("4. Delete Last Element\n");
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
                delete_first(&head);
                break;
            case 3:
                printf("Enter value to delete: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid value.\n");
                    free_list(&head);
                    return 1;
                }
                delete_specified(&head, value);
                break;
            case 4:
                delete_last(&head);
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
