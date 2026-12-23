
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define USER_FILE "users.dat"
#define COMPLAINT_FILE "complaints.dat"
#define SCHEDULE_FILE "schedules.dat"

typedef struct {
    int id;
    char name[50];
    char phone[20];
    char address[100];
    char username[30];
    char password[30];
} User;

typedef struct {
    int id;
    int userId;
    char category[40];
    char location[100];
    char description[200];
    char date[20];
    char status[30];
} Complaint;

typedef struct {
    int id;
    char area[60];
    char date[20];
    char time[20];
    char vehicle[40];
} Schedule;

/* Function declarations */
void mainMenu(void);
void citizenMenu(int userId);
void adminMenu(void);
void registerUser(void);
int loginUser(void);
void adminLogin(void);
void addComplaint(int userId);
void viewMyComplaints(int userId);
void trackComplaint(void);
void viewAllComplaints(void);
void updateComplaint(void);
void addSchedule(void);
void viewSchedules(void);
void viewUsers(void);
void generateReport(void);
int getNextId(const char *filename, int type);
void readLine(const char *message, char *buffer, int size);
int readNumber(const char *message);
void getDate(char *buffer);
void clearInput(void);

/* Input functions */

void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void readLine(const char *message, char *buffer, int size) {
    printf("%s", message);

    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int readNumber(const char *message) {
    char input[30];
    char extra;
    int number;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL)
            return 0;

        if (sscanf(input, "%d %c", &number, &extra) == 1)
            return number;

        printf("Invalid input! Enter a number.\n");
    }
}

void getDate(char *buffer) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    if (t != NULL)
        strftime(buffer, 20, "%d-%m-%Y", t);
    else
        strcpy(buffer, "Unknown");
}

/* Generate unique IDs */

int getNextId(const char *filename, int type) {
    int maxId = 0;

    if (type == 1) {
        User u;
        FILE *fp = fopen(filename, "rb");

        if (fp != NULL) {
            while (fread(&u, sizeof(User), 1, fp) == 1) {
                if (u.id > maxId)
                    maxId = u.id;
            }
            fclose(fp);
        }
    }
    else if (type == 2) {
        Complaint c;
        FILE *fp = fopen(filename, "rb");

        if (fp != NULL) {
            while (fread(&c, sizeof(Complaint), 1, fp) == 1) {
                if (c.id > maxId)
                    maxId = c.id;
            }
            fclose(fp);
        }
    }
    else {
        Schedule s;
        FILE *fp = fopen(filename, "rb");

        if (fp != NULL) {
            while (fread(&s, sizeof(Schedule), 1, fp) == 1) {
                if (s.id > maxId)
                    maxId = s.id;
            }
            fclose(fp);
        }
    }

    return maxId + 1;
}

/* Citizen registration */

void registerUser(void) {
    User u, temp;
    FILE *fp;

    printf("\n========== CITIZEN REGISTRATION ==========\n");

    u.id = getNextId(USER_FILE, 1);

    readLine("Enter full name: ", u.name, sizeof(u.name));
    readLine("Enter phone number: ", u.phone, sizeof(u.phone));
    readLine("Enter address: ", u.address, sizeof(u.address));

    readLine("Create username: ", u.username, sizeof(u.username));

    fp = fopen(USER_FILE, "rb");

    if (fp != NULL) {
        while (fread(&temp, sizeof(User), 1, fp) == 1) {
            if (strcmp(temp.username, u.username) == 0) {
                printf("\nUsername already exists!\n");
                fclose(fp);
                return;
            }
        }
        fclose(fp);
    }

    readLine("Create password: ", u.password, sizeof(u.password));

    fp = fopen(USER_FILE, "ab");

    if (fp == NULL) {
        printf("Unable to save registration!\n");
        return;
    }

    fwrite(&u, sizeof(User), 1, fp);
    fclose(fp);

    printf("\nRegistration successful!\n");
    printf("Your Citizen ID: %d\n", u.id);
}

/* Citizen login */

