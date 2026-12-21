#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define NUM_FLIGHTS 4
#define NUM_SEATS   128
#define NAME_LEN    40

struct Seat {
    int id;
    int assigned;
    char last[NAME_LEN];
    char first[NAME_LEN];
};

void init_seats(struct Seat flights[NUM_FLIGHTS][NUM_SEATS]);
void clear_line(void);
char get_letter(void);
int  find_flight(const int flight_nums[], int target, int is_outbound);
void flight_menu(struct Seat seats[], int flight_num);
void show_empty_count(const struct Seat seats[]);
void show_empty_list(const struct Seat seats[]);
void show_alpha_list(const struct Seat seats[]);
void assign_seat(struct Seat seats[]);
void delete_seat(struct Seat seats[]);

int main(void)
{
    int flight_nums[NUM_FLIGHTS] = {102, 311, 444, 519};
    struct Seat flights[NUM_FLIGHTS][NUM_SEATS];
    char choice, sub_choice;
    int is_outbound, target_flight, idx;

    init_seats(flights);

    while (1)
    {
        printf("\nTo choose a function, enter its letter label:\n");
        printf("a) Outbound Flight\n");
        printf("b) Inbound Flight\n");
        printf("c) Quit\n");
        printf("Choice: ");
        choice = get_letter();

        if (choice == 'c')
        {
            printf("Goodbye!\n");
            break;
        }
        else if (choice == 'a' || choice == 'b')
        {
            is_outbound = (choice == 'a');

            while (1)
            {
                printf("\n--- %s Flights (", is_outbound ? "Outbound" : "Inbound");
                if (is_outbound)
                    printf("%d, %d) ---\n", flight_nums[0], flight_nums[1]);
                else
                    printf("%d, %d) ---\n", flight_nums[2], flight_nums[3]);

                printf("To choose a function, enter its letter label:\n");
                printf("a) Flight Number\n");
                printf("b) Back to Main\n");
                printf("Choice: ");
                sub_choice = get_letter();

                if (sub_choice == 'b')
                    break;
                else if (sub_choice == 'a')
                {
                    printf("Enter flight number: ");
                    if (scanf("%d", &target_flight) != 1)
                    {
                        printf("Invalid input.\n");
                        clear_line();
                        continue;
                    }
                    clear_line();

                    idx = find_flight(flight_nums, target_flight, is_outbound);
                    if (idx == -1)
                    {
                        printf("Error: %d is not a valid %s flight number.\n",
                               target_flight, is_outbound ? "outbound" : "inbound");
                    }
                    else
                    {
                        flight_menu(flights[idx], flight_nums[idx]);
                        break;
                    }
                }
                else
                {
                    printf("Invalid choice. Please enter a or b.\n");
                }
            }
        }
        else
        {
            printf("Invalid choice. Please enter a, b, or c.\n");
        }
    }

    return 0;
}

void init_seats(struct Seat flights[NUM_FLIGHTS][NUM_SEATS])
{
    for (int f = 0; f < NUM_FLIGHTS; f++)
    {
        for (int s = 0; s < NUM_SEATS; s++)
        {
            flights[f][s].id = s + 1;
            flights[f][s].assigned = 0;
            flights[f][s].last[0] = '\0';
            flights[f][s].first[0] = '\0';
        }
    }
}

void clear_line(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        continue;
}

char get_letter(void)
{
    int ch = getchar();
    while (ch == '\n' || ch == ' ' || ch == '\t')
        ch = getchar();
    clear_line();
    return (char)tolower(ch);
}

int find_flight(const int flight_nums[], int target, int is_outbound)
{
    int start = is_outbound ? 0 : 2;
    int end   = start + 2;

    for (int i = start; i < end; i++)
    {
        if (flight_nums[i] == target)
            return i;
    }
    return -1;
}

void flight_menu(struct Seat seats[], int flight_num)
{
    char choice;

    while (1)
    {
        printf("\n=== Flight %d Menu ===\n", flight_num);
        printf("To choose a function, enter its letter label:\n");
        printf("a) Show number of empty seats\n");
        printf("b) Show list of empty seats\n");
        printf("c) Show alphabetical list of seats\n");
        printf("d) Assign a customer to a seat assignment\n");
        printf("e) Delete a seat assignment\n");
        printf("f) Return to Main menu\n");
        printf("Choice: ");
        choice = get_letter();

        switch (choice)
        {
            case 'a': show_empty_count(seats); break;
            case 'b': show_empty_list(seats);  break;
            case 'c': show_alpha_list(seats);  break;
            case 'd': assign_seat(seats);      break;
            case 'e': delete_seat(seats);      break;
            case 'f': return;
            default:  printf("Invalid choice. Please enter a through f.\n");
        }
    }
}

