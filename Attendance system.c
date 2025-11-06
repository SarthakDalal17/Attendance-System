#include <stdio.h>    // For standard input/output (printf, scanf, FILE operations)
#include <stdlib.h>   // For malloc, free, remove, rename
#include <string.h>   // For string functions (strcmp, strstr, strcpy, strcspn)
#include <ctype.h>    // For toupper() (to convert 'p' to 'P')

// On Windows, use _stricmp for case-insensitive compare
#ifdef _WIN32
#define strcasecmp _stricmp
// On Linux/macOS, include strings.h for strcasecmp
#else
#include <strings.h>
#endif

// --- DATA STRUCTURES ---

/**
 * @brief This is a 'struct' (structure).
 * It's a custom data structure to group related variables
 * into a single package. We named it 'Student'.
 */
typedef struct {
    char name[100];
    char roll[20];
} Student; // 'Student' is now the name for this new data type.

/**
 * @brief This is our new Stack Node structure.
 * It's a linked list node that will hold one
 * login history record.
 */
typedef struct StackNode {
    char name[100];
    struct StackNode *next; // Pointer to the next node in the list
} StackNode;


// --- CONSTANTS ---
const char* FILENAME = "attendance.csv";
const char* TEMP_FILENAME = "attendance.tmp"; // For safer file writing
const int NUM_STUDENTS = 75;
const int NUM_DAYS = 30;
const int MAX_LINE_LEN = 2048; // Max length of a line we can read from the file


/**
 * @brief This is an 'array' of 'Student' structures.
 * This array, 'students', acts as our main database.
 */
Student students[75] = {
    {"ACHARYA ACHYUT RAGHUNATH", "16015024001"}, {"AMRITKAR OJAS NILESH", "16015024002"},
    {"ANCHAN ADITYA ROSHAN", "16015024003"}, {"ARSIWALA MOIZ HUZEFA", "16015024004"},
    {"ASHWIN AKSHAY", "16015024005"}, {"BANDODKAR TANISH SACHIN", "16015024006"},
    {"BARASKAR SAANVI NILESH", "16015024007"}, {"BELEKAR RUGVEDA KIRAN", "16015024008"},
    {"SINGH ABHHIJATYA", "16015024009"}, {"BHATIA HARMEET JITENDRA", "16015024010"},
    {"BHIDE SAYI RAHUL", "16015024011"}, {"BORREDDI ATHARVA", "16015024012"},
    {"DALAL SARTHAK SUSHIL", "16015024013"}, {"DALVI DURGESH SANDEEP", "16015024014"},
    {"DALVI SHREYA SUSHIL", "16015024015"}, {"DEORE AMEYA", "16015024016"},
    {"DHANDHANIA BHOOMIT VRINDESH", "16015024017"}, {"GHANIWALA SAQLAIN SIDDIK", "16015024018"},
    {"GORULE ADITYA ALOK", "16015024019"}, {"GOTHI MIHIKA PIYUSH", "16015024020"},
    {"SINGH NIHARIKA", "16015024021"}, {"GUPTA NETAL RAVI", "16015024022"},
    {"GUPTA ROHAN SUJEET", "16015024023"}, {"SINGH PUSHYA", "16015024024"},
    {"JADHAV TANVI SANTOSH", "16015024025"}, {"JAIN SONAL SANJAY JAIN", "16015024027"},
    {"JAIN TANISHA DEVENDRA", "16015024028"}, {"JAIN YUG BHARAT", "16015024029"},
    {"JARHAD UDAY SHRINIVAS", "16015024030"}, {"JHA ADITYA", "16015024031"},
    {"JOBANPUTRA TANAY", "16015024032"}, {"KADU MANTHAN PARSHURAM", "16015024033"},
    {"KAMBLI AARYA VINAYAK", "16015024034"}, {"KOTKAR ANKITA UMAKANT", "16015024035"},
    {"KUMAR PALAK NISIT", "16015024036"}, {"LAHUKARE PREESH RAJESH", "16015024037"},
    {"LAKSHMI AISHWARYA", "16015024038"}, {"LODHA NAMAN BIPIN", "16015024039"},
    {"LOKHANDE ADITYA", "16015024040"}, {"LOMTE ARYAN AJAY", "16015024041"},
    {"MAURYA SHREYA KRISHNACHANDRA", "16015024042"}, {"MENON ARYA KISHORE", "16015024043"},
    {"MISHRA NEIL CHANDRABHUSHAN", "16015024044"}, {"NAGAICH SHEERSH", "16015024046"},
    {"NAIR RADHESH", "16015024047"}, {"NAREWADI SOHAN", "16015024048"},
    {"PALLAMPATI LEENA SATHVIKA", "16015024049"}, {"PRADEEP SIMRAN", "16015024051"},
    {"PANWAL RUCHIK SANDEEP", "16015024052"}, {"PARANJAPE AAROHI AJIT", "16015024053"},
    {"PATEL LIZA ASHWIN", "16015024054"}, {"PATIL AAYUSH SAMIR", "16015024055"},
    {"SINGHAL DHWANI MANISH", "16015024056"}, {"PATIL PRATHAMESH PRASAD", "16015024057"},
    {"PATIL SAANJ SANTOSH", "16015024058"}, {"PATIL VEDANT ANAND", "16015024059"},
    {"PAWAR SAMEEKSHA MUKESH", "16015024060"}, {"PISAL KRISHNA VISHWAJEET", "16015024061"},
    {"POTE PURVA NINAD", "16015024063"}, {"RATHI NIKUNJ", "16015024064"},
    {"SALUJA GURKIRAT KAUR", "16015024065"}, {"SALUNKHE AVANEESH KIRAN", "16015024066"},
    {"SAWANT ATHARVA RUPESH", "16015024067"}, {"SAYED MOHD TAHA", "16015024068"},
    {"SHAH YASH MANOJ", "16015024069"}, {"SHAIKH AYMAN NIAZI", "16015024070"},
    {"SHETTY KARTIK SHRIDHAR", "16015024071"}, {"SHRIVASTAVA TASHI", "16015024072"},
    {"SURANA ROHAN", "16015024073"}, {"SURVE PRATHAM ASHISH", "16015024074"},
    {"YADAV TANISI", "16015024075"}, {"TALANDAGE SRUSHTI BASAPPA", "16015024076"},
    {"TALATI KATHAN HEMAL", "16015024077"}, {"THAKER MANAS MIHIRR", "16015024078"},
    {"THAKKAR SUJAL HITESH", "16015024079"}, {"THAYYIL PARINITA NIKHIL", "16015024080"},
    {"TOTALA AYUSH NAVIN", "16015024081"}, {"TRIPATHI UTAKARSH MANI", "16015024082"},
    {"TRIVEDI MEHAK AMIT", "16015024083"}, {"UDAIPURWALA MOHAMMED ALIASGAR", "16015024084"},
    {"VARMA SHIVAM HARIHAR", "16015024085"}, {"YADAV ADITYA SATISH YADAV", "16015024086"}
};

