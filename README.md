# Railway Reservation & Waiting List System

**DSA Lab Project**  
**Student:** Arnav Soni

## About the project

This is a menu-driven railway reservation program written in C. It lets a user view trains, book or cancel tickets, check a booking by its PNR, and display a train's passenger chart.

## Data structures used

- **Linked list:** Stores confirmed passengers. Each passenger node contains their details and a link to the next node.
- **Circular queue:** Stores RAC passengers in a fixed-size array. The array positions are reused as passengers move out.
- **Queue (linked list):** Stores waiting-list passengers in first-in, first-out order (FIFO).

## How booking works

1. The user selects a train and enters passenger details.
2. If a seat is free, the passenger is added to the confirmed list and receives a seat number.
3. If all seats are taken but RAC has room, the passenger joins RAC.
4. If RAC is full but the waiting list has room, the passenger joins the waiting list.
5. If all three are full, the booking is rejected.

Each successful booking receives a unique PNR, starting at `1001`.

## Cancellation and promotion

- Cancelling a confirmed ticket frees its seat. If RAC has a passenger, the first RAC passenger is promoted to confirmed and gets the seat.
- If the waiting list has a passenger and RAC has room, its first passenger moves to RAC.
- Cancelling a RAC ticket can allow the first waiting-list passenger to move into RAC.
- Cancelling a waiting-list ticket removes that passenger from the list.

## Demo limits and trains

The program is configured for three trains. Each train has its own seat capacity, RAC queue, and waiting list.

- Ajmer Shatabdi: 4 seats
- Jaipur Mumbai SF Exp: 6 seats
- Delhi Jaipur Express: 3 seats

Each train allows up to 2 RAC passengers and 3 waiting-list passengers. These small capacities make the program easier to demonstrate.

## Menu options

1. Show all trains and their availability
2. Book a ticket
3. Cancel a ticket using its PNR
4. Check PNR status
5. Show a train's passenger chart
6. Exit

## Build and run

Save the source code as `railway.c`. With GCC installed, compile and run it from a terminal:

```bash
gcc railway.c -o railway
./railway
```

On Windows with MinGW GCC:

```bash
gcc railway.c -o railway.exe
railway.exe
```

## Main functions

- `setupTrain()` initializes each train and its empty passenger structures.
- `bookTicket()` validates details and places a passenger in the appropriate section.
- `cancelTicket()` finds and removes a passenger by PNR.
- `promotePassengers()` moves passengers forward after a cancellation.
- `checkStatus()` searches for a PNR and displays its current status.
- `showChart()` displays confirmed, RAC, and waiting-list passengers for a train.
- `freeAll()` releases dynamically allocated linked-list nodes before exit.

## Header files

- `stdio.h` — input and output functions
- `stdlib.h` — dynamic memory functions and program exit
- `string.h` — string operations
- `ctype.h` — character conversion, used to make gender input uppercase

## Note

This is an educational DSA demonstration. Passenger and booking data are kept in memory while the program runs; they are not saved to a file or database.
