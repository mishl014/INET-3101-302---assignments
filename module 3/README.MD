# Module 3 Solution - Colossus Airlines Reservation System

## Problem Statement
Write a C seating reservation program for Colossus Airlines, which operates 1 plane (128 seats) across 4 daily flights (2 outbound and 2 inbound). The program must store flight numbers in an array and seat information (seat ID, assignment marker, last name, first name) in an array of structures. It must navigate through a three-level menu using letter labels to select flights, view empty seat counts/lists, display an alphabetical list of assigned passengers, assign seats, and delete seat assignments (with the ability to abort).

## Describe the Solution
The program stores the 4 flight numbers in `int flight_nums[4]` (`102`, `311` outbound; `444`, `519` inbound) and all seat data in a 2D array of `struct Seat` (`flights[4][128]`).
- **First Level Menu:** Lets the user pick Outbound (`a`), Inbound (`b`), or Quit (`c`).
- **Second Level Menu:** Prompts for a valid flight number (`a`) matching the chosen direction, or returns to the main menu (`b`).
- **Third Level Menu:** Uses a `switch` statement to execute empty seat counts, formatted empty seat lists, alphabetical sorting (copied into a temporary array so the original seat order is preserved), seat assignment, seat deletion, and returning to the main menu (`f`). Both assignment and deletion let the user enter `0` (or `abort` for names) to cancel.

## Pros and Cons of Your Solution
**Pros:**
- Keeps the original seat array in seat-number order while sorting a temporary copy for the alphabetical passenger list.
- Validates flight numbers, seat ranges (1–128), already-assigned/empty seats, and clears leftover input characters to prevent infinite menu loops.
- Uses `#define` constants and separate helper functions, making the code easy to read and adjust.

**Cons:**
- Data is stored only in memory; reservations reset when the program exits (adding file I/O would persist them).
- Names are read with `scanf("%39s")`, so multi-word last names with spaces aren't supported.

## Screenshots
- Add your screenshot image(s) here or paste a link to your screen recording showing program inputs and outputs.
