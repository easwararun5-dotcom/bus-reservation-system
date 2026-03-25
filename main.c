/*
 * Project Title: Bus Ticket Reservation + Cancellation System
 * Student Name:  [Your Name]
 * Register No:   [Your Reg No]
 * Department:    [Your Department]
 * Course:        C Programming
 * Faculty:       dinakaran.m@vit.ac.in
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ─── Constants ─────────────────────────────────────────────── */
#define MAX_SEATS   20
#define MAX_BOOKINGS 100
#define ROUTES       3
#define FILE_NAME   "bookings.txt"

/* ─── Struct Definitions ─────────────────────────────────────── */

/* Represents a bus route */
struct Route {
    int    routeId;
    char   source[30];
    char   destination[30];
    float  fare;
    int    totalSeats;
    int    bookedSeats[MAX_SEATS]; /* 0 = free, 1 = booked */
};

/* Represents a single booking */
struct Booking {
    int  ticketId;
    char passengerName[50];
    int  routeId;
    int  seatNumber;
    int  active; /* 1 = active, 0 = cancelled */
};

/* ─── Global Data ─────────────────────────────────────────────── */
struct Route   routes[ROUTES];
struct Booking bookings[MAX_BOOKINGS];
int            totalBookings = 0;
int            nextTicketId  = 1001;

/* ─── Function Prototypes ─────────────────────────────────────── */
void  initRoutes(void);
void  displayMenu(void);
void  bookTicket(void);
void  cancelTicket(void);
void  searchTicket(void);
void  displayAvailableSeats(void);
void  dailyCollectionReport(void);
void  saveToFile(void);
void  loadFromFile(void);
int   findRouteIndex(int routeId);
void  printSeatMap(int routeIndex);

/* ═══════════════════════════════════════════════════════════════
   MAIN
   ═══════════════════════════════════════════════════════════════ */
int main(void) {
    int choice;

    initRoutes();
    loadFromFile();

    printf("╔══════════════════════════════════════╗\n");
    printf("║   BUS TICKET RESERVATION SYSTEM      ║\n");
    printf("╚══════════════════════════════════════╝\n\n");

    do {
        displayMenu();
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            /* flush invalid input */
            while (getchar() != '\n');
            printf("Invalid input. Please enter a number.\n");
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1: bookTicket();            break;
            case 2: cancelTicket();          break;
            case 3: searchTicket();          break;
            case 4: displayAvailableSeats(); break;
            case 5: dailyCollectionReport(); break;
            case 6:
                printf("Thank you for using Bus Reservation System!\n");
                break;
            default:
                printf("Invalid choice. Please enter 1-6.\n");
        }
    } while (choice != 6);

    return 0;
}

/* ─── initRoutes ──────────────────────────────────────────────
   Initialises the 3 bus routes with fixed data.
   ─────────────────────────────────────────────────────────── */
void initRoutes(void) {
    /* Route 1 */
    routes[0].routeId    = 101;
    strcpy(routes[0].source,      "Chennai");
    strcpy(routes[0].destination, "Bangalore");
    routes[0].fare        = 350.0f;
    routes[0].totalSeats  = 10;
    memset(routes[0].bookedSeats, 0, sizeof(routes[0].bookedSeats));

    /* Route 2 */
    routes[1].routeId    = 102;
    strcpy(routes[1].source,      "Chennai");
    strcpy(routes[1].destination, "Coimbatore");
    routes[1].fare        = 280.0f;
    routes[1].totalSeats  = 10;
    memset(routes[1].bookedSeats, 0, sizeof(routes[1].bookedSeats));

    /* Route 3 */
    routes[2].routeId    = 103;
    strcpy(routes[2].source,      "Chennai");
    strcpy(routes[2].destination, "Madurai");
    routes[2].fare        = 320.0f;
    routes[2].totalSeats  = 10;
    memset(routes[2].bookedSeats, 0, sizeof(routes[2].bookedSeats));
}

/* ─── displayMenu ────────────────────────────────────────────── */
void displayMenu(void) {
    printf("\n┌─────────────────────────────┐\n");
    printf("│          MAIN MENU          │\n");
    printf("├─────────────────────────────┤\n");
    printf("│ 1. Book Ticket              │\n");
    printf("│ 2. Cancel Ticket            │\n");
    printf("│ 3. Search Ticket            │\n");
    printf("│ 4. View Available Seats     │\n");
    printf("│ 5. Daily Collection Report  │\n");
    printf("│ 6. Exit                     │\n");
    printf("└─────────────────────────────┘\n");
}