/**
 * @brief This is a global pointer to the top of our login stack.
 * It starts as NULL because the stack is empty.
 */
StackNode *loginHistoryTop = NULL;


// --- LOGIN FUNCTION ---
/**
 * @brief Searches the 'students' array for a matching name and roll.
 * @return A pointer to the matching Student, or NULL if not found.
 */
Student* loginStudent(char *name, char *roll) {
    // Loop from the first student (index 0) to the last
    for (int i = 0; i < NUM_STUDENTS; i++) {
        // Compare the typed-in name (case-insensitive) and roll number (case-sensitive)
        if (strcasecmp(students[i].name, name) == 0 && strcmp(students[i].roll, roll) == 0) {
            return &students[i]; // Return the matching student record
        }
    }
    return NULL; // No match was found
}

// --- UTILITY FUNCTION ---
/**
 * @brief Clears the input buffer.
 * Call this after scanf() to prevent leftover newlines from being read.
 */
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// --- FILE HANDLING FUNCTIONS ---

/**
 * @brief Initializes the attendance.csv file if it doesn't exist.
 */
void initializeAttendanceFile() {
    // 1. Try to open the file in "read" (r) mode.
    FILE *fp = fopen(FILENAME, "r");
    // 2. If 'fp' is NOT NULL, it means the file already exists.
    if (fp != NULL) {
        fclose(fp); // Close the file
        return;     // And stop.
    }

    // 3. If 'fp' IS NULL, the file doesn't exist. So we create it in "write" (w) mode.
    fp = fopen(FILENAME, "w");
    if (fp == NULL) {
        printf("Error: Could not create file %s\n", FILENAME);
        return;
    }

    // 4. Write the header line (Name, Roll, 1, 2, 3...)
    fprintf(fp, "Name                                , Roll        ");
    for (int i = 1; i <= NUM_DAYS; i++) {
        fprintf(fp, ", %2d", i); // %2d pads numbers (e.g., " 1" instead of "1")
    }
    fprintf(fp, "\n"); // Go to the next line

    // 5. Write one row for each student
    for (int i = 0; i < NUM_STUDENTS; i++) {
        // Write their name and roll
        fprintf(fp, "%s, %s", students[i].name, students[i].roll);
        // Write 30 placeholders (one for each day)
        for (int j = 0; j < NUM_DAYS; j++) {
            fprintf(fp, ", _");
        }
        fprintf(fp, "\n"); // Go to the next line
    }

    // 6. Close the file and print a success message
    fclose(fp);
    printf("Attendance file '%s' initialized.\n", FILENAME);
}

