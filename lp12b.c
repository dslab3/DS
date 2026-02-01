#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *arr;
    int capacity;
    int front, rear;
} Deque;

/* Function prototypes */
void initDeque(Deque *dq);
int isEmpty(Deque *dq);
int isFull(Deque *dq);
void resize(Deque *dq);
void insertFront(Deque *dq, int item);
void insertRear(Deque *dq, int item);
void deleteFront(Deque *dq);
void deleteRear(Deque *dq);
void display(Deque *dq);

/* MAIN */
int main()
{
    Deque dq;
    int choice, val;

    initDeque(&dq);

    do {
        printf("\n--- DEQUE MENU ---");
        printf("\n1. Insert Front");
        printf("\n2. Insert Rear");
        printf("\n3. Delete Front");
        printf("\n4. Delete Rear");
        printf("\n5. Display");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &val);
                insertFront(&dq, val);
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &val);
                insertRear(&dq, val);
                break;
            case 3:
                deleteFront(&dq);
                break;
            case 4:
                deleteRear(&dq);
                break;
            case 5:
                display(&dq);
                break;
        }
    } while(choice != 0);

    free(dq.arr);
    return 0;
}

/* INITIALIZE */
void initDeque(Deque *dq)
{
    dq->capacity = 4;
    dq->front = -1;
    dq->rear = 0;
    dq->arr = (int*)malloc(dq->capacity * sizeof(int));
}

int isEmpty(Deque *dq)
{
    return dq->front == -1;
}

int isFull(Deque *dq)
{
    return (dq->front == 0 && dq->rear == dq->capacity - 1);
}

/* RESIZE */
void resize(Deque *dq)
{
    dq->capacity *= 2;
    dq->arr = (int*)realloc(dq->arr, dq->capacity * sizeof(int));
    printf("Allocating more memory...\n");
}

/* INSERT FRONT */
void insertFront(Deque *dq, int item)
{
    if(isFull(dq))
        resize(dq);

    if(isEmpty(dq)) {
        dq->front = dq->rear = 0;
    } else {
        for(int i = dq->rear; i >= dq->front; i--)
            dq->arr[i + 1] = dq->arr[i];
        dq->rear++;
    }
    dq->arr[dq->front] = item;
}

/* INSERT REAR */
void insertRear(Deque *dq, int item)
{
    if(isFull(dq))
        resize(dq);

    if(isEmpty(dq))
        dq->front = dq->rear = 0;
    else
        dq->rear++;

    dq->arr[dq->rear] = item;
}

/* DELETE FRONT */
void deleteFront(Deque *dq)
{
    if(isEmpty(dq)) {
        printf("Deque Empty\n");
        return;
    }

    printf("Deleted %d\n", dq->arr[dq->front]);

    if(dq->front == dq->rear)
        dq->front = -1;
    else
        dq->front++;
}

/* DELETE REAR */
void deleteRear(Deque *dq)
{
    if(isEmpty(dq)) {
        printf("Deque Empty\n");
        return;
    }

    printf("Deleted %d\n", dq->arr[dq->rear]);

    if(dq->front == dq->rear)
        dq->front = -1;
    else
        dq->rear--;
}

/* DISPLAY */
void display(Deque *dq)
{
    if(isEmpty(dq)) {
        printf("Deque Empty\n");
        return;
    }

    printf("Deque: ");
    for(int i = dq->front; i <= dq->rear; i++)
        printf("%d ", dq->arr[i]);
    printf("\n");
}