/* ─── findRouteIndex ─────────────────────────────────────────── */
int findRouteIndex(int routeId) {
    for (int i = 0; i < ROUTES; i++)
        if (routes[i].routeId == routeId) return i;
    return -1; /* not found */
}

/* ─── printSeatMap ───────────────────────────────────────────── */
void printSeatMap(int ri) {
    printf("Seat map (O=Available, X=Booked):\n");
    for (int s = 1; s <= routes[ri].totalSeats; s++) {
        printf("[%2d:%s] ", s,
               routes[ri].bookedSeats[s - 1] ? "X" : "O");
        if (s % 5 == 0) printf("\n");
    }
    printf("\n");
}

/* ─── bookTicket ─────────────────────────────────────────────── */
void bookTicket(void) {
    int routeId, seatNo, ri;
    char name[50];

    /* Show available routes */
    printf("\n─── Available Routes ───\n");
    for (int i = 0; i < ROUTES; i++) {
        int free = 0;
        for (int s = 0; s < routes[i].totalSeats; s++)
            if (!routes[i].bookedSeats[s]) free++;
        printf("Route %d: %s → %s  |  Fare: Rs %.2f  |  Free seats: %d\n",
               routes[i].routeId,
               routes[i].source,
               routes[i].destination,
               routes[i].fare,
               free);
    }

    printf("\nEnter Route ID: ");
    if (scanf("%d", &routeId) != 1) { while (getchar() != '\n'); return; }

    ri = findRouteIndex(routeId);
    if (ri == -1) { printf("Invalid Route ID.\n"); return; }

    printSeatMap(ri);

    printf("Enter seat number (1-%d): ", routes[ri].totalSeats);
    if (scanf("%d", &seatNo) != 1) { while (getchar() != '\n'); return; }

    /* Validate seat range */
    if (seatNo < 1 || seatNo > routes[ri].totalSeats) {
        printf("Error: Seat number out of range.\n");
        return;
    }
    /* Check if already booked */
    if (routes[ri].bookedSeats[seatNo - 1]) {
        printf("Error: Seat %d is already booked. Choose another.\n", seatNo);
        return;
    }
    /* Check booking array capacity */
    if (totalBookings >= MAX_BOOKINGS) {
        printf("Error: Booking system full.\n");
        return;
    }

    /* Get passenger name */
    printf("Enter passenger name: ");
    while (getchar() != '\n'); /* flush */
    if (fgets(name, sizeof(name), stdin) == NULL) return;
    name[strcspn(name, "\n")] = '\0'; /* remove newline */
    if (strlen(name) == 0) { printf("Error: Name cannot be empty.\n"); return; }

    /* Create booking */
    routes[ri].bookedSeats[seatNo - 1] = 1;
    bookings[totalBookings].ticketId      = nextTicketId++;
    strcpy(bookings[totalBookings].passengerName, name);
    bookings[totalBookings].routeId       = routeId;
    bookings[totalBookings].seatNumber    = seatNo;
    bookings[totalBookings].active        = 1;
    totalBookings++;

    printf("\n✔ Booking Confirmed!\n");
    printf("  Ticket ID   : %d\n", nextTicketId - 1);
    printf("  Passenger   : %s\n", name);
    printf("  Route       : %s → %s\n",
           routes[ri].source, routes[ri].destination);
    printf("  Seat No     : %d\n", seatNo);
    printf("  Fare        : Rs %.2f\n", routes[ri].fare);

    saveToFile();
}

/* ─── cancelTicket ───────────────────────────────────────────── */
void cancelTicket(void) {
    int ticketId;
    printf("\nEnter Ticket ID to cancel: ");
    if (scanf("%d", &ticketId) != 1) { while (getchar() != '\n'); return; }

    /* Validate range */
    if (ticketId < 1001) { printf("Error: Invalid Ticket ID format.\n"); return; }

    for (int i = 0; i < totalBookings; i++) {
        if (bookings[i].ticketId == ticketId) {
            if (!bookings[i].active) {
                printf("Error: Ticket %d is already cancelled.\n", ticketId);
                return;
            }
            /* Free the seat */
            int ri = findRouteIndex(bookings[i].routeId);
            if (ri != -1)
                routes[ri].bookedSeats[bookings[i].seatNumber - 1] = 0;

            bookings[i].active = 0;
            printf("✔ Ticket %d cancelled. Seat %d is now free.\n",
                   ticketId, bookings[i].seatNumber);
            saveToFile();
            return;
        }
    }
    printf("Error: Ticket ID %d not found.\n", ticketId);
}