int loginUser(void) {
    User u;
    char username[30], password[30];

    printf("\n========== CITIZEN LOGIN ==========\n");

    readLine("Username: ", username, sizeof(username));
    readLine("Password: ", password, sizeof(password));

    FILE *fp = fopen(USER_FILE, "rb");

    if (fp == NULL) {
        printf("No registered citizens found.\n");
        return -1;
    }

    while (fread(&u, sizeof(User), 1, fp) == 1) {
        if (strcmp(u.username, username) == 0 &&
            strcmp(u.password, password) == 0) {

            printf("\nLogin successful! Welcome, %s.\n", u.name);
            fclose(fp);
            return u.id;
        }
    }

    fclose(fp);
    printf("\nInvalid username or password!\n");
    return -1;
}

/* Register complaint */

void addComplaint(int userId) {
    Complaint c;
    FILE *fp;

    printf("\n========== REGISTER COMPLAINT ==========\n");

    c.id = getNextId(COMPLAINT_FILE, 2);
    c.userId = userId;

    printf("\nComplaint Categories:\n");
    printf("1. Garbage Not Collected\n");
    printf("2. Overflowing Dustbin\n");
    printf("3. Illegal Waste Dumping\n");
    printf("4. Drainage Waste\n");
    printf("5. Other\n");

    int choice = readNumber("Select category: ");

    switch (choice) {
        case 1:
            strcpy(c.category, "Garbage Not Collected");
            break;
        case 2:
            strcpy(c.category, "Overflowing Dustbin");
            break;
        case 3:
            strcpy(c.category, "Illegal Waste Dumping");
            break;
        case 4:
            strcpy(c.category, "Drainage Waste");
            break;
        case 5:
            strcpy(c.category, "Other");
            break;
        default:
            printf("Invalid category!\n");
            return;
    }

    readLine("Enter complaint location: ",
             c.location, sizeof(c.location));

    readLine("Enter complaint description: ",
             c.description, sizeof(c.description));

    getDate(c.date);

    strcpy(c.status, "Pending");

    fp = fopen(COMPLAINT_FILE, "ab");

    if (fp == NULL) {
        printf("Error saving complaint!\n");
        return;
    }

    fwrite(&c, sizeof(Complaint), 1, fp);
    fclose(fp);

    printf("\nComplaint registered successfully!\n");
    printf("Your Complaint ID: %d\n", c.id);
    printf("Current Status: Pending\n");
}

/* View citizen complaints */

void viewMyComplaints(int userId) {
    Complaint c;
    int found = 0;

    FILE *fp = fopen(COMPLAINT_FILE, "rb");

    printf("\n========== MY COMPLAINTS ==========\n");

    if (fp == NULL) {
        printf("No complaints available.\n");
        return;
    }

    while (fread(&c, sizeof(Complaint), 1, fp) == 1) {
        if (c.userId == userId) {
            found = 1;

            printf("\nComplaint ID: %d\n", c.id);
            printf("Category: %s\n", c.category);
            printf("Location: %s\n", c.location);
            printf("Description: %s\n", c.description);
            printf("Date: %s\n", c.date);
            printf("Status: %s\n", c.status);
            printf("----------------------------------\n");
        }
    }

    fclose(fp);

    if (!found)
        printf("You have not registered any complaints.\n");
}

/* Track complaint */

