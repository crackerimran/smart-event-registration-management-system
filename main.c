/*
    Smart Event Registration & Management System (SERMS)
    Group: WhiteRose
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


     //   Structure Declaration


struct Event
{
    int eventID;
    char eventName[50];
    char date[20];
    char time[20];
    char venue[50];
    char description[100];
};

struct Participant
{
    char name[50];
    char studentID[20];
    char department[30];
    char phone[20];
    char email[50];
    int eventID;
};


     //   Function Prototypes


// Main Menu 
void mainMenu();

// Admin 
void adminLogin();
void adminMenu();

// Student 
void studentMenu();

// Event Management
void addEvent();
void viewEvent();
void updateEvent();
void deleteEvent();
void searchEvent();
int getEventDetails(int eventID, struct Event *event);

// Participant Management 
void registerParticipant();
void viewMyRegistration();
void updateRegistration();
void cancelRegistration();
void viewParticipants();
void searchParticipant();
void deleteParticipant();

// Validation

int checkDuplicateStudentID(char studentID[], int eventID);
int checkEventExists(int eventID);

// File Handling 
void saveEvents();
void loadEvents();
void saveParticipants();
void loadParticipants();

// Utility
void clearInputBuffer();


           // Main Function


int main()
{
    mainMenu();

    return 0;
}


      //  Clear Input Buffer


void clearInputBuffer()
{
    int ch;

    while((ch = getchar()) != '\n' && ch != EOF)
    {
        /* Clear remaining input */
    }
}


          //  Main Menu


