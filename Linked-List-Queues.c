#include <stdio.h>
#include <stdlib.h>

// Each node of the queue
typedef struct Node {
    int data;
    struct Node *next;
} Node;

// Queue structure with pointers to front and rear
typedef struct {
    Node *front;
    Node *rear;
} Queue;

// Function to initialize an empty queue
void initializeQueue(Queue *q) {
    q->front = q->rear = NULL;
}

// Check if queue is empty
int isEmpty(Queue *q) {
    return (q->front == NULL);
}

// Enqueue operation
void enqueue(Queue *q, int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed! Cannot enqueue.\n");
        return;
    }
    newNode->data = value;
    newNode->next = NULL;

    if (q->rear == NULL) {
        // Queue is empty — first element
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }

    printf("%d enqueued to the queue.\n", value);
}

// Dequeue operation
int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty! Cannot dequeue.\n");
        return -1;
    }

    Node *temp = q->front;
    int value = temp->data;
    q->front = q->front->next;

    // If queue becomes empty after dequeue
    if (q->front == NULL)
        q->rear = NULL;

    free(temp);
    return value;
}

// Peek operation
int peek(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty! Nothing to peek.\n");
        return -1;
    }
    return q->front->data;
}

// Display queue contents
void display(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty!\n");
        return;
    }

    Node *current = q->front;
    printf("Current Queue: ");
    while (current != NULL) {
        printf("%d", current->data);
        if (current->next != NULL) printf(" -> ");
        current = current->next;
    }
    printf("\n");
}

int main() {
    Queue q;
    initializeQueue(&q);

    int choice, value;

    while (1) {
        printf("\n--- Linked List Queue Operations ---\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Is Empty\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to enqueue: ");
                scanf("%d", &value);
                enqueue(&q, value);
                break;
            case 2:
                value = dequeue(&q);
                if (value != -1)
                    printf("Dequeued: %d\n", value);
                break;
            case 3:
                value = peek(&q);
                if (value != -1)
                    printf("Front element: %d\n", value);
                break;
            case 4:
                display(&q);
                break;
            case 5:
                printf("Queue is %sempty.\n", isEmpty(&q) ? "" : "not ");
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
