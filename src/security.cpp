#include "../include/common.h"
#include <iostream>
#include <string>
#include <sstream>
#include <cstring>

using namespace std;

// --- تعریف رنگ‌های موقت برای جلوگیری از خطای کامپایل ---
const int RED = 1;
const int GREEN = 2;
const int YELLOW = 3;

void printColored(const string& text, int color) {
    // در اینجا می‌توانید بعداً کدهای رنگی کنسول را اضافه کنید
    cout << text << endl;
}

void hashPasswordAdvanced(char* password) {
    // تابع موقت هش برای رفع ارور کدها
}
// ----------------------------------------------------

StatusCode loginUser(int inputId, const char* inputPassword, ActiveSession& session) {
    User users[MAX_USERS];
    int userCount = 0;
    
    if (!loadAllUsers(users, userCount)) {
        return ERR_NOT_FOUND;
    }

    for (int i = 0; i < userCount; i++) {
        if (users[i].id == inputId) {
            // در حالت واقعی باید هش پسورد چک شود، اینجا ساده‌سازی شده است
            if (strcmp(users[i].password, inputPassword) == 0) {
                session.userId = users[i].id;
                session.role = users[i].role;
                session.isLoggedIn = true;
                return SUCCESS;
            } else {
                printColored(" Wrong password!", RED);
                return ERR_WRONG_PASS;
            }
        }
    }

    printColored(" User not found!", RED);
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
        printColored("Default admin created successfully!", GREEN);
        printColored("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━", GREEN);
        cout << "ID: " << admin.id << endl;
        cout << "Password: Admin@2026" << endl;
        cout << "Name: " << admin.name << endl;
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
        
        printColored("Default admin added to user list!", GREEN);
        printColored("ID: 1000 |  Password: Admin@2026", YELLOW);
    }
}


void logoutUser(ActiveSession& session) {
    if (session.isLoggedIn) {
        printColored(" Goodbye! We look forward to your return.", GREEN);
        session.isLoggedIn = false;
        session.userId = -1;
        session.role = 'X';
    }
}