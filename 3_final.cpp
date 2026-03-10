#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structures
struct Flight {
    char destination[30];
    int price;
};

struct Booking {
    struct Flight flight;
    char seats[10][5];
    int seatCount;
};

// Function Declarations
void showWelcome();
void getCustomerNameGraphic(char *name);
void showFlights(struct Flight flights[], int flightCount);
void selectFlight(struct Flight flights[], int flightCount, struct Booking *booking);
void showSeatLayout(struct Booking *booking);
int showBooking(struct Booking booking);
void saveBookingToFile(char *customerName, struct Booking booking);
int askAnotherBooking();

// Global Variables
char customerName[50];
FILE *file;
char seatLayout[6][4][5];
int bookedSeats[6][4];

void initializeSeats() {
    int row, col;
    char seatLetter[] = {'A', 'B', 'C', 'D'};
    for (row = 0; row < 6; row++) {
        for (col = 0; col < 4; col++) {
            sprintf(seatLayout[row][col], "%d%c", row + 1, seatLetter[col]);
            bookedSeats[row][col] = 0; // Reset all seats to available (green)
        }
    }
}

void saveSeatsToFile() {
    int row, col;
    file = fopen("seat_status.txt", "w");
    for (row = 0; row < 6; row++) {
        for (col = 0; col < 4; col++) {
            fprintf(file, "%d ", bookedSeats[row][col]);
        }
        fprintf(file, "\n");
    }
    fclose(file);
}

int main() {
    int gd = DETECT, gm;
    initwindow(1200, 800, "Airline Reservation System");

    struct Flight flights[5] = {
        {"New York", 20000},
        {"London", 18000},
        {"Paris", 17000},
        {"Tokyo", 22000},
        {"Sydney", 25000}
    };

    struct Booking booking;
    int action = 0, again = 0;

    showWelcome();
    getch();
    cleardevice();

    getCustomerNameGraphic(customerName);

    file = fopen("flight_records.txt", "a");
    fprintf(file, "\nCustomer Name: %s\n", customerName);
    fclose(file);

    do {
        cleardevice();
        initializeSeats();  // Reset the seats to available (green)

        showFlights(flights, 5);
        selectFlight(flights, 5, &booking);

        cleardevice();
        showSeatLayout(&booking);

        cleardevice();
        action = showBooking(booking);

        if (action == 0) {  // Cancel booking
            for (int i = 0; i < booking.seatCount; i++) {
                for (int row = 0; row < 6; row++) {
                    for (int col = 0; col < 4; col++) {
                        if (strcmp(booking.seats[i], seatLayout[row][col]) == 0) {
                            bookedSeats[row][col] = 0;  // Mark the seat as available
                        }
                    }
                }
            }
            saveSeatsToFile();

            cleardevice();
            outtextxy(100, 100, "Booking Cancelled. Thank you!");
            delay(1500);
        } else if (action == 1) {  // Confirm booking
            saveBookingToFile(customerName, booking);
            saveSeatsToFile();  // Save booked seats to the file after confirmation

            cleardevice();
            setcolor(GREEN);
            settextstyle(3, HORIZ_DIR, 4);
            outtextxy(300, 300, "Booking Confirmed!");
            delay(1500);
        }

        again = askAnotherBooking();
    } while (again);

    cleardevice();
    setcolor(RED);
    settextstyle(3, HORIZ_DIR, 4);
    outtextxy(300, 300, "Thank you for booking!");

    getch();
    closegraph();
    return 0;
}

void showWelcome() {
    setbkcolor(BLUE);
    cleardevice();
    setcolor(WHITE);
    settextstyle(3, HORIZ_DIR, 5);
    outtextxy(150, 300, "WELCOME  TO  AIRLINE  RESERVATION");
}