void trackComplaint(void) {
    Complaint c;
    int id, found = 0;

    printf("\n========== TRACK COMPLAINT ==========\n");

    id = readNumber("Enter Complaint ID: ");

    FILE *fp = fopen(COMPLAINT_FILE, "rb");

    if (fp == NULL) {
        printf("No complaint records found.\n");
        return;
    }

    while (fread(&c, sizeof(Complaint), 1, fp) == 1) {
        if (c.id == id) {
            found = 1;

            printf("\nComplaint Details\n");
            printf("ID: %d\n", c.id);
            printf("Category: %s\n", c.category);
            printf("Location: %s\n", c.location);
            printf("Date: %s\n", c.date);
            printf("Status: %s\n", c.status);
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("\nComplaint not found!\n");
}

/* View all complaints - Admin */

void viewAllComplaints(void) {
    Complaint c;
    int found = 0;

    FILE *fp = fopen(COMPLAINT_FILE, "rb");

    printf("\n========== ALL COMPLAINTS ==========\n");

    if (fp == NULL) {
        printf("No complaints found.\n");
        return;
    }

    while (fread(&c, sizeof(Complaint), 1, fp) == 1) {
        found = 1;

        printf("\nID: %d | Citizen ID: %d\n", c.id, c.userId);
        printf("Category: %s\n", c.category);
        printf("Location: %s\n", c.location);
        printf("Description: %s\n", c.description);
        printf("Date: %s\n", c.date);
        printf("Status: %s\n", c.status);
        printf("----------------------------------\n");
    }

    fclose(fp);

    if (!found)
        printf("No complaints registered yet.\n");
}

/* Update complaint status - Admin */

void updateComplaint(void) {
    Complaint c;
    int id, found = 0;

    printf("\n========== UPDATE COMPLAINT ==========\n");

    id = readNumber("Enter Complaint ID: ");

    FILE *fp = fopen(COMPLAINT_FILE, "rb+");

    if (fp == NULL) {
        printf("Complaint file not found!\n");
        return;
    }

    while (fread(&c, sizeof(Complaint), 1, fp) == 1) {
        if (c.id == id) {
            found = 1;

            printf("\n1. Pending\n");
            printf("2. In Progress\n");
            printf("3. Resolved\n");
            printf("4. Rejected\n");

            int choice = readNumber("Select new status: ");

            switch (choice) {
                case 1:
                    strcpy(c.status, "Pending");
                    break;
                case 2:
                    strcpy(c.status, "In Progress");
                    break;
                case 3:
                    strcpy(c.status, "Resolved");
                    break;
                case 4:
                    strcpy(c.status, "Rejected");
                    break;
                default:
                    printf("Invalid choice!\n");
                    fclose(fp);
                    return;
            }

            fseek(fp, -(long)sizeof(Complaint), SEEK_CUR);
            fwrite(&c, sizeof(Complaint), 1, fp);

            printf("\nComplaint status updated successfully!\n");
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Complaint ID not found!\n");
}

/* Add waste collection schedule */

void addSchedule(void) {
    Schedule s;

    printf("\n========== ADD COLLECTION SCHEDULE ==========\n");

    s.id = getNextId(SCHEDULE_FILE, 3);

    readLine("Enter area name: ", s.area, sizeof(s.area));
    readLine("Enter collection date (DD-MM-YYYY): ",
             s.date, sizeof(s.date));
    readLine("Enter collection time: ",
             s.time, sizeof(s.time));
    readLine("Enter vehicle number: ",
             s.vehicle, sizeof(s.vehicle));

    FILE *fp = fopen(SCHEDULE_FILE, "ab");

    if (fp == NULL) {
        printf("Unable to save schedule!\n");
        return;
    }

    fwrite(&s, sizeof(Schedule), 1, fp);
    fclose(fp);

    printf("\nCollection schedule added successfully!\n");
    printf("Schedule ID: %d\n", s.id);
}

/* View collection schedules */

void viewSchedules(void) {
    Schedule s;
    int found = 0;

    FILE *fp = fopen(SCHEDULE_FILE, "rb");

    printf("\n========== WASTE COLLECTION SCHEDULE ==========\n");

    if (fp == NULL) {
        printf("No collection schedules available.\n");
        return;
    }

    while (fread(&s, sizeof(Schedule), 1, fp) == 1) {
        found = 1;

        printf("\nSchedule ID: %d\n", s.id);
        printf("Area: %s\n", s.area);
        printf("Date: %s\n", s.date);
        printf("Time: %s\n", s.time);
        printf("Vehicle: %s\n", s.vehicle);
        printf("----------------------------------\n");
    }

    fclose(fp);

    if (!found)
        printf("No schedules available.\n");
}

/* View registered citizens */

void viewUsers(void) {
    User u;
    int found = 0;

    FILE *fp = fopen(USER_FILE, "rb");

    printf("\n========== REGISTERED CITIZENS ==========\n");

    if (fp == NULL) {
        printf("No citizen records found.\n");
        return;
    }

    while (fread(&u, sizeof(User), 1, fp) == 1) {
        found = 1;

        printf("\nCitizen ID: %d\n", u.id);
        printf("Name: %s\n", u.name);
        printf("Phone: %s\n", u.phone);
        printf("Address: %s\n", u.address);
        printf("Username: %s\n", u.username);
        printf("----------------------------------\n");
    }

    fclose(fp);

    if (!found)
        printf("No registered citizens.\n");
}

/* Generate complaint report */

void generateReport(void) {
    Complaint c;
    int total = 0, pending = 0;
    int progress = 0, resolved = 0, rejected = 0;

    FILE *fp = fopen(COMPLAINT_FILE, "rb");

    printf("\n========== MUNICIPAL COMPLAINT REPORT ==========\n");

    if (fp == NULL) {
        printf("No records available.\n");
        return;
    }

    while (fread(&c, sizeof(Complaint), 1, fp) == 1) {
        total++;

        if (strcmp(c.status, "Pending") == 0)
            pending++;
        else if (strcmp(c.status, "In Progress") == 0)
            progress++;
        else if (strcmp(c.status, "Resolved") == 0)
            resolved++;
        else if (strcmp(c.status, "Rejected") == 0)
            rejected++;
    }

    fclose(fp);

    printf("\nTotal Complaints : %d\n", total);
    printf("Pending          : %d\n", pending);
    printf("In Progress      : %d\n", progress);
    printf("Resolved         : %d\n", resolved);
    printf("Rejected         : %d\n", rejected);

    printf("\n===============================================\n");
}

/* Admin login */

void adminLogin(void) {
    char username[30], password[30];

    printf("\n========== ADMIN LOGIN ==========\n");

    readLine("Admin username: ", username, sizeof(username));
    readLine("Admin password: ", password, sizeof(password));

    if (strcmp(username, "admin") == 0 &&
        strcmp(password, "admin123") == 0) {

        printf("\nAdmin login successful!\n");
        adminMenu();
    }
    else {
        printf("\nInvalid admin credentials!\n");
    }
}

/* Citizen dashboard */

void citizenMenu(int userId) {
    int choice;

    do {
        printf("\n");
        printf("========================================\n");
        printf("       CITIZEN DASHBOARD\n");
        printf("========================================\n");
        printf("1. Register New Complaint\n");
        printf("2. View My Complaints\n");
        printf("3. Track Complaint Status\n");
        printf("4. View Collection Schedule\n");
        printf("5. Logout\n");
        printf("========================================\n");

        choice = readNumber("Enter your choice: ");

        switch (choice) {
            case 1:
                addComplaint(userId);
                break;

            case 2:
                viewMyComplaints(userId);
                break;

            case 3:
                trackComplaint();
                break;

            case 4:
                viewSchedules();
                break;

            case 5:
                printf("\nLogged out successfully!\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 5);
}

/* Admin dashboard */

void adminMenu(void) {
    int choice;

    do {
        printf("\n");
        printf("========================================\n");
        printf("         ADMIN DASHBOARD\n");
        printf("========================================\n");
        printf("1. View All Complaints\n");
        printf("2. Update Complaint Status\n");
        printf("3. Add Waste Collection Schedule\n");
        printf("4. View Collection Schedules\n");
        printf("5. View Registered Citizens\n");
        printf("6. Generate Complaint Report\n");
        printf("7. Logout\n");
        printf("========================================\n");

        choice = readNumber("Enter your choice: ");

        switch (choice) {
            case 1:
                viewAllComplaints();
                break;

            case 2:
                updateComplaint();
                break;

            case 3:
                addSchedule();
                break;

            case 4:
                viewSchedules();
                break;

            case 5:
                viewUsers();
                break;

            case 6:
                generateReport();
                break;

            case 7:
                printf("\nAdmin logged out successfully!\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 7);
}

/* Main menu */

void mainMenu(void) {
    int choice, userId;

    do {
        printf("\n");
        printf("================================================\n");
        printf("     WASTE COLLECTION AND MUNICIPAL\n");
        printf("          COMPLAINT MANAGEMENT SYSTEM\n");
        printf("================================================\n");
        printf("1. Citizen Registration\n");
        printf("2. Citizen Login\n");
        printf("3. Admin Login\n");
        printf("4. Track Complaint\n");
        printf("5. Exit\n");
        printf("================================================\n");

        choice = readNumber("Enter your choice: ");

        switch (choice) {
            case 1:
                registerUser();
                break;

            case 2:
                userId = loginUser();

                if (userId != -1)
                    citizenMenu(userId);

                break;

            case 3:
                adminLogin();
                break;

            case 4:
                trackComplaint();
                break;

            case 5:
                printf("\nThank you for using the system!\n");
                printf("Keep your city clean and green!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 5);
}

/* Main function */

int main(void) {
    mainMenu();
    return 0;
}

