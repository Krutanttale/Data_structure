#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 10

struct Node
{
    int key;
    int value;
    struct Node *next;
};

struct Node *hashTable[TABLE_SIZE];

int main() {
    int choice, key, value, index;
    struct Node *newNode, *current;

    for (int i = 0; i < TABLE_SIZE; i++) {
        hashTable[i] = NULL;
    }

    while (1)
        {
        printf("\nMenu:\n");
        printf("1. Insert Data\n");
        printf("2. Search Data\n");
        printf("3. Display Table\n");
        printf("4. Exit Program\n");
        printf("Enter option number: ");

        if (scanf("%d", &choice) != 1) {
            printf("Error: Enter only numbers, please restart the program.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                printf("Enter Key (number): ");
                if (scanf("%d", &key) != 1) continue;
                printf("Enter Value (number): ");
                if (scanf("%d", &value) != 1) continue;

                index = key % TABLE_SIZE;

                newNode = (struct Node *)malloc(sizeof(struct Node));
                if (newNode == NULL) {
                    printf("Error: Can't allocate memory!\n");
                    exit(1);
                }
                newNode->key = key;
                newNode->value = value;
                newNode->next = NULL;

                if (hashTable[index] == NULL) {
                    hashTable[index] = newNode;
                    printf("Inserted Key %d at index %d.\n", key, index);
                } else {
                    newNode->next = hashTable[index];
                    hashTable[index] = newNode;
                    printf("Collision handled! Inserted Key %d at index %d (Chaining).\n", key, index);
                }
                break;

            case 2:
                printf("Enter Key to search: ");
                if (scanf("%d", &key) != 1) continue;

                index = key % TABLE_SIZE;

                current = hashTable[index];
                int found = 0;

                while (current != NULL) {
                    if (current->key == key) {
                        printf("Found it! Key %d is at index %d, Value is: %d\n", key, index, current->value);
                        found = 1;
                        break;
                    }
                    current = current->next;
                }

                if (!found) {
                    printf("Sorry, Key %d was not found.\n", key);
                }
                break;

            case 3:

                for (int i = 0; i < TABLE_SIZE; i++)
                {
                    printf("Index [%d]: ", i);
                    current = hashTable[i];

                    if (current == NULL)
                    {
                        printf("EMPTY\n");
                    } else {
                        while (current != NULL)
                        {
                            printf("(Key:%d Value:%d) --> ", current->key, current->value);
                            current = current->next;
                        }
                        printf("END\n");
                    }
                }
                printf("------------------ \n");
                break;

            case 4:
                printf("Exiting. Thanks for testing!\n");

                for (int i = 0; i < TABLE_SIZE; i++)
                {
                    current = hashTable[i];
                    struct Node *temp;
                    while (current != NULL) {
                        temp = current;
                        current = current->next;
                        free(temp);
                    }
                }

                return 0;

            default:
                printf("Not a valid option. Try again.\n");
        }
    }

    return 0;
}