/**
 * @brief Marks attendance (P or A) for the logged-in student on a specific day.
 */
void markAttendance(char *name, char *roll) {
    int day;
    char status;
    char statusInput;

    // 1. Get the Day
    printf("\nEnter Day (1-30): ");
    // Keep asking until we get a valid number (1-30)
    while (scanf("%d", &day) != 1 || day < 1 || day > 30) {
        printf("Invalid input. Please enter a day between 1 and 30: ");
        clearInputBuffer();
    }
    clearInputBuffer(); // Clean up the newline character

    // 2. Get the Status (P or A)
    printf("Enter P for Present or A for Absent: ");
    // Keep asking until we get a 'P' or 'A' (or 'p' or 'a')
    while (scanf(" %c", &statusInput) != 1 || (toupper(statusInput) != 'P' && toupper(statusInput) != 'A')) {
        printf("Invalid input. Please enter 'P' or 'A': ");
        clearInputBuffer();
    }
    status = toupper(statusInput); // Standardize to uppercase (P or A)
    clearInputBuffer(); // Clean up the newline character

    // 3. Open the original file for reading
    FILE *fin = fopen(FILENAME, "r");
    if (fin == NULL) {
        printf("Error: Cannot open attendance file %s.\n", FILENAME);
        return;
    }
    // 4. Open a temporary file for writing
    FILE *fout = fopen(TEMP_FILENAME, "w");
    if (fout == NULL) {
        printf("Error: Cannot create temp file %s.\n", TEMP_FILENAME);
        fclose(fin);
        return;
    }

    char line[MAX_LINE_LEN];
    int found = 0;

    // 5. Read the original file, line by line, until the end
    while (fgets(line, MAX_LINE_LEN, fin) != NULL) {

        // 6. Check if the student's roll number is in this line
        if (strstr(line, roll) != NULL) {
            found = 1; // Mark that we found the student

            int commaCount = 0;
            int charIndex = 0;
            // Day 1 is after comma 2 (Name=0, Roll=1, Day1=2)
            int targetComma = day + 1;

            // 7. Find the location of the data we want to change
            while (line[charIndex] != '\0' && commaCount < targetComma) {
                if (line[charIndex] == ',') {
                    commaCount++;
                }
                charIndex++; // Move to the next character
            }

            // 8. Once we find the right spot (after the target comma)
            if (commaCount == targetComma) {
                // Skip any spaces
                while (isspace((unsigned char)line[charIndex])) {
                    charIndex++;
                }
                // Change the character (e.g., '_') to the new status (P or A)
                line[charIndex] = status;
            }

            // 9. Write the *modified* line to the new temp file
            fprintf(fout, "%s", line);
        } else {
            // 10. If this is NOT the student's line, copy it to the temp file unchanged.
            fprintf(fout, "%s", line);
        }
    }

    // 11. Close both files
    fclose(fin);
    fclose(fout);

    if (!found) {
        printf("Error: Could not find student record in file.\n");
        remove(TEMP_FILENAME); // Delete the useless temp file
        return;
    }

    // 12. Swap the files
    remove(FILENAME);
    rename(TEMP_FILENAME, FILENAME);

    printf("\nAttendance for Day %d updated to '%c' for %s.\n", day, status, name);
}


/**
 * @brief Displays the attendance record for *only* the logged-in student.
 * @param roll The roll number of the student to display.
 */
void viewAttendance(char *roll) {
    FILE *fp = fopen(FILENAME, "r");
    if (!fp) {
        printf("\nNo attendance record found. File '%s' is missing.\n", FILENAME);
        return;
    }

    printf("\n--- Your Attendance Record ---\n");
    char line[MAX_LINE_LEN];
    int line_number = 0;

    // Read the file line by line
    while (fgets(line, sizeof(line), fp)) {
        // Check if it's the header (line 0) OR the student's line
        if (line_number == 0) {
            // This is the header line (Name, Roll, 1, 2, 3...)
            printf("%s", line);
        }
        else if (strstr(line, roll) != NULL) {
            // This is the student's line, print it
            printf("%s", line);
            // Since we found our student, we can stop reading the rest of the file
            break;
        }

        line_number++; // Go to the next line number
    }

    fclose(fp); // Close the file
    printf("--- End of Record ---\n");
}

// --- STACK FUNCTIONS (FOR LOGIN HISTORY) ---

/**
 * @brief Pushes a new name onto the top of the loginHistory stack.
 */