void show_empty_count(const struct Seat seats[])
{
    int count = 0;
    for (int i = 0; i < NUM_SEATS; i++)
    {
        if (!seats[i].assigned)
            count++;
    }
    printf("Number of empty seats: %d\n", count);
}

void show_empty_list(const struct Seat seats[])
{
    int count = 0;
    printf("Empty seats:\n");
    for (int i = 0; i < NUM_SEATS; i++)
    {
        if (!seats[i].assigned)
        {
            printf("%4d", seats[i].id);
            count++;
            if (count % 16 == 0)
                putchar('\n');
        }
    }
    if (count % 16 != 0)
        putchar('\n');
    if (count == 0)
        printf("None. Flight is full.\n");
}

void show_alpha_list(const struct Seat seats[])
{
    struct Seat sorted[NUM_SEATS];
    int count = 0;

    for (int i = 0; i < NUM_SEATS; i++)
    {
        if (seats[i].assigned)
            sorted[count++] = seats[i];
    }

    if (count == 0)
    {
        printf("No seats are currently assigned.\n");
        return;
    }

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            int cmp = strcmp(sorted[i].last, sorted[j].last);
            if (cmp == 0)
                cmp = strcmp(sorted[i].first, sorted[j].first);

            if (cmp > 0)
            {
                struct Seat temp = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = temp;
            }
        }
    }

    printf("\nAssigned seats (alphabetical by last name):\n");
    for (int i = 0; i < count; i++)
    {
        printf("Seat %3d: %s, %s\n",
               sorted[i].id, sorted[i].last, sorted[i].first);
    }
}

void assign_seat(struct Seat seats[])
{
    int seat_id;
    char first[NAME_LEN], last[NAME_LEN];

    printf("Enter seat number (1-%d), or 0 to abort: ", NUM_SEATS);
    if (scanf("%d", &seat_id) != 1)
    {
        printf("Invalid input. Assignment aborted.\n");
        clear_line();
        return;
    }
    clear_line();

    if (seat_id == 0)
    {
        printf("Assignment aborted.\n");
        return;
    }
    if (seat_id < 1 || seat_id > NUM_SEATS)
    {
        printf("Error: Seat number must be between 1 and %d.\n", NUM_SEATS);
        return;
    }
    if (seats[seat_id - 1].assigned)
    {
        printf("Error: Seat %d is already assigned.\n", seat_id);
        return;
    }

    printf("Enter passenger first name (or type 'abort' to cancel): ");
    scanf("%39s", first);
    clear_line();
    if (strcmp(first, "abort") == 0)
    {
        printf("Assignment aborted.\n");
        return;
    }

    printf("Enter passenger last name (or type 'abort' to cancel): ");
    scanf("%39s", last);
    clear_line();
    if (strcmp(last, "abort") == 0)
    {
        printf("Assignment aborted.\n");
        return;
    }

    seats[seat_id - 1].assigned = 1;
    strncpy(seats[seat_id - 1].first, first, NAME_LEN - 1);
    seats[seat_id - 1].first[NAME_LEN - 1] = '\0';
    strncpy(seats[seat_id - 1].last, last, NAME_LEN - 1);
    seats[seat_id - 1].last[NAME_LEN - 1] = '\0';

    printf("Seat %d assigned to %s %s.\n", seat_id, first, last);
}

void delete_seat(struct Seat seats[])
{
    int seat_id;

    printf("Enter seat number to delete (1-%d), or 0 to abort: ", NUM_SEATS);
    if (scanf("%d", &seat_id) != 1)
    {
        printf("Invalid input. Deletion aborted.\n");
        clear_line();
        return;
    }
    clear_line();

    if (seat_id == 0)
    {
        printf("Deletion aborted.\n");
        return;
    }
    if (seat_id < 1 || seat_id > NUM_SEATS)
    {
        printf("Error: Seat number must be between 1 and %d.\n", NUM_SEATS);
        return;
    }
    if (!seats[seat_id - 1].assigned)
    {
        printf("Error: Seat %d is already empty.\n", seat_id);
        return;
    }

    seats[seat_id - 1].assigned = 0;
    seats[seat_id - 1].first[0] = '\0';
    seats[seat_id - 1].last[0] = '\0';
    printf("Assignment for seat %d deleted.\n", seat_id);
}
