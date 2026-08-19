#include "../include/common.h"
#include "../include/colors.h"
#include <iostream>
#include <string>
#include <sstream>
#include <cstring>
#include <cctype>
#include <limits>
#include <ctime>
#include <iomanip>

using namespace std;

#define MAX_LOGIN_ATTEMPTS 3
#define LOCKOUT_DURATION 30

struct LoginAttempt {
    int userId;
    int failCount;
    time_t lockUntil;
};

static LoginAttempt attempts[MAX_USERS];
static int attemptCount = 0;

static void hashPasswordAdvanced(char* password) {
    const char* SALT = "BinaryLMS@2026#Secure";
    char combined[100];
    strcpy(combined, password);
    strcat(combined, SALT);
    
    int hash = 0;
    for (int i = 0; combined[i] != '\0'; i++) {
        hash = (hash * 31) + combined[i];
    }
    sprintf(password, "%d", hash);
}

StatusCode loginUser(int inputId, const char* inputPassword, ActiveSession& session) {
    for (int i = 0; i < attemptCount; i++) {
        if (attempts[i].userId == inputId) {
            time_t now = time(nullptr);
            if (attempts[i].failCount >= MAX_LOGIN_ATTEMPTS && now < attempts[i].lockUntil) {
                int remaining = attempts[i].lockUntil - now;
                printColored("User is locked due to failed attempts. Try again in " + 
                            to_string(remaining) + " seconds.", RED);
                return ERR_INVALID_INPUT;
            }
            if (now >= attempts[i].lockUntil) {
                attempts[i].failCount = 0;
            }
        }
    }

    User users[MAX_USERS];
    int userCount = 0;
    if (!loadAllUsers(users, userCount)) {
        printColored("Failed to load users!", RED);
        return ERR_NOT_FOUND;
    }

    for (int i = 0; i < userCount; i++) {
        if (users[i].id == inputId) {
            char hashedInput[50];
            strcpy(hashedInput, inputPassword);
            hashPasswordAdvanced(hashedInput);

            if (strcmp(users[i].password, hashedInput) == 0) {
                session.userId = users[i].id;
                session.role = users[i].role;
                session.isLoggedIn = true;

                for (int j = 0; j < attemptCount; j++) {
                    if (attempts[j].userId == inputId) {
                        attempts[j].failCount = 0;
                        break;
                    }
                }

                printColored("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━", CYAN);
                printColored("Welcome " + string(users[i].name) + "!", GREEN);
                printColored("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━", CYAN);
                
                string roleName;
                switch(users[i].role) {
                    case 'A': roleName = "Administrator"; break;
                    case 'P': roleName = "Professor"; break;
                    case 'S': roleName = "Student"; break;
                    default: roleName = "Unknown";
                }
                printColored("Role: " + roleName, YELLOW);
                
                if (users[i].role == 'S') {
                    cout << "GPA: " << fixed << setprecision(2) << users[i].gpa << endl;
                }
                printColored("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━", CYAN);
                
                return SUCCESS;
            } else {
                bool found = false;
                for (int j = 0; j < attemptCount; j++) {
                    if (attempts[j].userId == inputId) {
                        attempts[j].failCount++;
                        if (attempts[j].failCount >= MAX_LOGIN_ATTEMPTS) {
                            attempts[j].lockUntil = time(nullptr) + LOCKOUT_DURATION;
                            printColored("Maximum failed attempts reached. User is locked!", RED);
                        }

found = true;
                        break;
                    }
                }
                if (!found) {
                    attempts[attemptCount].userId = inputId;
                    attempts[attemptCount].failCount = 1;
                    attempts[attemptCount].lockUntil = 0;
                    attemptCount++;
                }
                
                printColored("❌ Wrong password!", RED);
                return ERR_WRONG_PASS;
            }
        }
    }

    printColored("❌ User not found!", RED);
    return ERR_NOT_FOUND;
}

void createDefaultAdminIfMissing() {
    User users[MAX_USERS];
    int userCount = 0;

    if (!loadAllUsers(users, userCount)) {
        User admin;
        admin.id = 1000;
        strcpy(admin.password, "Admin@2026");
        hashPasswordAdvanced(admin.password);
        strcpy(admin.name, "System Admin");
        admin.role = 'A';
        admin.gpa = 0;

        User newUsers[1] = {admin};
        saveAllUsers(newUsers, 1);
        
        printColored("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━", GREEN);
        printColored("✅ Default admin created successfully!", GREEN);
        printColored("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━", GREEN);
        cout << "🆔 ID: " << admin.id << endl;
        cout << "🔑 Password: Admin@2026" << endl;
        cout << "👤 Name: " << admin.name << endl;
        printColored("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━", GREEN);
        return;
    }

    bool adminExists = false;
    for (int i = 0; i < userCount; i++) {
        if (users[i].id == 1000 && users[i].role == 'A') {
            adminExists = true;
            break;
        }
    }

    if (!adminExists) {
        User admin;
        admin.id = 1000;
        strcpy(admin.password, "Admin@2026");
        hashPasswordAdvanced(admin.password);
        strcpy(admin.name, "System Admin");
        admin.role = 'A';
        admin.gpa = 0;

        users[userCount] = admin;
        saveAllUsers(users, userCount + 1);
        
        printColored("✅ Default admin added to user list!", GREEN);
        printColored("🆔 ID: 1000 | 🔑 Password: Admin@2026", YELLOW);
    }
}

int getValidInt(const string& prompt) {
    string input;
    int value;
    while (true) {
        cout << prompt;
        getline(cin, input);
        stringstream ss(input);
        if (ss >> value) {
            return value;
        } else {
            printColored("❌ Please enter a valid number!", RED);
        }
    }
}

float getValidFloat(const string& prompt) {
    string input;
    float value;
    while (true) {
        cout << prompt;
        getline(cin, input);
        stringstream ss(input);
        if (ss >> value) {
            return value;
        } else {
            printColored("❌ Please enter a valid float number (e.g., 17.5)!", RED);
        }
    }
}

void logoutUser(ActiveSession& session) {
    if (session.isLoggedIn) {
        printColored("👋 Goodbye! We look forward to your return.", GREEN);
        session.isLoggedIn = false;
        session.userId = -1;
        session.role = 'X';
    }
}