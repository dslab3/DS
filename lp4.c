#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

/* Function prototypes */
struct Node* insertByOrder(struct Node*, int);
struct Node* deleteAtBeginning(struct Node*);
struct Node* deleteByKey(struct Node*, int);
void searchByKey(struct Node*, int);
void display(struct Node*);

/* MAIN */
int main()
{
    struct Node *head = NULL;
    int ch, key;

    do {
        printf("\n--- SINGLY LINKED LIST MENU ---");
        printf("\n1. Insert by Order");
        printf("\n2. Delete at Beginning");
        printf("\n3. Search by Key");
        printf("\n4. Delete by Key");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch(ch) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &key);
                head = insertByOrder(head, key);
                display(head);
                break;

            case 2:
                head = deleteAtBeginning(head);
                display(head);
                break;

            case 3:
                printf("Enter key to search: ");
                scanf("%d", &key);
                searchByKey(head, key);
                display(head);
                break;

            case 4:
                printf("Enter key to delete: ");
                scanf("%d", &key);
                head = deleteByKey(head, key);
                display(head);
                break;
        }

    } while(ch != 0);

    return 0;
}

/* INSERT BY ORDER */
struct Node* insertByOrder(struct Node *head, int key)
{
    struct Node *newNode = malloc(sizeof(struct Node));
    newNode->data = key;
    newNode->next = NULL;

    if(head == NULL || key < head->data) {
        newNode->next = head;
        return newNode;
    }

    struct Node *temp = head;
    while(temp->next != NULL && temp->next->data < key)
        temp = temp->next;

    newNode->next = temp->next;
    temp->next = newNode;

    return head;
}

/* DELETE AT BEGINNING */
struct Node* deleteAtBeginning(struct Node *head)
{
    if(head == NULL) {
        printf("List empty\n");
        return head;
    }

    struct Node *temp = head;
    head = head->next;
    free(temp);

    printf("Deleted from beginning\n");
    return head;
}

/* SEARCH BY KEY */
void searchByKey(struct Node *head, int key)
{
    int pos = 0;
    while(head != NULL) {
        if(head->data == key) {
            printf("Key found at position %d\n", pos);
            return;
        }
        head = head->next;
        pos++;
    }
    printf("Key not found\n");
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
