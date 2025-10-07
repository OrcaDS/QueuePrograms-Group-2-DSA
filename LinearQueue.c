#include <stdio.h>
#include <stdlib.h>

#define SIZE 5  // Queue maximum size

typedef struct {
    int items[SIZE];
    int front;
    int rear;
} Queue;

// Queue front and rear initialization
void initializeQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

// Isfull + Current queue display
void isFull(Queue *q) {
    printf("\nIs full? %s\n", (q->rear == SIZE - 1) ? "Yes" : "No");
    display(q);
}

// IsEmpty + queue display
void isEmpty(Queue *q) {
    printf("\nIs empty? %s\n", (q->front == -1 || q->front > q->rear) ? "Yes" : "No");
    display(q);
}

// Enqueue function 
void enqueue(Queue *q, int value) {
    if (q->rear == SIZE - 1) {
        printf("Queue is full! Cannot enqueue %d\n", value);
        return;
    }
    if (q->front == -1) {
        q->front = 0; // First element
    }
    q->rear++;
    q->items[q->rear] = value;
    printf("%d enqueued to the queue.\n", value);
}

// Dequeue function
int dequeue(Queue *q) {
    if (q->front == -1 || q->front > q->rear) {
        printf("Queue is empty! Cannot dequeue.\n");
        return -1;
    }
    int value = q->items[q->front];
    q->front++;
    if (q->front > q->rear) {  // reset if queue becomes empty
        q->front = q->rear = -1;
    }
    return value;
}

// Peek operation function
int peek(Queue *q) {
    if (q->front == -1 || q->front > q->rear) {
        printf("Queue is empty! Nothing to peek.\n");
        return -1;
    }
    return q->items[q->front];
}

// Display Queue with empty slots as X
void display(Queue *q) {
    printf("Current Queue: ");
    for (int i = 0; i < SIZE; i++) {
        if (q->front == -1 || i < q->front || i > q->rear) {
            printf("X");
        } else {
            printf("%d", q->items[i]);
        }
        if (i < SIZE - 1) printf(", ");
    }
    printf("\n");
}

int main() {
    Queue q;
    initializeQueue(&q);

    int choice, value;

    while (1) {
        printf("\n--- Linear Queue Operations ---\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Is Full\n");
        printf("6. Is Empty\n");
        printf("7. Exit\n");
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
                isFull(&q);  
                break;
            case 6:
                isEmpty(&q); 
                break;
            case 7:
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
