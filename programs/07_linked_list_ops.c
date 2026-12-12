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

void create_list(struct Node **head, const char *label) {
    int n, value;
    free_list(head);

    printf("Enter number of nodes for %s: ", label);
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
    printf("%s created with %d node(s).\n", label, n);
}

void display(const struct Node *head, const char *label) {
    if (head == NULL) {
        printf("%s is empty.\n", label);
        return;
    }
    printf("%s: ", label);
    const struct Node *temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void sort_list(struct Node *head) {
    if (head == NULL || head->next == NULL) {
        printf("List sorted.\n");
        return;
    }

    int swapped;
    struct Node *ptr;
    struct Node *last = NULL;

    do {
        swapped = 0;
        ptr = head;
        while (ptr->next != last) {
            if (ptr->data > ptr->next->data) {
                int tmp = ptr->data;
                ptr->data = ptr->next->data;
                ptr->next->data = tmp;
                swapped = 1;
            }
            ptr = ptr->next;
        }
        last = ptr;
    } while (swapped);

    printf("List sorted in ascending order.\n");
}

void reverse_list(struct Node **head) {
    struct Node *prev = NULL;
    struct Node *curr = *head;
    struct Node *next = NULL;

    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    *head = prev;
    printf("List reversed.\n");
}

void concatenate_lists(struct Node **head1, struct Node **head2) {
    if (*head2 == NULL) {
        printf("Second list is empty; nothing to concatenate.\n");
        return;
    }
    if (*head1 == NULL) {
        *head1 = *head2;
    } else {
        struct Node *temp = *head1;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = *head2;
    }
    *head2 = NULL;
    printf("Second list concatenated to the end of first list.\n");
}

int main(void) {
    struct Node *list1 = NULL;
    struct Node *list2 = NULL;
    int choice;

    while (1) {
        printf("\n--- Singly Linked List Operations ---\n");
        printf("1. Create First List\n");
        printf("2. Create Second List\n");
        printf("3. Sort First List\n");
        printf("4. Reverse First List\n");
        printf("5. Concatenate Second List to First List\n");
        printf("6. Display First List\n");
        printf("7. Display Second List\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                create_list(&list1, "List 1");
                break;
            case 2:
                create_list(&list2, "List 2");
                break;
            case 3:
                sort_list(list1);
                break;
            case 4:
                reverse_list(&list1);
                break;
            case 5:
                concatenate_lists(&list1, &list2);
                break;
            case 6:
                display(list1, "List 1");
                break;
            case 7:
                display(list2, "List 2");
                break;
            case 8:
                free_list(&list1);
                free_list(&list2);
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice! Please select 1-8.\n");
        }
    }

    free_list(&list1);
    free_list(&list2);
    return 0;
}
