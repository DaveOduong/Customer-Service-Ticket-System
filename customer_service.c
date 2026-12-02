
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define FILE_NAME "tickets.txt"

int getNumber(const char *prompt) {
    char input[50], extra;
    int number;

    printf("%s", prompt);
    if (fgets(input, sizeof(input), stdin) == NULL)
        return -1;

    if (sscanf(input, " %d %c", &number, &extra) != 1)
        return -1;

    return number;
}

void getText(const char *prompt, char text[], int size) {
    printf("%s", prompt);

    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    }
}

int nextTicketNumber() {
    FILE *fp = fopen(FILE_NAME, "r");
    char line[300];
    int number, highest = 0;
    char category;

    if (fp == NULL)
        return 1;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "Ticket ID: %c-%d-",
                   &category, &number) == 2) {
            if (number > highest)
                highest = number;
        }
    }

    fclose(fp);
    return highest + 1;
}

void createTicket(int language) {
    char category, issue[200], choice[20];
    char date[20];
    int ticketNumber;
    FILE *fp;

    if (language == 1) {
        printf("\n--- VITENGO VYA HUDUMA ---\n");
        printf("A. Malipo na Miamala\n");
        printf("B. Marejesho ya Pesa\n");
        printf("C. Matatizo ya Kiufundi\n");
        printf("D. Maswali Mengineyo\n");
        printf("Chagua (A-D): ");
    } else {
        printf("\n--- SUPPORT CATEGORIES ---\n");
        printf("A. Payments and Transactions\n");
        printf("B. Refunds\n");
        printf("C. Technical Issues\n");
        printf("D. Other Inquiries\n");
        printf("Select (A-D): ");
    }

    if (fgets(choice, sizeof(choice), stdin) == NULL)
        return;

    category = toupper(choice[0]);

    if (category < 'A' || category > 'D') {
        printf(language == 1 ?
               "Kitengo si sahihi!\n" :
               "Invalid category!\n");
        return;
    }

    getText(language == 1 ?
            "Elezea tatizo lako: " :
            "Describe your issue: ", issue, sizeof(issue));

    if (strlen(issue) == 0) {
        printf(language == 1 ?
               "Maelezo yanahitajika!\n" :
               "Issue description is required!\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *currentDate = localtime(&now);
    strftime(date, sizeof(date), "%d/%m/%y", currentDate);

    ticketNumber = nextTicketNumber();

    fp = fopen(FILE_NAME, "a");

    if (fp == NULL) {
        printf("Error opening ticket file!\n");
        return;
    }

    fprintf(fp, "Ticket ID: %c-%04d-%s | Issue: %s\n",
            category, ticketNumber, date, issue);

    fclose(fp);

    printf(language == 1 ?
           "Tiketi imetengenezwa! ID: %c-%04d-%s\n" :
           "Ticket created successfully! ID: %c-%04d-%s\n",
           category, ticketNumber, date);
}

void rateService(int language) {
    int rating = getNumber(language == 1 ?
                           "Weka alama (1-5): " :
                           "Enter rating (1-5): ");

    if (rating >= 1 && rating <= 5) {
        printf(language == 1 ?
               "Asante kwa maoni yako!\n" :
               "Thank you for your feedback!\n");
    } else {
        printf(language == 1 ?
               "Alama si sahihi!\n" :
               "Invalid rating!\n");
    }
}

void viewFAQs(int language) {
    if (language == 1) {
        printf("\n--- MASWALI YA KAWAIDA ---\n");
        printf("1. Marejesho huchukua siku 7 za kazi.\n");
        printf("2. Hakikisha mtandao wako uko sawa kabla ya kulipa.\n");
        printf("3. Wasilisha tiketi kwa matatizo ya kiufundi.\n");
    } else {
        printf("\n--- FREQUENTLY ASKED QUESTIONS ---\n");
        printf("1. Refunds take 7 business days.\n");
        printf("2. Ensure your network is stable before payment.\n");
        printf("3. Submit a ticket for technical problems.\n");
    }
}

void adminAccess(int language) {
    char user[20], pass[20];
    char line[300];
    FILE *fp;

    getText(language == 1 ? "Jina la mtumiaji: " :
                            "Username: ", user, sizeof(user));

    getText(language == 1 ? "Nenosiri: " :
                            "Password: ", pass, sizeof(pass));

    if (strcmp(user, "admin") == 0 &&
        strcmp(pass, "1234") == 0) {

        printf(language == 1 ?
               "\n--- TIKETI ZILIZOHIFADHIWA ---\n" :
               "\n--- STORED SUPPORT TICKETS ---\n");

        fp = fopen(FILE_NAME, "r");

        if (fp == NULL) {
            printf(language == 1 ?
                   "Hakuna tiketi zilizopatikana.\n" :
                   "No tickets found.\n");
            return;
        }

        while (fgets(line, sizeof(line), fp))
            printf("%s", line);

        fclose(fp);

    } else {
        printf(language == 1 ?
               "Ufikiaji umekataliwa!\n" :
               "Access denied!\n");
    }
}

int main() {
    int mainChoice, language = 0, subChoice;

    // LANGUAGE SELECTION
    while (language != 1 && language != 2) {
        language = getNumber(
            "Chagua lugha: 1. Kiswahili | 2. English: ");

        if (language != 1 && language != 2)
            printf("Invalid selection! Try again.\n");
    }

    // MAIN MENU
    while (1) {
        if (language == 1) {
            printf("\n--- MFUMO WA TIKETI ZA HUDUMA ---\n");
            printf("1. Fungua Tiketi ya Msaada\n");
            printf("2. Tupe Ukadiriaji\n");
            printf("3. Mipangilio ya Lugha\n");
            printf("4. Maswali ya Kawaida\n");
            printf("5. Ufikiaji wa Admin\n");
            printf("9. Toka\n");
        } else {
            printf("\n--- CUSTOMER SERVICE TICKET SYSTEM ---\n");
            printf("1. Create Support Ticket\n");
            printf("2. Rate Our Service\n");
            printf("3. Language Settings\n");
            printf("4. FAQs\n");
            printf("5. Administrator Access\n");
            printf("9. Exit\n");
        }

        mainChoice = getNumber(
            language == 1 ? "Chagua: " : "Enter choice: ");

        switch (mainChoice) {

            case 1:
                createTicket(language);
                break;

            case 2:
                rateService(language);
                break;

            case 3:
                subChoice = getNumber(
                    "1. Kiswahili\n2. English\nSelect: ");

                if (subChoice == 1 || subChoice == 2)
                    language = subChoice;
                else
                    printf("Invalid language selection!\n");
                break;

            case 4:
                viewFAQs(language);
                break;

            case 5:
                adminAccess(language);
                break;

            case 9:
                printf(language == 1 ?
                       "Asante kwa kutumia mfumo!\n" :
                       "Thank you for using CSTS!\n");
                return 0;

            default:
                printf(language == 1 ?
                       "Chaguo si sahihi!\n" :
                       "Invalid choice! Try again.\n");
        }
    }

    return 0;
}
