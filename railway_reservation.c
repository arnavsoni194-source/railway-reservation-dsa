/*
    Railway Reservation & Waiting List System
    DSA Lab Project
    Name: Arnav Soni

    DSA concepts used in this project:
    1. Linked List     -> confirmed passengers of a train
    2. Circular Queue  -> RAC list (array based, fixed size)
    3. Queue           -> waiting list (linked list based, first in first out)

    How a booking works:
    - If seats are available, passenger gets CONFIRMED (linked list)
    - If all seats are full, passenger goes to RAC (circular queue)
    - If RAC is also full, passenger goes to WAITING list (queue)
    - If everything is full, booking is rejected

    When someone cancels:
    - first person in RAC becomes CONFIRMED
    - first person in waiting list moves to RAC
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TRAINS 3
#define RAC_SIZE 2      // size of circular queue
#define WL_LIMIT 3      // max passengers allowed in waiting list

struct Passenger {
    int pnr;
    char name[30];
    int age;
    char gender;
    int seatNo;
    struct Passenger *next;     // only used when passenger is inside a linked list
};

struct Train {
    int trainNo;
    char name[30];
    char source[20];
    char dest[20];
    int totalSeats;

    // confirmed passengers (linked list)
    struct Passenger *confirmedHead;
    int confirmedCount;

    // RAC passengers (circular queue using array)
    struct Passenger rac[RAC_SIZE];
    int racFront;
    int racRear;
    int racCount;

    // waiting list (queue using linked list)
    struct Passenger *wlFront;
    struct Passenger *wlRear;
    int wlCount;
};

struct Train trains[MAX_TRAINS];
int nextPnr = 1001;


/* ---------------- input functions ---------------- */

// reads a number safely, returns -1 if user typed something wrong
int readInt() {
    char line[50];
    int num;

    if (fgets(line, sizeof(line), stdin) == NULL) {
        exit(0);
    }
    if (sscanf(line, "%d", &num) != 1) {
        return -1;
    }
    return num;
}

// reads a full line (with spaces) and removes the enter at the end
void readString(char str[], int size) {
    if (fgets(str, size, stdin) == NULL) {
        exit(0);
    }
    str[strcspn(str, "\n")] = '\0';
}


/* ---------------- train setup ---------------- */

void setupTrain(int i, int no, char name[], char src[], char dest[], int seats) {
    trains[i].trainNo = no;
    strcpy(trains[i].name, name);
    strcpy(trains[i].source, src);
    strcpy(trains[i].dest, dest);
    trains[i].totalSeats = seats;

    trains[i].confirmedHead = NULL;
    trains[i].confirmedCount = 0;

    trains[i].racFront = 0;
    trains[i].racRear = -1;
    trains[i].racCount = 0;

    trains[i].wlFront = NULL;
    trains[i].wlRear = NULL;
    trains[i].wlCount = 0;
}


/* ---------------- LINKED LIST (confirmed passengers) ---------------- */

