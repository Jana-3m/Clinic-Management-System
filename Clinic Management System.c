#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct admin {
    char password[20];
    char name[30];
    struct admin* next;
} admin;

typedef struct user {
    char name[30];
    int age;
    char userName[20];
    char gender;
    int reservations[5]; 
    struct user* next;
} user;
//main functions
void choiceMenu();
void loadFromFile(user** head);
void saveToFile(user* head);
//==========================================================
// admin functions
admin* initialise_admin();  //done
void adminLogin(admin* head, user** uhead); //done
void adminMenu(user** head);    //done
void addPatient(user** head);   //done
void editPatient(user** head);  //done
void makeAppointment(user** head);  //done
void cancelReservation(user** head); //done
void viewUsers(user** head);    //done
//==========================================================
// user functions
user* initialise_users(user** uhead);   //done
user* find_user(user* head, char* username);    //done
void userMenu();    //done
void viewRec(user* currentUser);    //done
void viewReservations(user* currentUser);   //done
//==========================================================



int slotTaken[5] = {0, 0, 0, 0, 0}; 
user* uhead = NULL; 

char* slots[5] = {"2:00-2:30pm", "2:30-3:00pm", "3:00-3:30pm", "4:00-4:30pm", "4:30-5:00pm"};

void loadFromFile(user** head) {
    FILE* file = fopen("users.txt", "r");
    if (!file) {
        printf("No existing user data found.\n");
        return;
    }

    user* tail = NULL;
    while (1) {
        user* newUser = (user*)malloc(sizeof(user));
        if (!newUser) {
            printf("Memory allocation failed!\n");
            fclose(file);
            return;
        }

        int result = fscanf(file, "%s %d %s %c %d %d %d %d %d",
                            newUser->name,
                            &newUser->age,
                            newUser->userName,
                            &newUser->gender,
                            &newUser->reservations[0],
                            &newUser->reservations[1],
                            &newUser->reservations[2],
                            &newUser->reservations[3],
                            &newUser->reservations[4]);

        if (result == EOF) {
            free(newUser);
            break; 
        }

        newUser->next = NULL;

        for (int i = 0; i < 5; i++) {
            if (newUser->reservations[i] == 1) {
                slotTaken[i] = 1;
            }
        }

        if (*head == NULL) {
            *head = newUser;
            tail = newUser;
        } else {
            tail->next = newUser;
            tail = newUser;
        }
    }

    fclose(file);
    printf("Retrieving User Data...\n");
    printf("User Data loaded successfully!\n");
}

