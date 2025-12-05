#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COACHES 5
#define NAME_LEN 50

struct Coach {
    char name[NAME_LEN];
    int isOccupied;                // 0 = empty, 1 = occupied
    struct Coach *next;
};

// create linked list of 5 coaches
struct Coach* createTrain() {
    struct Coach *head = NULL, *temp = NULL, *newCoach = NULL;
    for (int i = 0; i < MAX_COACHES; i++) {
        newCoach = (struct Coach*)malloc(sizeof(struct Coach));
        if (!newCoach) {
            printf("Memory allocation failed!\n");
            exit(1);
        }
        newCoach->isOccupied = 0;
        strcpy(newCoach->name, "EMPTY");
        newCoach->next = NULL;

        if (head == NULL) {
            head = newCoach;
        } else {
            temp->next = newCoach;
        }
        temp = newCoach;
    }
    return head;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

void displayTrain(struct Coach *head, int passengerCount) {
    struct Coach *temp = head;
    int coachNo = 1;
    printf("\n--- Train Status ---\n");
    while (temp != NULL) {
        if (temp->isOccupied) {
            printf("Coach %d: %s\n", coachNo, temp->name);
        } else {
            printf("Coach %d: [EMPTY]\n", coachNo);
        }
        temp = temp->next;
        coachNo++;
    }
    printf("Total passengers: %d\n", passengerCount);
    printf("Vacant seats   : %d\n", MAX_COACHES - passengerCount);
    printf("---------------------\n\n");
}

void addPassenger(struct Coach *head, int *passengerCount) {
    if (*passengerCount == MAX_COACHES) {
        printf("\nAll compartments are occupied. No vacancy!\n\n");
        return;
    }

    // find first empty coach
    struct Coach *temp = head;
    int coachNo = 1;
    while (temp != NULL && temp->isOccupied == 1) {
        temp = temp->next;
        coachNo++;
    }

    if (temp == NULL) {
        // should not happen because we already checked count
        printf("\nNo empty coach found (unexpected).\n\n");
        return;
    }

    char name[NAME_LEN];
    clearInputBuffer();
    printf("Enter passenger name: ");
    fgets(name, NAME_LEN, stdin);
    // remove newline at end if present
    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }

    strcpy(temp->name, name);
    temp->isOccupied = 1;
    (*passengerCount)++;

    printf("\nPassenger '%s' added to Coach %d.\n", name, coachNo);
    printf("Vacant seats remaining: %d\n\n", MAX_COACHES - *passengerCount);
}

void removePassenger(struct Coach *head, int *passengerCount) {
    int coachNo;
    printf("Enter coach number to remove passenger (1-%d): ", MAX_COACHES);
    scanf("%d", &coachNo);

    if (coachNo < 1 || coachNo > MAX_COACHES) {
        printf("\nInvalid coach number!\n\n");
        return;
    }

    struct Coach *temp = head;
    for (int i = 1; i < coachNo; i++) {
        temp = temp->next;
    }

    if (temp->isOccupied == 0) {
        printf("\nCoach %d is already empty.\n\n", coachNo);
    } else {
        printf("\nPassenger '%s' removed from Coach %d.\n", temp->name, coachNo);
        temp->isOccupied = 0;
        strcpy(temp->name, "EMPTY");
        (*passengerCount)--;
        printf("Vacant seats remaining: %d\n\n", MAX_COACHES - *passengerCount);
    }
}

int main() {
    struct Coach *train = createTrain();
    int passengerCount = 0;
    int choice;

    while (1) {
        printf("===== TRAIN MENU =====\n");
        printf("1. Add passenger\n");
        printf("2. Remove passenger\n");
        printf("3. Display train status\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addPassenger(train, &passengerCount);
                break;
            case 2:
                removePassenger(train, &passengerCount);
                break;
            case 3:
                displayTrain(train, passengerCount);
                break;
            case 4:
                printf("Exiting...\n");
                // free memory
                while (train != NULL) {
                    struct Coach *temp = train;
                    train = train->next;
                    free(temp);
                }
                return 0;
            default:
                printf("Invalid choice! Try again.\n\n");
        }
    }
}