// add passenger at the end of the list
void addConfirmed(struct Train *t, struct Passenger p) {
    struct Passenger *newNode;
    struct Passenger *temp;

    newNode = (struct Passenger *) malloc(sizeof(struct Passenger));
    if (newNode == NULL) {
        printf("Memory not available!\n");
        exit(1);
    }

    *newNode = p;
    newNode->next = NULL;

    if (t->confirmedHead == NULL) {
        t->confirmedHead = newNode;
    } else {
        temp = t->confirmedHead;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
    t->confirmedCount++;
}

// delete passenger with given pnr, returns 1 if deleted
int removeConfirmed(struct Train *t, int pnr) {
    struct Passenger *temp = t->confirmedHead;
    struct Passenger *prev = NULL;

    while (temp != NULL) {
        if (temp->pnr == pnr) {
            if (prev == NULL) {
                t->confirmedHead = temp->next;      // deleting first node
            } else {
                prev->next = temp->next;
            }
            free(temp);
            t->confirmedCount--;
            return 1;
        }
        prev = temp;
        temp = temp->next;
    }
    return 0;
}

// search pnr in confirmed list, returns pointer or NULL
struct Passenger *searchConfirmed(struct Train *t, int pnr) {
    struct Passenger *temp = t->confirmedHead;

    while (temp != NULL) {
        if (temp->pnr == pnr) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

// finds the first seat number which is not taken by anyone
int findFreeSeat(struct Train *t) {
    int seat, taken;
    struct Passenger *temp;

    for (seat = 1; seat <= t->totalSeats; seat++) {
        taken = 0;
        temp = t->confirmedHead;
        while (temp != NULL) {
            if (temp->seatNo == seat) {
                taken = 1;
                break;
            }
            temp = temp->next;
        }
        if (taken == 0) {
            return seat;
        }
    }
    return -1;
}


/* ---------------- CIRCULAR QUEUE (RAC) ---------------- */

// (caller checks that queue is not full)
void racEnqueue(struct Train *t, struct Passenger p) {
    t->racRear = (t->racRear + 1) % RAC_SIZE;
    t->rac[t->racRear] = p;
    t->racCount++;
}

// (caller checks that queue is not empty)
struct Passenger racDequeue(struct Train *t) {
    struct Passenger p;

    p = t->rac[t->racFront];
    t->racFront = (t->racFront + 1) % RAC_SIZE;
    t->racCount--;
    return p;
}

// returns position of pnr in RAC (1 = first), 0 if not found
int searchRac(struct Train *t, int pnr) {
    int i, index;

    for (i = 0; i < t->racCount; i++) {
        index = (t->racFront + i) % RAC_SIZE;
        if (t->rac[index].pnr == pnr) {
            return i + 1;
        }
    }
    return 0;
}

// remove a passenger from the middle of RAC, shift the others forward
int racRemove(struct Train *t, int pnr) {
    int pos, i, cur, nxt;

    pos = searchRac(t, pnr);
    if (pos == 0) {
        return 0;
    }

    // pos is 1 based so start from pos - 1
    for (i = pos - 1; i < t->racCount - 1; i++) {
        cur = (t->racFront + i) % RAC_SIZE;
        nxt = (t->racFront + i + 1) % RAC_SIZE;
        t->rac[cur] = t->rac[nxt];
    }

    t->racRear = (t->racRear - 1 + RAC_SIZE) % RAC_SIZE;
    t->racCount--;
    return 1;
}


/* ---------------- QUEUE (waiting list) ---------------- */

// add at the rear
void wlEnqueue(struct Train *t, struct Passenger p) {
    struct Passenger *newNode;

    newNode = (struct Passenger *) malloc(sizeof(struct Passenger));
    if (newNode == NULL) {
        printf("Memory not available!\n");
        exit(1);
    }

    *newNode = p;
    newNode->next = NULL;

    if (t->wlRear == NULL) {
        // queue was empty
        t->wlFront = newNode;
        t->wlRear = newNode;
    } else {
        t->wlRear->next = newNode;
        t->wlRear = newNode;
    }
    t->wlCount++;
}

// remove from the front (caller checks queue is not empty)
struct Passenger wlDequeue(struct Train *t) {
    struct Passenger *temp;
    struct Passenger p;

    temp = t->wlFront;
    p = *temp;
    p.next = NULL;

    t->wlFront = temp->next;
    if (t->wlFront == NULL) {
        t->wlRear = NULL;       // queue became empty
    }
    free(temp);
    t->wlCount--;
    return p;
}

// returns position of pnr in waiting list (1 = first), 0 if not found
int searchWl(struct Train *t, int pnr) {
    struct Passenger *temp = t->wlFront;
    int pos = 1;

    while (temp != NULL) {
        if (temp->pnr == pnr) {
            return pos;
        }
        temp = temp->next;
        pos++;
    }
    return 0;
}

// remove a passenger from the middle of waiting list
int wlRemove(struct Train *t, int pnr) {
    struct Passenger *temp = t->wlFront;
    struct Passenger *prev = NULL;

    while (temp != NULL) {
        if (temp->pnr == pnr) {
            if (prev == NULL) {
                t->wlFront = temp->next;
            } else {
                prev->next = temp->next;
            }
            if (temp == t->wlRear) {
                t->wlRear = prev;
            }
            free(temp);
            t->wlCount--;
            return 1;
        }
        prev = temp;
        temp = temp->next;
    }
    return 0;
}


/* ---------------- main features ---------------- */

void showTrains() {
    int i;

    printf("\n%-8s %-22s %-10s %-10s %-6s %-6s %-4s %-4s\n",
           "TrainNo", "Name", "From", "To", "Seats", "Free", "RAC", "WL");
    printf("---------------------------------------------------------------------------\n");
    for (i = 0; i < MAX_TRAINS; i++) {
        printf("%-8d %-22s %-10s %-10s %-6d %-6d %-4d %-4d\n",
               trains[i].trainNo, trains[i].name, trains[i].source, trains[i].dest,
               trains[i].totalSeats, trains[i].totalSeats - trains[i].confirmedCount,
               trains[i].racCount, trains[i].wlCount);
    }
}

// asks user for train number, returns index in trains array (-1 if wrong)
int chooseTrain() {
    int no, i;

    showTrains();
    printf("\nEnter train number: ");
    no = readInt();

    for (i = 0; i < MAX_TRAINS; i++) {
        if (trains[i].trainNo == no) {
            return i;
        }
    }
    printf("Train not found!\n");
    return -1;
}

void bookTicket() {
    int ti, booked;
    struct Train *t;
    struct Passenger p;
    char g[10];

    ti = chooseTrain();
    if (ti == -1) {
        return;
    }
    t = &trains[ti];

    printf("Enter passenger name: ");
    readString(p.name, 30);
    if (strlen(p.name) == 0) {
        printf("Name cannot be empty!\n");
        return;
    }

    printf("Enter age: ");
    p.age = readInt();
    if (p.age <= 0 || p.age > 120) {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter gender (M/F/O): ");
    readString(g, 10);
    p.gender = toupper(g[0]);
    if (p.gender != 'M' && p.gender != 'F' && p.gender != 'O') {
        printf("Invalid gender!\n");
        return;
    }

    p.pnr = nextPnr;
    p.seatNo = 0;
    p.next = NULL;
    booked = 1;

    if (t->confirmedCount < t->totalSeats) {
        // seat is available
        p.seatNo = findFreeSeat(t);
        addConfirmed(t, p);
        printf("\nTicket CONFIRMED!\n");
        printf("PNR: %d | Seat No: %d\n", p.pnr, p.seatNo);
    }
    else if (t->racCount < RAC_SIZE) {
        // no seat but RAC has space
        racEnqueue(t, p);
        printf("\nTrain is full. You are in RAC.\n");
        printf("PNR: %d | RAC position: %d\n", p.pnr, t->racCount);
    }
    else if (t->wlCount < WL_LIMIT) {
        // RAC is also full
        wlEnqueue(t, p);
        printf("\nRAC is full. You are in WAITING LIST.\n");
        printf("PNR: %d | Waiting position: %d\n", p.pnr, t->wlCount);
    }
    else {
        printf("\nSorry, train is full and waiting list is also full.\n");
        booked = 0;
    }

    if (booked == 1) {
        nextPnr++;
    }
}

// called after a cancellation to move people forward
void promotePassengers(struct Train *t) {
    struct Passenger p;

    // step 1: RAC -> confirmed (only if a seat is free)
    if (t->racCount > 0 && t->confirmedCount < t->totalSeats) {
        p = racDequeue(t);
        p.seatNo = findFreeSeat(t);
        addConfirmed(t, p);
        printf(">> %s (PNR %d) moved from RAC to CONFIRMED, seat %d\n",
               p.name, p.pnr, p.seatNo);
    }

    // step 2: waiting list -> RAC (only if RAC has space)
    if (t->wlCount > 0 && t->racCount < RAC_SIZE) {
        p = wlDequeue(t);
        racEnqueue(t, p);
        printf(">> %s (PNR %d) moved from WAITING LIST to RAC\n", p.name, p.pnr);
    }
}

void cancelTicket() {
    int pnr, i, found;
    struct Train *t;

    printf("Enter PNR to cancel: ");
    pnr = readInt();

    found = 0;
    for (i = 0; i < MAX_TRAINS && found == 0; i++) {
        t = &trains[i];

        if (searchConfirmed(t, pnr) != NULL) {
            removeConfirmed(t, pnr);
            printf("\nConfirmed ticket %d cancelled.\n", pnr);
            promotePassengers(t);
            found = 1;
        }
        else if (searchRac(t, pnr) != 0) {
            racRemove(t, pnr);
            printf("\nRAC ticket %d cancelled.\n", pnr);
            promotePassengers(t);
            found = 1;
        }
        else if (searchWl(t, pnr) != 0) {
            wlRemove(t, pnr);
            printf("\nWaiting list ticket %d cancelled.\n", pnr);
            found = 1;
        }
    }

    if (found == 0) {
        printf("\nPNR not found!\n");
    }
}

void checkStatus() {
    int pnr, i, pos, found;
    struct Train *t;
    struct Passenger *p;

    printf("Enter PNR: ");
    pnr = readInt();

    found = 0;
    for (i = 0; i < MAX_TRAINS && found == 0; i++) {
        t = &trains[i];

        p = searchConfirmed(t, pnr);
        if (p != NULL) {
            printf("\nPassenger : %s\n", p->name);
            printf("Train     : %d %s\n", t->trainNo, t->name);
            printf("Status    : CONFIRMED, Seat No %d\n", p->seatNo);
            found = 1;
            break;
        }

        pos = searchRac(t, pnr);
        if (pos != 0) {
            p = &t->rac[(t->racFront + pos - 1) % RAC_SIZE];
            printf("\nPassenger : %s\n", p->name);
            printf("Train     : %d %s\n", t->trainNo, t->name);
            printf("Status    : RAC, position %d\n", pos);
            found = 1;
            break;
        }

        pos = searchWl(t, pnr);
        if (pos != 0) {
            // find the node again to print the name
            p = t->wlFront;
            while (p->pnr != pnr) {
                p = p->next;
            }
            printf("\nPassenger : %s\n", p->name);
            printf("Train     : %d %s\n", t->trainNo, t->name);
            printf("Status    : WAITING LIST, position %d\n", pos);
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("\nPNR not found!\n");
    }
}

void showChart() {
    int ti, i, index, pos;
    struct Train *t;
    struct Passenger *temp;

    ti = chooseTrain();
    if (ti == -1) {
        return;
    }
    t = &trains[ti];

    printf("\n===== %d %s (%s to %s) =====\n", t->trainNo, t->name, t->source, t->dest);

    // confirmed list
    printf("\n--- CONFIRMED (linked list) ---\n");
    if (t->confirmedHead == NULL) {
        printf("No passengers yet.\n");
    } else {
        printf("%-6s %-20s %-4s %-7s %-4s\n", "PNR", "Name", "Age", "Gender", "Seat");
        temp = t->confirmedHead;
        while (temp != NULL) {
            printf("%-6d %-20s %-4d %-7c %-4d\n",
                   temp->pnr, temp->name, temp->age, temp->gender, temp->seatNo);
            temp = temp->next;
        }
    }

    // RAC
    printf("\n--- RAC (circular queue) ---\n");
    printf("front = %d, rear = %d, count = %d\n", t->racFront, t->racRear, t->racCount);
    if (t->racCount == 0) {
        printf("RAC is empty.\n");
    } else {
        printf("%-4s %-6s %-20s %-4s %-7s\n", "No.", "PNR", "Name", "Age", "Gender");
        for (i = 0; i < t->racCount; i++) {
            index = (t->racFront + i) % RAC_SIZE;
            printf("%-4d %-6d %-20s %-4d %-7c\n", i + 1, t->rac[index].pnr,
                   t->rac[index].name, t->rac[index].age, t->rac[index].gender);
        }
    }

    // waiting list
    printf("\n--- WAITING LIST (queue) ---\n");
    if (t->wlFront == NULL) {
        printf("Waiting list is empty.\n");
    } else {
        printf("%-4s %-6s %-20s %-4s %-7s\n", "No.", "PNR", "Name", "Age", "Gender");
        temp = t->wlFront;
        pos = 1;
        while (temp != NULL) {
            printf("%-4d %-6d %-20s %-4d %-7c\n", pos, temp->pnr, temp->name,
                   temp->age, temp->gender);
            temp = temp->next;
            pos++;
        }
    }
}

// free all the memory before closing the program
void freeAll() {
    int i;
    struct Passenger *temp;

    for (i = 0; i < MAX_TRAINS; i++) {
        while (trains[i].confirmedHead != NULL) {
            temp = trains[i].confirmedHead;
            trains[i].confirmedHead = temp->next;
            free(temp);
        }
        while (trains[i].wlFront != NULL) {
            temp = trains[i].wlFront;
            trains[i].wlFront = temp->next;
            free(temp);
        }
    }
}

int main() {
    int choice;

    // some trains for the demo (seats are kept small so that it is easy to test)
    setupTrain(0, 12015, "Ajmer Shatabdi", "Delhi", "Ajmer", 4);
    setupTrain(1, 12956, "Jaipur Mumbai SF Exp", "Jaipur", "Mumbai", 6);
    setupTrain(2, 12345, "Delhi Jaipur Express", "Delhi", "Jaipur", 3);

    do {
        printf("\n=====================================\n");
        printf("   RAILWAY RESERVATION SYSTEM\n");
        printf("=====================================\n");
        printf("1. Show all trains\n");
        printf("2. Book ticket\n");
        printf("3. Cancel ticket\n");
        printf("4. Check PNR status\n");
        printf("5. Show passenger chart of a train\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        choice = readInt();

        switch (choice) {
            case 1:
                showTrains();
                break;
            case 2:
                bookTicket();
                break;
            case 3:
                cancelTicket();
                break;
            case 4:
                checkStatus();
                break;
            case 5:
                showChart();
                break;
            case 6:
                printf("\nThank you! Exiting...\n");
                break;
            default:
                printf("\nInvalid choice, try again.\n");
        }
    } while (choice != 6);

    freeAll();
    return 0;
}