void getCustomerNameGraphic(char *name) {
    int index = 0;
    char ch;
    setbkcolor(WHITE);
    cleardevice();
    setcolor(BLUE);
    settextstyle(3, HORIZ_DIR, 4);
    outtextxy(100, 100, "Enter Customer Name:");

    rectangle(100, 200, 800, 250);

    setcolor(RED);
    settextstyle(3, HORIZ_DIR, 3);

    while (1) {
        ch = getch();
        if (ch == 13) {
            name[index] = '\0';
            break;
        } else if (ch == 8) {
            if (index > 0) {
                index--;
                name[index] = '\0';
                setfillstyle(SOLID_FILL, WHITE);
                bar(105, 205, 795, 245);
                outtextxy(110, 210, name);
            }
        } else if (index < 49) {
            name[index++] = ch;
            name[index] = '\0';
            setfillstyle(SOLID_FILL, WHITE);
            bar(105, 205, 795, 245);
            outtextxy(110, 210, name);
        }
    }
}

void showFlights(struct Flight flights[], int flightCount) {
    setbkcolor(BLACK);
    cleardevice();
    settextstyle(3, HORIZ_DIR, 4);
    setcolor(WHITE);
    outtextxy(50, 30, "Select Destination:");

    settextstyle(3, HORIZ_DIR, 2);
    for (int i = 0; i < flightCount; i++) {
        rectangle(50, 100 + i * 80, 450, 160 + i * 80);
        outtextxy(70, 110 + i * 80, flights[i].destination);
        char price[20];
        sprintf(price, "Rs %d", flights[i].price);
        outtextxy(300, 110 + i * 80, price);
    }

    setcolor(YELLOW);
    outtextxy(500, 50, "Click to select a flight");
}

void selectFlight(struct Flight flights[], int flightCount, struct Booking *booking) {
    int x, y;
    int selected = 0;

    while (!selected) {
        if (ismouseclick(WM_LBUTTONDOWN)) {
            getmouseclick(WM_LBUTTONDOWN, x, y);

            for (int i = 0; i < flightCount; i++) {
                if (x > 50 && x < 450 && y > 100 + i * 80 && y < 160 + i * 80) {
                    booking->flight = flights[i];
                    selected = 1;
                    break;
                }
            }
        }
    }
}

void showSeatLayout(struct Booking *booking) {
    int row, col, x, y;
    booking->seatCount = 0;

    cleardevice();
    setcolor(WHITE);
    settextstyle(3, HORIZ_DIR, 2);
    outtextxy(50, 30, "Click to Select/Remove Seats (Max 10). Press ENTER when done.");

    // Legend
    setfillstyle(SOLID_FILL, GREEN);
    bar(600, 30, 630, 60);
    setcolor(WHITE);
    outtextxy(640, 35, "Available");

    setfillstyle(SOLID_FILL, RED);
    bar(800, 30, 830, 60);
    setcolor(WHITE);
    outtextxy(840, 35, "Booked");

    // Initial drawing
    for (row = 0; row < 6; row++) {
        for (col = 0; col < 4; col++) {
            int left = 100 + col * 150;
            int top = 100 + row * 80;
            rectangle(left, top, left + 100, top + 50);

            if (bookedSeats[row][col] == 1) {
                setfillstyle(SOLID_FILL, RED);
            } else {
                setfillstyle(SOLID_FILL, GREEN);
            }
            bar(left + 1, top + 1, left + 99, top + 49);

            setcolor(WHITE);
            outtextxy(left + 30, top + 15, seatLayout[row][col]);
        }
    }

    while (1) {
        if (ismouseclick(WM_LBUTTONDOWN)) {
            getmouseclick(WM_LBUTTONDOWN, x, y);

            for (row = 0; row < 6; row++) {
                for (col = 0; col < 4; col++) {
                    int left = 100 + col * 150;
                    int top = 100 + row * 80;

                    if (x > left && x < left + 100 && y > top && y < top + 50) {
                        // If seat is booked, unbook it (turn green)
                        if (bookedSeats[row][col] == 1) {
                            bookedSeats[row][col] = 0;

                            setfillstyle(SOLID_FILL, GREEN);
                            bar(left + 1, top + 1, left + 99, top + 49);
                            setcolor(WHITE);
                            outtextxy(left + 30, top + 15, seatLayout[row][col]);

                            // Remove from booking->seats list
                            for (int i = 0; i < booking->seatCount; i++) {
                                if (strcmp(booking->seats[i], seatLayout[row][col]) == 0) {
                                    for (int j = i; j < booking->seatCount - 1; j++) {
                                        strcpy(booking->seats[j], booking->seats[j + 1]);
                                    }
                                    booking->seatCount--;
                                    break;
                                }
                            }
                        }
                        // If seat is available and user hasn't reached 10 seats
                        else if (booking->seatCount < 10) {
                            strcpy(booking->seats[booking->seatCount], seatLayout[row][col]);
                            booking->seatCount++;
                            bookedSeats[row][col] = 1;

                            setfillstyle(SOLID_FILL, RED);
                            bar(left + 1, top + 1, left + 99, top + 49);
                            setcolor(WHITE);
                            outtextxy(left + 30, top + 15, seatLayout[row][col]);
                        }
                    }
                }
            }
        }

        if (kbhit()) {
            if (getch() == 13) {
                break;
            }
        }
    }
}

