#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

/* Function prototypes */
struct Node* insertFront(struct Node*, int);
struct Node* insertAtPosition(struct Node*, int, int);
struct Node* deleteByKey(struct Node*, int);
void searchByPosition(struct Node*, int);
void display(struct Node*);

/* MAIN */
int main()
{
    struct Node *head = NULL;
    int ch, key, pos;

    do {
        printf("\n--- SINGLY LINKED LIST MENU ---");
        printf("\n1. Insert at Front");
        printf("\n2. Insert at Position");
        printf("\n3. Delete by Key");
        printf("\n4. Search by Position");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch(ch) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &key);
                head = insertFront(head, key);
                display(head);
                break;

            case 2:
                printf("Enter value and position: ");
                scanf("%d %d", &key, &pos);
                head = insertAtPosition(head, key, pos);
                display(head);
                break;

            case 3:
                printf("Enter key to delete: ");
                scanf("%d", &key);
                head = deleteByKey(head, key);
                display(head);
                break;

            case 4:
                printf("Enter position to search: ");
                scanf("%d", &pos);
                searchByPosition(head, pos);
                display(head);
                break;
        }

    } while(ch != 0);

    return 0;
}

/* INSERT AT FRONT */
struct Node* insertFront(struct Node *head, int key)
{
    struct Node *newNode = malloc(sizeof(struct Node));
    newNode->data = key;
    newNode->next = head;
    return newNode;
}

/* INSERT AT GIVEN POSITION (0-based) */
struct Node* insertAtPosition(struct Node *head, int key, int pos)
{
    int i;
    struct Node *newNode = malloc(sizeof(struct Node));
    newNode->data = key;
    newNode->next = NULL;

    if(pos == 0) {
        newNode->next = head;
        return newNode;
    }

    struct Node *temp = head;
    for(i = 0; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;

    if(temp == NULL) {
        printf("Invalid position\n");
        free(newNode);
        return head;
    }

    newNode->next = temp->next;
    temp->next = newNode;

    return head;
}

/* DELETE BY KEY */
struct Node* deleteByKey(struct Node *head, int key)
{
    if(head == NULL) {
        printf("List empty\n");
        return head;
    }

    if(head->data == key) {
        struct Node *temp = head;
        head = head->next;
        free(temp);
        printf("Key deleted\n");
        return head;
    }

    struct Node *curr = head;
    while(curr->next != NULL && curr->next->data != key)
        curr = curr->next;

    if(curr->next == NULL) {
        printf("Key not found\n");
        return head;
    }

    struct Node *temp = curr->next;
    curr->next = temp->next;
    free(temp);

    printf("Key deleted\n");
    return head;
}

/* SEARCH BY POSITION (0-based) */
void searchByPosition(struct Node *head, int pos)
{
    int i = 0;
    while(head != NULL) {
        if(i == pos) {
            printf("Element at position %d is %d\n", pos, head->data);
            return;
        }
        head = head->next;
        i++;
    }
    printf("Invalid position\n");
}

/* DISPLAY */
void display(struct Node *head)
{
    if(head == NULL) {
        printf("List is empty\n");
        return;
    }

    printf("List: ");
    while(head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}
