#include "address_book.h"
#include <sys/types.h>
#include <signal.h>
#include <unistd.h>
#include "interface.h"

static void get_home_path(char *home, size_t path_size, const char *file_name);

static volatile __sig_atomic_t stop_requested = 0;

static void handle_shutdown(int sig);

int main(void)
{
    struct sigaction sa;
    sa.sa_handler = handle_shutdown;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

    AddressBook *book = NULL;
    char path[256];

    get_home_path(path, sizeof(path), "addresses.csv");

    FILE *file = fopen(path, "r");

    if (file == NULL)
    {
        fprintf(stderr, "Could not open %s.\n", path);
        return 1;
    }

    printf("File found at: %s\n", path);

    load_addresses(file, &book);

    int num = 0;
    while (num != 8 && !stop_requested)
    {

        num = options();

        if (stop_requested)
        {
            break;
        }

        switch (num)
        {
        case 1:
        {
            system("clear");
            display_all_records(book);
            break;
        }

        case 2:
        {
            system("clear");
            printf("Add new address                     - 2 \n");
            address_input(&book);
            break;
        }
        case 3:
        {
            system("clear");
            printf("Add new address with position       - 3 \n");
            int pos = position();
            if (pos == -1)
            {
                fprintf(stderr, "Error: position() failed.\n");
                break;
            }

            AddressBook temp = get_input();
            add_new_addr_pos(&book, temp, pos);
            break;
        }

        case 4:
        {
            system("clear");
            printf("Delete address with position        - 4 \n");
            int pos = position();
            if (pos == -1)
            {
                fprintf(stderr, "Error: position() failed.\n");
                break;
            }

            delete_address_pos(&book, pos);
            break;
        }

        case 5:
        {
            system("clear");
            printf("Delete whole address book           - 5 \n");
            delete_address_book(&book);
            break;
        }

        case 6:
        {
            system("clear");
            printf("Find address by position            - 6 \n");
            int pos = position();
            AddressBook *found = find_pos_address(book, pos);

            if (found == NULL)
            {
                fprintf(stderr, "No address at that position.\n");
                break;
            }
            else
            {
                printf("\n-----Address record of No.%d-----\n", pos);
                printf("Name: %s\n", found->name);
                printf("Surname: %s\n", found->surname);
                printf("Email: %s\n", found->email);
                printf("Phone number: %s\n", found->phone_number);
                break;
            }
        }
        case 7:
        {
            system("clear");
            printf("Find adddress by keyword            - 7 \n");
            AddressBook *matches[100];
            char string[50];
            printf("Enter a keyword: ");
            read_line(string, sizeof(string));
            int n = find_address(book, string, matches, 100);

            if (n == 0)
            {
                fprintf(stderr, "No address found.\n");
                break;
            }
            else
            {
                for (int i = 0; i < n; i++)
                {
                    printf("\n-----Address record of %s-----\n", string);
                    printf("Name: %s\n", matches[i]->name);
                    printf("Surname: %s\n", matches[i]->surname);
                    printf("Email: %s\n", matches[i]->email);
                    printf("Phone number: %s\n", matches[i]->phone_number);
                    printf("\n");
                }
                break;
            }
        }

        default:
        {
            break;
        }
        }
    }

    if (stop_requested)
    {
        printf("\nShutting down...\n");
    }

    delete_address_book(&book);
    fclose(file);
    return 0;
}

static void get_home_path(char *path, size_t path_size, const char *filename)
{
    char *home_dir = getenv("HOME");

    if (home_dir == NULL)
    {
        fprintf(stderr, "HOME environment variable not set\n");
        exit(1);
    }

    int written = snprintf(path, path_size, "%s/%s", home_dir, filename);
    if (written < 0 || (size_t)written >= path_size)
    {
        fprintf(stderr, "Path too long for buffer.\n");
        exit(1);
    }
}

static void handle_shutdown(int sig)
{
    (void)sig;
    stop_requested = 1;
}
