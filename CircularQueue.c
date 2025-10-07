#include <stdio.h>
#include <stdlib.h>

#define SIZE 5  // Queue maximum size


//Functions that needs presentors: Enqueue, Dequeue, Peek, Isfull, IsEmpty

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
    printf("\nIs full? %s\n", ((q->rear + 1) % SIZE == q->front) ? "Yes" : "No");
    display(q);
}

// ChIsfull + queue display
void isEmpty(Queue *q) {
    printf("\nIs empty? %s\n", (q->front == -1) ? "Yes" : "No");
    display(q);
}

// Enqueue function 
void enqueue(Queue *q, int value) {
    if ((q->rear + 1) % SIZE == q->front) {  // circular full check
        printf("Queue is full! Cannot enqueue %d\n", value);
        return;
    }
    if (q->front == -1) { // first element
        q->front = 0;
        q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % SIZE;
    }
    q->items[q->rear] = value;
    printf("%d enqueued to the queue.\n", value);
}

// Dequeue functioon
int dequeue(Queue *q) {
    if (q->front == -1) {  // empty check
        printf("Queue is empty! Cannot dequeue.\n");
        return -1;
    }
    int value = q->items[q->front];
    if (q->front == q->rear) { // only one element left
        q->front = q->rear = -1;
    } else {
        q->front = (q->front + 1) % SIZE;
    }
    return value;
}

// Peek operation function
int peek(Queue *q) {
    if (q->front == -1) {
        printf("Queue is empty! Nothing to peek.\n");
        return -1;
    }
    return q->items[q->front];
}

// Display Queue
void display(Queue *q) {
    printf("Current Queue: ");
    for (int i = 0; i < SIZE; i++) {
        if (q->front == -1) { // empty queue
            printf("X");
        } else if ((q->front <= q->rear && i >= q->front && i <= q->rear) || 
                   (q->front > q->rear && (i >= q->front || i <= q->rear))) {
            printf("%d", q->items[i]);
        } else {
            printf("X");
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
        printf("\n--- Circular Queue Simulation ---\n\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Is Full\n");
        printf("6. Is Empty\n");
        printf("7. Exit\n");
        printf("\nEnter your choice: ");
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