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