int showBooking(struct Booking booking) {
    int total = booking.flight.price * booking.seatCount;
    int x, y;
    char buffer[100];

    setbkcolor(WHITE);
    cleardevice();
    setcolor(BLACK);
    settextstyle(3, HORIZ_DIR, 4);
    outtextxy(100, 30, "BOOKING SUMMARY:");

    settextstyle(3, HORIZ_DIR, 2);
    sprintf(buffer, "Destination: %s", booking.flight.destination);
    outtextxy(100, 100, buffer);

    sprintf(buffer, "Seats Selected: %d", booking.seatCount);
    outtextxy(100, 160, buffer);

    outtextxy(100, 220, "Seats:");

    for (int i = 0; i < booking.seatCount; i++) {
        outtextxy(150, 260 + i * 40, booking.seats[i]);
    }

    sprintf(buffer, "Total Price: Rs %d", total);
    outtextxy(100, 260 + booking.seatCount * 40, buffer);

    setcolor(BLACK);
    setfillstyle(SOLID_FILL, LIGHTRED);
    bar(600, 600, 850, 660);
    outtextxy(660, 620, "CANCEL");

    setfillstyle(SOLID_FILL, LIGHTGREEN);
    bar(850, 600, 1100, 660);
    outtextxy(910, 620, "CONFIRM");

    while (1) {
        if (ismouseclick(WM_LBUTTONDOWN)) {
            getmouseclick(WM_LBUTTONDOWN, x, y);
            if (y > 600 && y < 660) {
                if (x > 600 && x < 850) return 0;
                else if (x > 850 && x < 1100) return 1;
            }
        }
    }
}

void saveBookingToFile(char *customerName, struct Booking booking) {
    int total = booking.flight.price * booking.seatCount;
    file = fopen("flight_records.txt", "a");
    fprintf(file, "---- Booking ----\n");
    fprintf(file, "Destination: %s\n", booking.flight.destination);
    fprintf(file, "Seats:\n");
    for (int i = 0; i < booking.seatCount; i++) {
        fprintf(file, "%s ", booking.seats[i]);
    }
    fprintf(file, "\nTotal: Rs %d\n", total);
    fprintf(file, "-------------------\n");
    fclose(file);
}

int askAnotherBooking() {
    setbkcolor(WHITE);
    cleardevice();
    setcolor(BLUE);
    settextstyle(3, HORIZ_DIR, 4);
    outtextxy(100, 100, "Do you want to book another flight? (Y/N)");

    char choice = getch();
    if (choice == 'Y' || choice == 'y') return 1;
    else return 0;
}