void saveToFile(user* head) {
    FILE* file = fopen("users.txt", "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }

    user* ptr = head;
    while (ptr != NULL) {
        fprintf(file, "%s %d %s %c %d %d %d %d %d\n",
                ptr->name,
                ptr->age,
                ptr->userName,
                ptr->gender,
                ptr->reservations[0],
                ptr->reservations[1],
                ptr->reservations[2],
                ptr->reservations[3],
                ptr->reservations[4]);
        ptr = ptr->next;
    }

    fclose(file);
    printf("Data saved successfully!\n");
}


void choiceMenu() {
    int choice;
    printf("================== Welcome To The Clinic Management System ==================\n");
    do{
    printf("1. Admin Mode \n2. User Mode\n3. Exit\n");
    scanf("%d", &choice);
    while (getchar() != '\n'); 
    uhead = initialise_users(&uhead);
    if (choice == 1) {
        adminLogin(initialise_admin(), &uhead);
    }
    else if (choice==2)
    {
        userMenu();
    }
    else if(choice ==3)
    {saveToFile(uhead);
    exit(0);}
    else printf("Invalid choice! Please Try Again\n");
    }while (choice!=3);
    printf("==============================================================================\n");
}

user* initialise_users(user** head) {
    return *head;  
}

user* find_user(user* head, char* username) {
    user* ptr = head;
    while (ptr != NULL) {
        if (strcmp(ptr->userName, username) == 0)
            return ptr;
        ptr = ptr->next;
    }
    return NULL;
}

admin* initialise_admin() {
    admin* head = (admin*)malloc(sizeof(admin));
    strcpy(head->password, "1234");
    strcpy(head->name, "primary admin");
    head->next = NULL;
    return head;
}

void adminLogin(admin* head, user** uhead) {
    char pw[20];
    int trials=0;
    while (trials<3) {
        printf("Password: ");
        fgets(pw, sizeof(pw), stdin);
        pw[strcspn(pw, "\n")] = '\0';

        admin* ptr = head;
        while (ptr != NULL) {
            if (strcmp(ptr->password, pw) == 0) {
                adminMenu(uhead);
                return;
            }
            ptr = ptr->next;
        }
        printf("Wrong password! Try again.\n");
        trials++;
        if (trials==3)
        {
            return;
        }
        
    }
}

void viewUsers(user** head)
{
    int flag=0;
    user* target = *head;
    if (target == NULL) {
        printf("No Users.\n");
        return;
    }

    while(target != NULL) {
        printf("================================ Patient Record ================================\n");
        printf("Username: %s\n", target->userName);
        printf("Name: %s\n", target->name);
        printf("Age: %d\n", target->age);
        printf("Gender: %c\n", target->gender);
        printf("Reservations:\n");
        for (int i = 0; i < 5; i++) {
            if (!(target->reservations[i] == -1))
                {printf("  %s: Reserved\n", slots[i]);
                flag=1;}
        }
        if (flag==0)
        {
            printf("No Reservations\n");
            printf("\n");
        }
        target = target->next;
    }
}

void adminMenu(user** head) {
    int choice;
        
    do {
        printf("================================= Admin Menu =================================\n");
        printf("1. View All Pateints \n2. Add Patient \n3. Edit Patient Record \n4. Reserve An Appointment \n5. Cancel Reservation \n6.Exit\n");
        scanf("%d", &choice);
        while (getchar() != '\n'); 

        switch (choice) {
        case 1:
            viewUsers(head);
            break;
        case 2:
            addPatient(head);
            break;
        case 3:
            editPatient(head);
            break;
        case 4:
            makeAppointment(head);
            break;
        case 5:
            cancelReservation(head);
            break;
        case 6:
            printf("Exiting admin menu.\n");
            choiceMenu();
            break;
        default:
            printf("Invalid Choice. Please choose again.\n");
        }
    } while (choice != 6);
}

void editPatient(user** head) {
    char username[20];
    printf("============================ Edit Patient record =============================\n");
    printf("Enter a patient's username: ");
    scanf("%19s", username);
    while (getchar() != '\n'); 

    user* target = find_user(*head, username);
    if (target == NULL) {
        printf("User does not exist\n");
        return;
    }

    printf("\nCurrent record:\n");
    printf("Username: %s\n", target->userName);
    printf("Name: %s\n", target->name);
    printf("Age: %d\n", target->age);
    printf("Gender: %c\n", target->gender);
    printf("Reservations:\n");
    for (int i = 0; i < 5; i++) {
        if ((target->reservations[i]== 1) )
            printf("  %s: Reserved for this Patient\n", slots[i]);     
        else
        if ((slotTaken[i]==-1))
            printf("  %s: Reserved for another Patient\n", slots[i]);
    }

    int choice;
    char uname[20];
    do {
        printf("\n========================= Edit Patient record ===========================\n");
        printf("1. Edit username\n");
        printf("2. Edit name\n");
        printf("3. Edit age\n");
        printf("4. Edit reservations\n");
        printf("5. Edit gender\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        while (getchar() != '\n'); 
        
        switch (choice) {
        case 1:
            printf("Enter new username: ");
            scanf("%19s", uname);
            while (getchar() != '\n');
            if(username==uname)
            {
                printf("New username cannot be the same as old username");
            }
            if (find_user(*head, uname) != NULL) {
                printf("Username already taken!\n");
            } else {
                strcpy(target->userName, uname);
                printf("Username updated successfully!\n");
            }
            break;

        case 2:
            printf("Enter new name: ");
            fgets(target->name, sizeof(target->name), stdin);
            target->name[strcspn(target->name, "\n")] = '\0';
            printf("Name updated successfully!\n");
            break;

        case 3:
            int valid;
            do {
                printf("Enter new age: ");
                valid = scanf("%d", &target->age);
                while (getchar() != '\n'); 
                if (!valid || target->age <= 0) {
                    printf("Invalid age. Please enter a positive number.\n");
                    valid = 0;
                }
            } while (!valid);

                
            printf("Age updated successfully!\n");
            break;

        case 4:
            printf("Editing reservations:\n");
            for (int i = 0; i < 5; i++) 
            {
                if (!slotTaken[i] || target->reservations[i] == 1) 
                {
                    int val;
                    do {
                    printf("%s slot (1: reserve, -1: cancel) ", slots[i]);
                    int valid = scanf("%d", &val);
                    while (getchar() != '\n');
                    if (!valid || (val != 1 && val != -1)) {
                        printf("Invalid input. Enter 1 to reserve or -1 to cancel.\n");
                        valid = 0;
                    }   
                } while (val != 1 && val != -1);

                if (target->reservations[i] == 1 && val == -1)
                        slotTaken[i] = 0;
                else if (target->reservations[i] != 1 && val == 1)
                        slotTaken[i] = 1; 

                    target->reservations[i] = val;
                
                }
            }
            break;

        case 5:
            do {
                printf("Enter gender (M/F): ");
                scanf(" %c", &target->gender);
                while (getchar() != '\n');
                target->gender = toupper(target->gender);
                if(target->gender != 'M' && target->gender != 'F')
                    printf("Invalid gender. Please enter M or F.\n");
            } while(target->gender != 'M' && target->gender != 'F');

            printf("Gender updated successfully!\n");
            break;

        case 6:
            printf("Exiting edit menu.\n");
            break;

        default:
            printf("Invalid choice.\n");
        }

    } while (choice != 6);
    printf("==============================================================================\n");
}

void addPatient(user** head) {
    char username[20];
    printf("================================= Add Patient ================================\n");
    printf("Enter a patient's username: ");
    scanf("%s", username);      
    while (getchar() != '\n'); 

    if (find_user(*head, username) != NULL) {
        printf("User already exists!\n");
        return;
    }

    user* newUser = (user*)malloc(sizeof(user));
    if (!newUser) {
        printf("Memory allocation failed!\n");
        return;
    }

    strcpy(newUser->userName, username);
    printf("Enter patient's name: ");
    fgets(newUser->name, sizeof(newUser->name), stdin);
    newUser->name[strcspn(newUser->name, "\n")] = '\0';
    int valid;
    do {
          printf("Enter patient's age: ");
        valid = scanf("%d", &newUser->age);
        while (getchar() != '\n'); 
        if (!valid || newUser->age <= 0) {
            printf("Invalid age. Please enter a positive number.\n");
            valid = 0;
        }
        } while (!valid);

    do {
        printf("Enter gender (M/F): ");
        scanf(" %c", &newUser->gender);
        while (getchar() != '\n');
        newUser->gender = toupper(newUser->gender);
        if(newUser->gender != 'M' && newUser->gender != 'F')
            printf("Invalid gender. Please enter M or F.\n");
    } while(newUser->gender != 'M' && newUser->gender != 'F');


    for (int i = 0; i < 5; i++)
        newUser->reservations[i] = -1;  

    newUser->next = NULL;

    if (*head == NULL) {
        *head = newUser;
    } else {
        user* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newUser;
    }

    printf("Patient added successfully!\n");
}

void makeAppointment(user** head) {
    printf("================================ Appointments ================================\n");
    if (*head == NULL) {
        printf("No patients available!\n");
        return;
    }

    char username[20];
    printf("Enter patient username: ");
    scanf("%s", username);
    while (getchar() != '\n');

    user* target = find_user(*head, username);
    if (!target) {
        printf("Patient not found!\n");
        return;
    }

    printf("Available slots:\n");
    int available = 0;
    for (int i = 0; i < 5; i++) {
        if (!slotTaken[i]) {  
            printf("%d. %s\n", i+1, slots[i]);
            available++;
        }
    }
    if (available == 0) {
        printf("No available slots.\n");
        return;
    }

    int choice;
    printf("Select a slot number: ");
    scanf("%d", &choice);
    while (getchar() != '\n');

    if (choice < 1 || choice > 5 || slotTaken[choice-1]) {
        printf("Invalid or already reserved slot!\n");
        return;
    }

    target->reservations[choice-1] = 1;  
    slotTaken[choice-1] = 1;             
    printf("Appointment reserved for %s at %s\n", target->name, slots[choice-1]);
}

void cancelReservation(user** head) {
    if (*head == NULL) {
        printf("No patients available!\n");
        return;
    }

    char username[20];
    printf("Enter patient username to cancel: ");
    scanf("%s", username);
    while (getchar() != '\n');

    user* target = find_user(*head, username);
    if (!target) {
        printf("Patient not found!\n");
        return;
    }

    printf("Reserved slots for %s:\n", target->userName);
    int found = 0;
    for (int i = 0; i < 5; i++) {
        if (target->reservations[i] == 1) { 
            printf("%d. %s\n", i+1, slots[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("No reservations to cancel.\n");
        return;
    }

    int choice;
    printf("Select a slot number to cancel: ");
    scanf("%d", &choice);
    while (getchar() != '\n');

    if (choice < 1 || choice > 5 || target->reservations[choice-1] != 1) {
        printf("Invalid choice!\n");
        return;
    }

    target->reservations[choice-1] = -1; 
    slotTaken[choice-1] = 0;             
    printf("Reservation for %s at %s cancelled.\n", target->userName, slots[choice-1]);
}

void userMenu() {
    char uname[30];
    printf("\tWelcome to The Clinic!\t\n\n");

    user* currentUser = NULL;

    while (1) {
        printf("Please Enter Your ID (or 0 to exit): ");
        scanf("%s", uname);
        while (getchar() != '\n');

        if (strcmp(uname, "0") == 0) {
            printf("Exiting user menu.\n");
            choiceMenu();
            return;
        }

        currentUser = find_user(uhead, uname);
        if (currentUser != NULL) {
            printf("Welcome %s!\n\n", currentUser->name);

            int choice;
            do {
                printf("1. View Today's Reservations\n");
                printf("2. View My Record\n");
                printf("3. Exit\n");
                printf("Enter choice: ");
                scanf("%d", &choice);
                while (getchar() != '\n');

                switch (choice) {
                    case 1:
                        viewReservations(currentUser);
                        break;

                    case 2:
                        viewRec(currentUser);
                        break;

                    case 3:
                        printf("Exiting user menu.\n");
                        choiceMenu();
                        return;

                    default:
                        printf("Invalid choice.\n");
                }

            } while (choice != 3);

            break;  
        } else {
            printf("User not found. Please try again.\n");
        }
    }
    printf("==============================================================================\n");
}

void viewRec(user* currentUser) {
    int hasReservation = 0;
    printf("================================= View Record ==================================\n");
    printf("Your Record:\n");
    printf("Username: %s\n", currentUser->userName);
    printf("Name: %s\n", currentUser->name);
    printf("Age: %d\n", currentUser->age);
    printf("Gender: %c\n", currentUser->gender);
    printf("Reservations:\n");
    for (int i = 0; i < 5; i++) {
        if (currentUser->reservations[i] == 1) {
            printf("  %s: Reserved\n", slots[i]);
            hasReservation = 1;
        }
    }
    if (!hasReservation) {
        printf("No reservations.\n");
    }
    printf("================================================================================\n");
}

void viewReservations(user* currentUser) {
    printf("================================= View Reservations ================================\n");
    printf("Today's Reservations:\n");
    for (int i = 0; i < 5; i++) {
        if (slotTaken[i] == 1) {
            user* ptr = uhead;
            char* reserver = "-";
            while (ptr != NULL) {
                if (ptr->reservations[i] == 1) {
                    reserver = ptr->userName;
                    break;
                }
                ptr = ptr->next;
            }
            printf("  %s: Reserved by %s\n", slots[i], reserver);
        } else {
            printf("  %s: Available\n", slots[i]);
        }
    }
    printf("====================================================================================\n");
}

int main() {
    loadFromFile(&uhead);
    choiceMenu();
    return 0;
}
