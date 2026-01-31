#include <stdio.h>
#include <string.h>

#define MAX 50

// Structure for an order
struct Order {
    int id;
    char customer[50];
    char item[50];
};

// Queue for pending orders
struct Order queue[MAX];
int front = -1, rear = -1;

// Stack for completed orders
struct Order stack[MAX];
int top = -1;

// Function to add an order to queue
void placeOrder(struct Order o) {
    if (rear == MAX - 1) {
        printf("Order queue is full!\n");
        return;
    }
    if (front == -1) front = 0;
    queue[++rear] = o;
    printf("Order #%d placed successfully!\n", o.id);
}

// Function to process next order (move from queue to stack)
void processOrder() {
    if (front == -1) {
        printf("No pending orders!\n");
        return;
    }
    struct Order current = queue[front];
    if (front == rear) front = rear = -1;
    else front++;

    // Push to stack
    stack[++top] = current;
    printf("Order #%d (%s - %s) completed!\n", current.id, current.customer, current.item);
}

// Function to show pending orders
void showPendingOrders() {
    if (front == -1) {
        printf("No pending orders!\n");
        return;
    }
    printf("\nPending Orders:\n");
    for (int i = front; i <= rear; i++)
        printf("Order #%d: %s ordered %s\n", queue[i].id, queue[i].customer, queue[i].item);
}

// Function to show completed orders
void showCompletedOrders() {
    if (top == -1) {
        printf("No completed orders!\n");
        return;
    }
    printf("\nCompleted Orders :\n");
    for (int i = top; i >= 0; i--)
        printf("Order #%d: %s - %s\n", stack[i].id, stack[i].customer, stack[i].item);
}

// Function to show last completed order
void showLastCompleted() {
    if (top == -1) {
        printf("No completed orders yet!\n");
        return;
    }
    printf("\nLast Completed Order: #%d (%s - %s)\n",
           stack[top].id, stack[top].customer, stack[top].item);
}

int main() {
    int choice;
    int orderId = 1;
    struct Order o;

    do {
        printf("\n=== Restaurant Order Management System ===\n");
        printf("1. Place New Order\n");
        printf("2. View Pending Orders\n");
        printf("3. Process Next Order\n");
        printf("4. View Completed Orders\n");
        printf("5. View Last Completed Order\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // clear input buffer

        switch (choice) {
            case 1:
                printf("Enter customer name: ");
                fgets(o.customer, sizeof(o.customer), stdin);
                o.customer[strcspn(o.customer, "\n")] = '\0';

                printf("Enter item name: ");
                fgets(o.item, sizeof(o.item), stdin);
                o.item[strcspn(o.item, "\n")] = '\0';

                o.id = orderId++;
                placeOrder(o);
                break;

            case 2:
                showPendingOrders();
                break;

            case 3:
                processOrder();
                break;

            case 4:
                showCompletedOrders();
                break;

            case 5:
                showLastCompleted();
                break;

            case 6:
                printf("Exiting system... Thank you!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 6);

    return 0;
}
