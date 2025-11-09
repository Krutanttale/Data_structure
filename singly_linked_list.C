#include <stdio.h>
#include <stdlib.h>
struct Node {
    int bill;
    struct Node* next;
};

struct Node* createNode(int bill) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->bill = bill;
    newNode->next = NULL;
    return newNode;
}
void insertBill(struct Node** head, int bill) {
    struct Node* newNode = createNode(bill);
    if (*head == NULL) {
        *head = newNode;
    } else {
        struct Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void displayBills(struct Node* head) {
    struct Node* temp = head;
    printf("\nBills of the day: ");
    while (temp != NULL) {
        printf("%d ", temp->bill);
        temp = temp->next;
    }
    printf("\n");
}


int totalSales(struct Node* head) {
    int total = 0;
    struct Node* temp = head;
    while (temp != NULL) {
        total += temp->bill;
        temp = temp->next;
    }
    return total;
}


int maxBill(struct Node* head) {
    if (head == NULL) return 0;
    int max = head->bill;
    struct Node* temp = head->next;
    while (temp != NULL) {
        if (temp->bill > max)
            max = temp->bill;
        temp = temp->next;
    }
    return max;
}


int minBill(struct Node* head) {
    if (head == NULL) return 0;
    int min = head->bill;
    struct Node* temp = head->next;
    while (temp != NULL) {
        if (temp->bill < min)
            min = temp->bill;
        temp = temp->next;
    }
    return min;
}


int main() {
    struct Node* head = NULL;
    int choice, bill;

    while (1) {
        printf("\n Coffee Shop \n");
        printf("1. Insert Bill\n");
        printf("2. Display All Bills\n");
        printf("3. Display Total Sales\n");
        printf("4. Display Maximum Bill\n");
        printf("5. Display Minimum Bill\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter bill amount: ");
                scanf("%d", &bill);
                insertBill(&head, bill);
                break;
            case 2:
                displayBills(head);
                break;
            case 3:
                printf("Total Sales = %d\n", totalSales(head));
                break;
            case 4:
                printf("Maximum Bill = %d\n", maxBill(head));
                break;
            case 5:
                printf("Minimum Bill = %d\n", minBill(head));
                break;
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