/* ─── searchTicket ───────────────────────────────────────────── */
void searchTicket(void) {
    int ticketId;
    printf("\nEnter Ticket ID to search: ");
    if (scanf("%d", &ticketId) != 1) { while (getchar() != '\n'); return; }

    for (int i = 0; i < totalBookings; i++) {
        if (bookings[i].ticketId == ticketId) {
            int ri = findRouteIndex(bookings[i].routeId);
            printf("\n─── Ticket Details ───\n");
            printf("  Ticket ID   : %d\n",   bookings[i].ticketId);
            printf("  Passenger   : %s\n",   bookings[i].passengerName);
            printf("  Route       : %s → %s\n",
                   (ri >= 0 ? routes[ri].source      : "N/A"),
                   (ri >= 0 ? routes[ri].destination : "N/A"));
            printf("  Seat No     : %d\n",   bookings[i].seatNumber);
            printf("  Fare        : Rs %.2f\n",
                   (ri >= 0 ? routes[ri].fare : 0.0f));
            printf("  Status      : %s\n",
                   bookings[i].active ? "ACTIVE" : "CANCELLED");
            return;
        }
    }
    printf("Ticket ID %d not found.\n", ticketId);
}

/* ─── displayAvailableSeats ──────────────────────────────────── */
void displayAvailableSeats(void) {
    int routeId;
    printf("\nEnter Route ID (101/102/103): ");
    if (scanf("%d", &routeId) != 1) { while (getchar() != '\n'); return; }

    int ri = findRouteIndex(routeId);
    if (ri == -1) { printf("Invalid Route ID.\n"); return; }

    int freeCount = 0;
    printf("\nRoute %d: %s → %s\n",
           routes[ri].routeId,
           routes[ri].source,
           routes[ri].destination);
    printSeatMap(ri);

    for (int s = 0; s < routes[ri].totalSeats; s++)
        if (!routes[ri].bookedSeats[s]) freeCount++;

    printf("Available seats: %d / %d\n", freeCount, routes[ri].totalSeats);
}

/* ─── dailyCollectionReport ──────────────────────────────────── */
void dailyCollectionReport(void) {
    printf("\n═══════ DAILY COLLECTION REPORT ═══════\n");
    float grandTotal = 0;

    for (int i = 0; i < ROUTES; i++) {
        int count = 0;
        float revenue = 0;
        for (int j = 0; j < totalBookings; j++) {
            if (bookings[j].routeId == routes[i].routeId && bookings[j].active) {
                count++;
                revenue += routes[i].fare;
            }
        }
        printf("Route %d (%s → %s):\n",
               routes[i].routeId,
               routes[i].source,
               routes[i].destination);
        printf("  Tickets Booked : %d\n",      count);
        printf("  Total Revenue  : Rs %.2f\n", revenue);
        grandTotal += revenue;
    }
    printf("───────────────────────────────────────\n");
    printf("GRAND TOTAL REVENUE : Rs %.2f\n",  grandTotal);
    printf("═══════════════════════════════════════\n");
}

/* ─── saveToFile ─────────────────────────────────────────────── */
void saveToFile(void) {
    FILE *fp = fopen(FILE_NAME, "w");
    if (fp == NULL) {
        printf("Warning: Could not save to file.\n");
        return;
    }
    fprintf(fp, "%d %d\n", totalBookings, nextTicketId);
    for (int i = 0; i < totalBookings; i++) {
        fprintf(fp, "%d,%s,%d,%d,%d\n",
                bookings[i].ticketId,
                bookings[i].passengerName,
                bookings[i].routeId,
                bookings[i].seatNumber,
                bookings[i].active);
    }
    /* Save seat states */
    for (int r = 0; r < ROUTES; r++)
        for (int s = 0; s < routes[r].totalSeats; s++)
            fprintf(fp, "%d\n", routes[r].bookedSeats[s]);

    fclose(fp);
}

/* ─── loadFromFile ───────────────────────────────────────────── */
void loadFromFile(void) {
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) return; /* first run – no file yet */

    if (fscanf(fp, "%d %d\n", &totalBookings, &nextTicketId) != 2) {
        fclose(fp);
        return;
    }
    for (int i = 0; i < totalBookings; i++) {
        fscanf(fp, "%d,%49[^,],%d,%d,%d\n",
               &bookings[i].ticketId,
               bookings[i].passengerName,
               &bookings[i].routeId,
               &bookings[i].seatNumber,
               &bookings[i].active);
    }
    for (int r = 0; r < ROUTES; r++)
        for (int s = 0; s < routes[r].totalSeats; s++)
            fscanf(fp, "%d\n", &routes[r].bookedSeats[s]);

    fclose(fp);
    printf("Previous bookings loaded from file.\n");
}
