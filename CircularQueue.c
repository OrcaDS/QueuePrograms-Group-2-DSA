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
    if ((q->rear + 1) % SIZE == q->front) {  // check if queue is full (circularly)
        printf("Queue is full! Cannot enqueue %d\n", value);  // print message if full
        return;  // exit function, cannot insert
    }
    if (q->front == -1) { // check if queue is empty (first element)
        q->front = 0; // set front to 0
        q->rear = 0;  // set rear to 0
    } else {
        q->rear = (q->rear + 1) % SIZE; // move rear forward circularly
    }
    q->items[q->rear] = value; // insert value at rear
    printf("%d enqueued to the queue.\n", value); // confirm insertion
}

// Dequeue function
int dequeue(Queue *q) {
    if (q->front == -1) {  // check if queue is empty
        printf("Queue is empty! Cannot dequeue.\n"); // print message if empty
        return -1; // return -1 to indicate failure
    }
    int value = q->items[q->front]; // take value at front
    if (q->front == q->rear) { // check if only one element left
        q->front = q->rear = -1; // reset queue to empty
    } else {
        q->front = (q->front + 1) % SIZE; // move front forward circularly
    }
    return value; // return dequeued value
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
    printf("Current Queue: "); // print heading
    for (int i = 0; i < SIZE; i++) { // loop through all indices of the array
        if (q->front == -1) { // check if queue is empty
            printf("X"); // print X for empty slots
        } else if ((q->front <= q->rear && i >= q->front && i <= q->rear) ||  // normal case: front <= rear
                   (q->front > q->rear && (i >= q->front || i <= q->rear))) { // wrapped around case: front > rear
            printf("%d", q->items[i]); // print actual queue element
        } else {
            printf("X"); // print X for empty slots outside queue
        }

        if (i < SIZE - 1) printf(", "); // add comma between elements
    }
    printf("\n"); // move to next line after printing queue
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