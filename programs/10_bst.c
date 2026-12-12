#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node *create_node(int value) {
    struct Node *new_node = (struct Node *)malloc(sizeof(struct Node));
    if (new_node == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    new_node->data = value;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

struct Node *insert(struct Node *root, int value) {
    if (root == NULL) {
        return create_node(value);
    }
    if (value < root->data) {
        root->left = insert(root->left, value);
    } else if (value > root->data) {
        root->right = insert(root->right, value);
    } else {
        printf("Duplicate value %d ignored.\n", value);
    }
    return root;
}

void inorder(const struct Node *root) {
    if (root == NULL) {
        return;
    }
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(const struct Node *root) {
    if (root == NULL) {
        return;
    }
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(const struct Node *root) {
    if (root == NULL) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

void display_tree(const struct Node *root, int indent) {
    if (root == NULL) {
        return;
    }
    display_tree(root->right, indent + 5);
    for (int i = 0; i < indent; i++) {
        printf(" ");
    }
    printf("%d\n", root->data);
    display_tree(root->left, indent + 5);
}

void free_tree(struct Node *root) {
    if (root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main(void) {
    struct Node *root = NULL;
    int choice, n, value;

    while (1) {
        printf("\n--- Binary Search Tree Operations ---\n");
        printf("1. Construct / Insert into BST\n");
        printf("2. In-order Traversal\n");
        printf("3. Pre-order Traversal\n");
        printf("4. Post-order Traversal\n");
        printf("5. Display Tree Elements\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter number of elements to insert: ");
                if (scanf("%d", &n) != 1 || n < 0) {
                    printf("Invalid count.\n");
                    break;
                }
                for (int i = 0; i < n; i++) {
                    printf("Enter value %d: ", i + 1);
                    if (scanf("%d", &value) != 1) {
                        printf("Invalid value.\n");
                        free_tree(root);
                        return 1;
                    }
                    root = insert(root, value);
                }
                printf("Inserted %d element(s) into the BST.\n", n);
                break;
            case 2:
                if (root == NULL) {
                    printf("BST is empty.\n");
                } else {
                    printf("In-order traversal: ");
                    inorder(root);
                    printf("\n");
                }
                break;
            case 3:
                if (root == NULL) {
                    printf("BST is empty.\n");
                } else {
                    printf("Pre-order traversal: ");
                    preorder(root);
                    printf("\n");
                }
                break;
            case 4:
                if (root == NULL) {
                    printf("BST is empty.\n");
                } else {
                    printf("Post-order traversal: ");
                    postorder(root);
                    printf("\n");
                }
                break;
            case 5:
                if (root == NULL) {
                    printf("BST is empty.\n");
                } else {
                    printf("Elements in the BST (sorted): ");
                    inorder(root);
                    printf("\nTree structure (right at top, left at bottom):\n");
                    display_tree(root, 0);
                }
                break;
            case 6:
                free_tree(root);
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice! Please select 1-6.\n");
        }
    }

    free_tree(root);
    return 0;
}