void pushLogin(char *name) {
    // 1. Create a new node
    StackNode *newNode = (StackNode*)malloc(sizeof(StackNode));
    if (newNode == NULL) {
        printf("Error: Could not allocate memory for history.\n");
        return;
    }

    // 2. Set the data
    strcpy(newNode->name, name);

    // 3. Link the new node to the old "top"
    newNode->next = loginHistoryTop;

    // 4. Make the new node the new "top"
    loginHistoryTop = newNode;
}

/**
 * @brief Displays all names in the login history stack.
 */
void viewLoginHistory() {
    printf("\n--- Recent Login History (Newest First) ---\n");

    if (loginHistoryTop == NULL) {
        printf("No login history found.\n");
    }

    // "current" is a temporary pointer we use to walk the list
    StackNode *current = loginHistoryTop;
    int count = 1;

    // Loop until we reach the end of the list (NULL)
    while (current != NULL) {
        printf("%d. %s\n", count, current->name);
        current = current->next; // Move to the next node
        count++;
    }
    printf("--- End of History ---\n");
}

/**
 * @brief Frees all memory used by the stack to prevent leaks.
 */
void freeLoginHistory() {
    StackNode *current = loginHistoryTop;
    StackNode *temp;

    // Loop through the list, freeing one node at a time
    while (current != NULL) {
        temp = current;          // Save the current node
        current = current->next; // Move to the next one
        free(temp);              // Free the one we saved
    }
    loginHistoryTop = NULL; // Reset the stack
}


// --- MAIN PROGRAM ---
/**
 * @brief This is the main function where the program starts.
 */
int main() {
    // 1. Run the function to create the "attendance.csv" file if it's missing.
    initializeAttendanceFile();

    // Create variables to hold the user's typed-in name and roll
    char name[100];
    char roll[20];

    // 2. Start an infinite loop that runs the login page
    while (1) {
        printf("\n===== STUDENT LOGIN PAGE =====\n");
        printf("Enter Full Name (or type 'exit' to quit): ");
        // Read the full line of text, including spaces
        fgets(name, sizeof(name), stdin);
        // Remove the invisible newline character (\n) from the end
        name[strcspn(name, "\n")] = 0;

        // Check for exit condition
        if (strcasecmp(name, "exit") == 0) {
            printf("Exiting program. Goodbye!\n");
            break; // Break out of the infinite while(1) loop
        }

        printf("Enter Roll Number: ");
        fgets(roll, sizeof(roll), stdin);
        roll[strcspn(roll, "\n")] = 0; // Remove newline

        // 3. Validate student using our login function
        Student *loggedInStudent = loginStudent(name, roll);

        // 4. Check if login was successful
        if (loggedInStudent != NULL) {
            printf("\nLogin Successful! Welcome %s\n", loggedInStudent->name);

            // Push the name onto our login history stack
            pushLogin(loggedInStudent->name);

            int choice;
            // 5. Start a *new* infinite loop for the student's menu
            while (1) {
                printf("\n--- Student Menu ---\n");
                printf("1. Mark Attendance\n");
                printf("2. View My Attendance\n");
                printf("3. View Recent Logins\n"); // <-- New Option
                printf("4. Logout\n");             // <-- Now option 4
                printf("Enter your choice: ");

                // Get the user's menu choice
                if (scanf("%d", &choice) != 1) {
                    printf("Invalid input. Please enter a number.\n");
                    clearInputBuffer();
                    continue; // Ask again
                }
                clearInputBuffer(); // Clear newline after scanf

                // 6. Act based on the choice
                switch (choice) {
                    case 1:
                        // Call the markAttendance function
                        markAttendance(loggedInStudent->name, loggedInStudent->roll);
                        break;
                    case 2:
                        // Call viewAttendance and pass the logged-in student's roll
                        viewAttendance(loggedInStudent->roll);
                        break;
                    case 3:
                        // Call the new login history function
                        viewLoginHistory();
                        break;
                    case 4: // <-- Now option 4
                        // Log out
                        printf("\nLogging out. Returning to login page, %s!\n", loggedInStudent->name);
                        break; // <-- This breaks the *inner* loop
                    default:
                        printf("Invalid choice. Please enter 1, 2, 3, or 4.\n");
                }

                // 7. If the choice was 4, break out of the student menu loop
                if (choice == 4) { // <-- Now option 4
                    break; // This takes us back to the login page loop
                }
            }
        } else {
            // 8. If login was NOT successful
            printf("\nInvalid student credentials. Access denied.\n");
        }
        // --- The main loop repeats here, showing the login page again ---
    }

    // 9. Before the program quits, free all the memory from the stack
    freeLoginHistory();

    return 0; // End the program
}
