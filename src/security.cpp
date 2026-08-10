#include "../include/common.h"
#include <iostream>
#include <string>
#include <sstream>
#include <cstring>
#include <cctype>
#include <limits>

using namespace std;

static void hashPassword(char* password) {
    int hash = 0;
    for (int i = 0; password[i] != '\0'; i++) {
        hash += password[i];
    }
    sprintf(password, "%d", hash);
}

static bool validatePassword(const char* password) {
    int len = strlen(password);
    if (len < 6) {
        cout << " Password must be at least 6 characters.\n";
        return false;
    }
    bool hasDigit = false, hasLetter = false;
    for (int i = 0; i < len; i++) {
        if (isdigit(password[i])) hasDigit = true;
        if (isalpha(password[i])) hasLetter = true;
    }
    if (!hasDigit || !hasLetter) {
        cout << " Password must contain both letters and numbers.\n";
        return false;
    }
    return true;
}

StatusCode loginUser(int inputId, const char* inputPassword, ActiveSession& session) {
    User users[MAX_USERS];
    int userCount = 0;

    if (!loadAllUsers(users, userCount)) {
        return ERR_NOT_FOUND;
    }

    for (int i = 0; i < userCount; i++) {
        if (users[i].id == inputId) {
            char hashedInput[50];
            strcpy(hashedInput, inputPassword);
            hashPassword(hashedInput);

            if (strcmp(users[i].password, hashedInput) == 0) {
                session.userId = users[i].id;
                session.role = users[i].role;
                session.isLoggedIn = true;
                cout << " Welcome " << users[i].name << "!\n";
                return SUCCESS;
            } else {
                return ERR_WRONG_PASS;
            }
        }
    }
    return ERR_NOT_FOUND;
}

void createDefaultAdminIfMissing() {
    User users[MAX_USERS];
    int userCount = 0;

    if (!loadAllUsers(users, userCount)) {
        User admin;
        admin.id = 1000;
        strcpy(admin.password, "10");
        strcpy(admin.name, "Admin");
        admin.role = 'A';
        admin.gpa = 0;

        User newUsers[1] = {admin};
        saveAllUsers(newUsers, 1);
        cout << " Default admin created (ID: 1000, Pass: 1234)\n";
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
        strcpy(admin.password, "10");
        strcpy(admin.name, "Admin");
        admin.role = 'A';
        admin.gpa = 0;

        users[userCount] = admin;
        saveAllUsers(users, userCount + 1);
        cout << " Default admin added to list (ID: 1000, Pass: 1234)\n";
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
            cout << " Please enter only a number.\n";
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
            cout << " Please enter a decimal number (e.g. 17.5).\n";
        }
    }
}