void mainMenu()
{
    int choice;

    do
    {
        printf("\n");
        printf("   SMART EVENT REGISTRATION & MANAGEMENT\n");
        printf("                  (SERMS)\n");

        printf("1. Admin Login\n");
        printf("2. Student Portal\n");
        printf("3. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        clearInputBuffer();

        switch(choice)
        {
            case 1:
                adminLogin();
                break;

            case 2:
                studentMenu();
                break;

            case 3:
                printf("\nThank you for using SERMS.\n");
                printf("Have a Good Day!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while(choice != 3);
}

      //  Admin Login


void adminLogin()
{
    char username[20];
    char password[20];

    int attempts = 3;

    while(attempts > 0)
    {
        printf("\n");
        printf("              ADMIN LOGIN\n");

        printf("Username: ");
        scanf("%19s", username);

        printf("Password: ");
        scanf("%19s", password);

        clearInputBuffer();

        if(strcmp(username, "serms") == 0 &&
           strcmp(password, "whiterose") == 0)
        {
            printf("\nLogin Successful!\n");

            adminMenu();

            return;
        }

        attempts--;

        printf("\nInvalid Username or Password!\n");

        if(attempts > 0)
        {
            printf("Attempts Remaining: %d\n", attempts);
        }
        else
        {
            printf("\nToo many failed attempts!\n");
            printf("Returning to Main Menu...\n");
        }
    }
}


           // Admin Menu


void adminMenu()
{
    int choice;

    do
    {
        printf("\n");
        printf("               ADMIN PANEL\n");
        printf("1. Add Event\n");
        printf("2. View Event\n");
        printf("3. Update Event\n");
        printf("4. Delete Event\n");
        printf("5. Search Event\n");
        printf("6. View Participant List\n");
        printf("7. Search Participant\n");
        printf("8. Delete Participant\n");
        printf("9. Logout\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        clearInputBuffer();

        switch(choice)
        {
            case 1:
                addEvent();
                break;

            case 2:
                viewEvent();
                break;

            case 3:
                updateEvent();
                break;

            case 4:
                deleteEvent();
                break;

            case 5:
                searchEvent();
                break;

            case 6:
                viewParticipants();
                break;

            case 7:
                searchParticipant();
                break;

            case 8:
                deleteParticipant();
                break;

            case 9:
                printf("\nLogging out...\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while(choice != 9);
}

           // Student Menu

void studentMenu()
{
    int choice;

    do
    {
        printf("\n");
        printf("             STUDENT PORTAL\n");

        printf("1. Register Event\n");
        printf("2. View My Registration\n");
        printf("3. Update Registration\n");
        printf("4. Cancel Registration\n");
        printf("5. Back to Main Menu\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        clearInputBuffer();

        switch(choice)
        {
            case 1:
                registerParticipant();
                break;

            case 2:
                viewMyRegistration();
                break;

            case 3:
                updateRegistration();
                break;

            case 4:
                cancelRegistration();
                break;

            case 5:
                printf("\nReturning to Main Menu...\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while(choice != 5);
}

        //Event Management

           // Add Event

void addEvent()
{
    struct Event event;
    FILE *fp;

    printf("\n");
    printf("              ADD EVENT\n");

    printf("Enter Event ID: ");
    scanf("%d", &event.eventID);

    clearInputBuffer();

    printf("Enter Event Name: ");
    fgets(event.eventName, sizeof(event.eventName), stdin);

    printf("Enter Event Date: ");
    fgets(event.date, sizeof(event.date), stdin);

    printf("Enter Event Time: ");
    fgets(event.time, sizeof(event.time), stdin);

    printf("Enter Venue: ");
    fgets(event.venue, sizeof(event.venue), stdin);

    printf("Enter Description: ");
    fgets(event.description, sizeof(event.description), stdin);

    // Remove newline characters 
    event.eventName[strcspn(event.eventName, "\n")] = '\0';
    event.date[strcspn(event.date, "\n")] = '\0';
    event.time[strcspn(event.time, "\n")] = '\0';
    event.venue[strcspn(event.venue, "\n")] = '\0';
    event.description[strcspn(event.description, "\n")] = '\0';

    // Open file in append binary mode 
    fp = fopen("events.dat", "ab");

    if(fp == NULL)
    {
        printf("\nError opening events.dat!\n");
        return;
    }

    // Write event to file  
    fwrite(&event, sizeof(struct Event), 1, fp);

    fclose(fp);

    printf("       Event Added Successfully!\n");
}

           // View Event

void viewEvent()
{
    struct Event event;
    FILE *fp;
    int found = 0;
    int count = 0;

    printf("\n");
    printf("              VIEW EVENTS\n");

    fp = fopen("events.dat", "rb");

    if(fp == NULL)
    {
        printf("\nError: Cannot open events.dat!\n");
        return;
    }

    printf("\nReading events...\n");

    while(fread(&event, sizeof(struct Event), 1, fp) == 1)
    {
        found = 1;
        count++;

        printf("Event #%d\n", count);

        printf("Event ID    : %d\n", event.eventID);
        printf("Event Name  : %s\n", event.eventName);
        printf("Date        : %s\n", event.date);
        printf("Time        : %s\n", event.time);
        printf("Venue       : %s\n", event.venue);
        printf("Description : %s\n", event.description);

    }

    fclose(fp);

    if(found == 0)
    {
        printf("\nNo events available.\n");
    }
    else
    {
        printf("\nTotal Events: %d\n", count);
    }

    printf("\nPress Enter to continue...");
    getchar();
}

          //  Update Event

void updateEvent()
{
    struct Event event;
    FILE *fp;
    int updateID;
    int found = 0;

    printf("\n");
    printf("              UPDATE EVENT\n");

    printf("Enter Event ID to update: ");
    scanf("%d", &updateID);

    fp = fopen("events.dat", "rb+");

    if(fp == NULL)
    {
        printf("\nError opening events.dat!\n");
        return;
    }

    while(fread(&event, sizeof(struct Event), 1, fp) == 1)
    {
        if(event.eventID == updateID)
        {
            found = 1;

            printf("\nEvent Found!\n");

            printf("\nCurrent Event Information:\n");
            printf("Event ID    : %d\n", event.eventID);
            printf("Event Name  : %s\n", event.eventName);
            printf("Date        : %s\n", event.date);
            printf("Time        : %s\n", event.time);
            printf("Venue       : %s\n", event.venue);
            printf("Description : %s\n", event.description);

            getchar();

            printf("\nEnter New Event Name: ");
            fgets(event.eventName, sizeof(event.eventName), stdin);

            printf("Enter New Event Date: ");
            fgets(event.date, sizeof(event.date), stdin);

            printf("Enter New Event Time: ");
            fgets(event.time, sizeof(event.time), stdin);

            printf("Enter New Venue: ");
            fgets(event.venue, sizeof(event.venue), stdin);

            printf("Enter New Description: ");
            fgets(event.description, sizeof(event.description), stdin);

            // Move file pointer back to current record 
            fseek(fp, -sizeof(struct Event), SEEK_CUR);

            // Write updated event
            fwrite(&event, sizeof(struct Event), 1, fp);

            printf("       Event Updated Successfully!\n");

            break;
        }
    }

    fclose(fp);

    if(found == 0)
    {
        printf("\nEvent with ID %d was not found.\n", updateID);
    }

    printf("\nPress Enter to continue...");
    getchar();
}

           // Delete Event

void deleteEvent()
{
    struct Event event;
    FILE *fp;
    FILE *temp;
    int deleteID;
    int found = 0;
    char confirm;

    printf("\n");
    printf("              DELETE EVENT\n");

    printf("Enter Event ID to delete: ");
    scanf("%d", &deleteID);

    fp = fopen("events.dat", "rb");

    if(fp == NULL)
    {
        printf("\nError opening events.dat!\n");
        return;
    }

    temp = fopen("temp.dat", "wb");

    if(temp == NULL)
    {
        printf("\nError creating temporary file!\n");
        fclose(fp);
        return;
    }

    while(fread(&event, sizeof(struct Event), 1, fp) == 1)
    {
        if(event.eventID == deleteID)
        {
            found = 1;

            printf("\nEvent Found:\n");
            printf("Event ID    : %d\n", event.eventID);
            printf("Event Name  : %s", event.eventName);
            printf("Date        : %s\n", event.date);
            printf("Time        : %s\n", event.time);
            printf("Venue       : %s\n", event.venue);
            printf("Description : %s\n", event.description);

            continue;
        }

        fwrite(&event, sizeof(struct Event), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if(found == 1)
    {
        printf("\nAre you sure you want to delete this event? (Y/N): ");
        scanf(" %c", &confirm);

        if(confirm != 'Y' && confirm != 'y')
        {
            remove("temp.dat");

            printf("\nEvent deletion cancelled.\n");

            printf("\nPress Enter to continue...");
            getchar();
            getchar();

            return;
        }

        remove("events.dat");

        if(rename("temp.dat", "events.dat") == 0)
        {
            printf("       Event Deleted Successfully!\n");
        }
        else
        {
            printf("\nError replacing event file!\n");
        }
    }
    else
    {
        remove("temp.dat");

        printf("\nEvent with ID %d was not found.\n", deleteID);
    }

    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

           // Search Event

void searchEvent()
{
    struct Event event;
    FILE *fp;
    int searchID;
    int found = 0;

    printf("\n");
    printf("              SEARCH EVENT\n");

    printf("Enter Event ID to search: ");
    scanf("%d", &searchID);

    fp = fopen("events.dat", "rb");

    if(fp == NULL)
    {
        printf("\nError opening events.dat!\n");
        return;
    }

    while(fread(&event, sizeof(struct Event), 1, fp) == 1)
    {
        if(event.eventID == searchID)
        {
            found = 1;

            printf("             EVENT FOUND\n");

            printf("Event ID    : %d\n", event.eventID);
            printf("Event Name  : %s\n", event.eventName);
            printf("Date        : %s\n", event.date);
            printf("Time        : %s\n", event.time);
            printf("Venue       : %s\n", event.venue);
            printf("Description : %s\n", event.description);


            break;
        }
    }

    fclose(fp);

    if(found == 0)
    {
        printf("\nEvent with ID %d was not found.\n", searchID);
    }

    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

     // Delete Participant

void deleteParticipant()
{
    struct Participant participants[1000];
    FILE *fp;

    char searchID[20];
    char confirm;

    int count = 0;
    int i;
    int found = 0;

    printf("\n");
    printf("           DELETE PARTICIPANT\n");

    printf("Enter Student ID to delete: ");
    scanf("%19s", searchID);

    // Open participant file 
    fp = fopen("participants.dat", "rb");

    if(fp == NULL)
    {
        printf("\nNo participant records found.\n");
        return;
    }

    // Load all participants
    while(count < 1000 &&
          fread(&participants[count],
                sizeof(struct Participant), 1, fp) == 1)
    {
        count++;
    }

    fclose(fp);

    // Search participant
    for(i = 0; i < count; i++)
    {
        if(strcmp(participants[i].studentID, searchID) == 0)
        {
            found = 1;

            printf("\nParticipant Found:\n");

            printf("Name        : %s\n",
                   participants[i].name);

            printf("Student ID  : %s\n",
                   participants[i].studentID);

            printf("Department  : %s\n",
                   participants[i].department);

            printf("Phone       : %s\n",
                   participants[i].phone);

            printf("Email       : %s\n",
                   participants[i].email);

            printf("Event ID    : %d\n",
                   participants[i].eventID);


            break;
        }
    }

    // Participant not found
    if(found == 0)
    {
        printf("\nNo participant found with Student ID: %s\n",
               searchID);

        printf("\nPress Enter to continue...");
        getchar();
        getchar();

        return;
    }

    // Confirmation
    printf("\nAre you sure you want to delete this participant? (Y/N): ");
    scanf(" %c", &confirm);

    if(confirm != 'Y' && confirm != 'y')
    {
        printf("\nParticipant deletion cancelled.\n");

        printf("\nPress Enter to continue...");
        getchar();
        getchar();

        return;
    }

    // Rewrite the file without selected participant
    fp = fopen("participants.dat", "wb");

    if(fp == NULL)
    {
        printf("\nError opening participants.dat!\n");
        return;
    }

    for(i = 0; i < count; i++)
    {
        if(strcmp(participants[i].studentID, searchID) != 0)
        {
            fwrite(&participants[i],
                   sizeof(struct Participant), 1, fp);
        }
    }

    fclose(fp);

    printf("    Participant Deleted Successfully!\n");

    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}


      //Participant Management

void registerParticipant()
{
    struct Participant participant;
    struct Event event;
    FILE *fp;
    char confirm;

    printf("\n");
    printf("          STUDENT EVENT REGISTRATION\n");

    printf("Enter Student Name: ");
    scanf(" %[^\n]", participant.name);

    printf("Enter Student ID: ");
    scanf("%19s", participant.studentID);

   printf("Enter Department: ");
   scanf(" %29[^\n]", participant.department);

    printf("Enter Phone Number: ");
    scanf("%19s", participant.phone);

    printf("Enter Email: ");
    scanf("%49s", participant.email);

    printf("Enter Event ID: ");
    scanf("%d", &participant.eventID);

// Check whether the event exists 
if(!checkEventExists(participant.eventID))
{
    printf("             EVENT NOT FOUND!\n");

    printf("Event ID %d does not exist.\n",
           participant.eventID);

    printf("Registration cancelled.\n");

    return;
}

// Check duplicate registration
if(checkDuplicateStudentID(
        participant.studentID,
        participant.eventID))
{
    printf("       DUPLICATE REGISTRATION!\n");

    printf("You are already registered for Event ID %d.\n",
           participant.eventID);

    printf("Registration cancelled.\n");

    return;
}

    fp = fopen("participants.dat", "ab");

    if(fp == NULL)
    {
        printf("\nError opening participants.dat!\n");
        return;
    }

    fwrite(&participant, sizeof(struct Participant), 1, fp);

    fclose(fp);

    printf("       Registration Successful!\n");
}

void viewMyRegistration()
{
    struct Participant participant;
    FILE *fp;
    char searchID[20];
    int found = 0;
    int count = 0;

    printf("\n");
    printf("          MY EVENT REGISTRATIONS\n");

    printf("Enter Student ID: ");
    scanf("%19s", searchID);

    fp = fopen("participants.dat", "rb");

    if(fp == NULL)
    {
        printf("\nNo registration records found.\n");
        printf("\nPress Enter to continue...");
        getchar();
        getchar();
        return;
    }

    while(fread(&participant, sizeof(struct Participant), 1, fp) == 1)
    {
        if(strcmp(participant.studentID, searchID) == 0)
        {
            found = 1;
            count++;

            printf("           REGISTRATION #%d\n", count);

            printf("Name        : %s\n", participant.name);
            printf("Student ID  : %s\n", participant.studentID);
            printf("Department  : %s\n", participant.department);
            printf("Phone       : %s\n", participant.phone);
            printf("Email       : %s\n", participant.email);
            printf("Event ID    : %d\n", participant.eventID);
        }
    }

    fclose(fp);


    if(found == 1)
    {
        printf("Total Registrations: %d\n", count);
    }
    else
    {
        printf("No registration found for Student ID: %s\n",
               searchID);
    }


    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

void updateRegistration()
{
    struct Participant participant;
    FILE *fp;
    char searchID[20];
    int found = 0;

    printf("\n");
    printf("          UPDATE REGISTRATION\n");

    printf("Enter Student ID: ");
    scanf("%19s", searchID);

    fp = fopen("participants.dat", "rb+");

    if(fp == NULL)
    {
        printf("\nError opening participants.dat!\n");
        return;
    }

    while(fread(&participant, sizeof(struct Participant), 1, fp) == 1)
    {
        if(strcmp(participant.studentID, searchID) == 0)
        {
            found = 1;

            printf("\nRegistration Found!\n");
            printf("Name        : %s\n", participant.name);
            printf("Student ID  : %s\n", participant.studentID);
            printf("Department  : %s\n", participant.department);
            printf("Phone       : %s\n", participant.phone);
            printf("Email       : %s\n", participant.email);
            printf("Event ID    : %d\n", participant.eventID);

            getchar();

            printf("\nEnter New Name: ");
            fgets(participant.name, sizeof(participant.name), stdin);
            participant.name[strcspn(participant.name, "\n")] = '\0';

            printf("Enter New Department: ");
            fgets(participant.department, sizeof(participant.department), stdin);
            participant.department[strcspn(participant.department, "\n")] = '\0';

            printf("Enter New Phone Number: ");
            fgets(participant.phone, sizeof(participant.phone), stdin);
            participant.phone[strcspn(participant.phone, "\n")] = '\0';

            printf("Enter New Email: ");
            fgets(participant.email, sizeof(participant.email), stdin);
            participant.email[strcspn(participant.email, "\n")] = '\0';

            printf("Enter New Event ID: ");
            scanf("%d", &participant.eventID);

            // Move back to the current record
            fseek(fp, -sizeof(struct Participant), SEEK_CUR);

            // Write updated registration
            fwrite(&participant, sizeof(struct Participant), 1, fp);

            printf("   Registration Updated Successfully!\n");

            break;
        }
    }

    fclose(fp);

    if(found == 0)
    {
        printf("\nNo registration found for Student ID: %s\n",
               searchID);
    }

    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

void cancelRegistration()
{
    struct Participant participants[1000];
    FILE *fp;
    int count = 0;
    int i;
    int found = 0;
    char searchID[20];
    char confirm;

    printf("\n");
    printf("          CANCEL REGISTRATION\n");

    printf("Enter Student ID: ");
    scanf("%19s", searchID);

    fp = fopen("participants.dat", "rb");

    if(fp == NULL)
    {
        printf("\nNo registration records found.\n");
        return;
    }

    // Load all participants
    while(count < 1000 &&
          fread(&participants[count],
                sizeof(struct Participant), 1, fp) == 1)
    {
        count++;
    }

    fclose(fp);

    // Search for registration
    for(i = 0; i < count; i++)
    {
        if(strcmp(participants[i].studentID, searchID) == 0)
        {
            found = 1;

            printf("\nRegistration Found:\n");
            printf("Name        : %s\n", participants[i].name);
            printf("Student ID  : %s\n", participants[i].studentID);
            printf("Department  : %s\n", participants[i].department);
            printf("Phone       : %s\n", participants[i].phone);
            printf("Email       : %s\n", participants[i].email);
            printf("Event ID    : %d\n", participants[i].eventID);

            break;
        }
    }

    if(found == 0)
    {
        printf("\nNo registration found for Student ID: %s\n",
               searchID);

        printf("\nPress Enter to continue...");
        getchar();
        getchar();

        return;
    }

    // Confirmation
    printf("\nAre you sure you want to cancel this registration? (Y/N): ");
    scanf(" %c", &confirm);

    if(confirm != 'Y' && confirm != 'y')
    {
        printf("\nRegistration cancellation aborted.");

        printf("\n\nPress Enter to continue...");
        getchar();
        getchar();

        return;
    }

    // Rewrite the file
    fp = fopen("participants.dat", "wb");

    if(fp == NULL)
    {
        printf("\nError opening participants.dat for writing!\n");
        return;
    }

    for(i = 0; i < count; i++)
    {
        if(strcmp(participants[i].studentID, searchID) != 0)
        {
            fwrite(&participants[i],
                   sizeof(struct Participant), 1, fp);
        }
    }

    fclose(fp);

    printf("   Registration Cancelled Successfully!\n");

    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

// participant list

void viewParticipants()
{
    struct Participant participant;
    FILE *fp;
    int count = 0;

    printf("\n");
    printf("          PARTICIPANT LIST\n");

    fp = fopen("participants.dat", "rb");

    if(fp == NULL)
    {
        printf("\nNo participant records found.\n");
        return;
    }

    while(fread(&participant, sizeof(struct Participant), 1, fp) == 1)
    {
        count++;

        printf("Participant #%d\n", count);

        printf("Name        : %s\n", participant.name);
        printf("Student ID  : %s\n", participant.studentID);
        printf("Department  : %s\n", participant.department);
        printf("Phone       : %s\n", participant.phone);
        printf("Email       : %s\n", participant.email);
        printf("Event ID    : %d\n", participant.eventID);
    }

    fclose(fp);


    if(count == 0)
    {
        printf("No participants registered.\n");
    }
    else
    {
        printf("Total Participants: %d\n", count);
    }


    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

void searchParticipant()
{
    struct Participant participant;
    FILE *fp;
    char searchID[20];
    int found = 0;

    printf("\n");
    printf("          SEARCH PARTICIPANT\n");

    printf("Enter Student ID: ");
    scanf("%19s", searchID);

    fp = fopen("participants.dat", "rb");

    if(fp == NULL)
    {
        printf("\nNo participant records found.\n");
        return;
    }

    while(fread(&participant, sizeof(struct Participant), 1, fp) == 1)
    {
        if(strcmp(participant.studentID, searchID) == 0)
        {
            found = 1;

            printf("        PARTICIPANT FOUND\n");

            printf("Name        : %s\n", participant.name);
            printf("Student ID  : %s\n", participant.studentID);
            printf("Department  : %s\n", participant.department);
            printf("Phone       : %s\n", participant.phone);
            printf("Email       : %s\n", participant.email);
            printf("Event ID    : %d\n", participant.eventID);


            break;
        }
    }

    fclose(fp);

    if(found == 0)
    {
        printf("\nNo participant found with Student ID: %s\n",
               searchID);
    }

    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

            //Validation

int checkDuplicateStudentID(char studentID[], int eventID)
{
    struct Participant participant;
    FILE *fp;

    fp = fopen("participants.dat", "rb");

    if(fp == NULL)
    {
        return 0;
    }

    while(fread(&participant, sizeof(struct Participant), 1, fp) == 1)
    {
        if(strcmp(participant.studentID, studentID) == 0 &&
           participant.eventID == eventID)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    return 0;
}

int checkEventExists(int eventID)
{
    struct Event event;
    FILE *fp;

    fp = fopen("events.dat", "rb");

    if(fp == NULL)
    {
        return 0;
    }

    while(fread(&event, sizeof(struct Event), 1, fp) == 1)
    {
        if(event.eventID == eventID)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    return 0;
}


int getEventDetails(int eventID, struct Event *event)
{
    FILE *fp;

    fp = fopen("events.dat", "rb");

    if(fp == NULL)
    {
        return 0;
    }

    while(fread(event, sizeof(struct Event), 1, fp) == 1)
    {
        if(event->eventID == eventID)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    return 0;
}
           // File Handling

void saveEvents()
{
    printf("\n[Save Events Module - Coming Soon]\n");
}

void loadEvents()
{
    printf("\n[Load Events Module - Coming Soon]\n");
}

void saveParticipants()
{
    printf("\n[Save Participants Module - Coming Soon]\n");
}

void loadParticipants()
{
    printf("\n[Load Participants Module - Coming Soon]\n");
}