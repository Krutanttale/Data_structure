#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_TITLE_LEN 50
typedef struct SongNode
{
    char title[MAX_TITLE_LEN];
    struct SongNode* next;
} SongNode;
int main()
{
    SongNode* last = NULL;
    SongNode *newNode, *current, *prev;
    char inputTitle[MAX_TITLE_LEN];
    int choice;
    while (1)
    {
        printf("\n----------------------------------------\n");
        printf("1. Insert Song\n");
        printf("2. Delete Song\n");
        printf("3. Play Songs (Traversal)\n");
        printf("4. Search for a Song\n");
        printf("5. Display Playlist\n");
        printf("6. Count Songs\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            while(getchar() != '\n');
            choice = -1;
        }
        while(getchar() != '\n');
        switch (choice)
        {
            case 1:
                printf("Enter song title to insert: ");
                fgets(inputTitle, MAX_TITLE_LEN, stdin);
                inputTitle[strcspn(inputTitle, "\n")] = 0;

                newNode = (SongNode*)malloc(sizeof(SongNode));
                if (newNode == NULL)
                {
                    printf(" Memory allocation failed.\n");
                    break;
                }
                strcpy(newNode->title, inputTitle);

                if (last == NULL)
                {

                    last = newNode;
                    last->next = last;
                } else
                {

                    newNode->next = last->next;
                    last->next = newNode;
                    last = newNode;
                }
                printf(" Song '%s' added.\n", inputTitle);
                break;

            case 2:
                if (last == NULL)
                {
                    printf(" Playlist is empty. Cannot delete.\n");
                    break;
                }

                printf("Enter song title to delete: ");
                fgets(inputTitle, MAX_TITLE_LEN, stdin);
                inputTitle[strcspn(inputTitle, "\n")] = 0;
                current = last->next;
                prev = last;
                int found_delete = 0;
                if (current == last && strcmp(current->title, inputTitle) == 0)
                {
                    free(last);
                    last = NULL;
                    found_delete = 1;
                    printf(" Song '%s' deleted. (Playlist empty).\n", inputTitle);
                } else
                {
                    do
                    {
                        if (strcmp(current->title, inputTitle) == 0)
                        {
                            found_delete = 1;
                            break;
                        }
                        prev = current;
                        current = current->next;
                    } while (current != last->next);

                    if (found_delete)
                        {
                        prev->next = current->next;
                        if (current == last) {
                            last = prev;
                        }

                        printf(" Song '%s' deleted.\n", current->title);
                        free(current);
                    } else
                    {
                        printf(" Song not found: %s\n", inputTitle);
                    }
                }
                break;

            case 3:
                if (last == NULL)
                {
                    printf(" Playlist is empty. Nothing to play.\n");
                    break;
                }
                current = last->next;
                int play_count = 0;
                printf("\n Starting continuous playback (first 5 songs loop demonstration):\n");
                do
                {
                    printf("   Playing: %s\n", current->title);
                    current = current->next;
                    play_count++;
                } while (current != last->next && play_count < 5);

                printf("Last song finished, looping back to the first song (Next: %s)...\n", current->title);
                break;
            case 4:
                if (last == NULL)
                {
                    printf(" Playlist is empty.\n");
                    break;
                }
                printf("Enter song title to search: ");
                fgets(inputTitle, MAX_TITLE_LEN, stdin);
                inputTitle[strcspn(inputTitle, "\n")] = 0;
                current = last->next;
                int index = 1;
                int found_search = 0;
                do
                {
                    if (strcmp(current->title, inputTitle) == 0)
                    {
                        printf(" Song found! Title: %s, Position: %d\n", current->title, index);
                        found_search = 1;
                        break;
                    }
                    current = current->next;
                    index++;
                } while (current != last->next);

                if (!found_search)
                {
                    printf(" Song not found: %s\n", inputTitle);
                }
                break;
            case 5:
                if (last == NULL)
                {
                    printf("\n The playlist is currently empty.\n");
                    break;
                }
                current = last->next;
                index = 1;
                printf("\n--- Current Playlist ---\n");
                do {
                    printf("%d. %s", index, current->title);
                    if (current == last->next)
                    {
                        printf(" (START)");
                    }
                    if (current == last) {
                        printf(" (END, points to START)");
                    }
                    printf("\n");
                    current = current->next;
                    index++;
                } while (current != last->next);
                printf("------------------------\n");
                break;
            case 6:
                if (last == NULL) {
                    printf("Total songs: 0\n");
                    break;
                }

                current = last->next;
                int count = 0;

                do {
                    count++;
                    current = current->next;
                } while (current != last->next);

                printf("Total songs in playlist: %d\n", count);
                break;
            case 0:
                printf("Exiting program. Cleaning up memory...\n");
                current = last;
                if (current != NULL) {
                    SongNode* head = last->next;
                    SongNode* temp;
                    current = head;
                    while (current != last)
                    {
                        temp = current->next;
                        free(current);
                        current = temp;
                    }
                    free(last);
                }
                last = NULL;
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}
