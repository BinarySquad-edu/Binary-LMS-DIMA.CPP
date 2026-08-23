#include <iostream>
#include <iomanip>
#include <string>
#include <conio.h>
#include <cstdlib>
#include <cstring>
#include "../include/common.h"

using namespace std;

// 1. توابع کمکی و تزئینی 

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\n [ Press any key to continue... ]";
    _getch();
}

void printDivider(char symbol, int length) {
    cout << string(length, symbol) << "\n";
}

void displayStatusMessage(StatusCode code) {
    printDivider('*');
    switch (code) {
        case SUCCESS:
            cout << "Operation completed successfully.\n";
            break;
        case ERR_MAX_UNITS:
            cout << "Error: Maximum allowed units (18 units) reached.\n";
            break;
        case ERR_NOT_FOUND:
            cout << "Error: User or record not found in the system.\n";
            break;
        case ERR_WRONG_PASS:
            cout << "Error: Incorrect password or user ID.\n";
            break;
        case ERR_DUPLICATE:
            cout << "Error: Duplicate record! (Already registered).\n";
            break;
        case ERR_INVALID_INPUT:
            cout << "Error: Invalid input. Please try again.\n";
            break;
        default:
            cout << "An unknown error occurred.\n";
            break;
    }
    printDivider('*');
}


// 2. توابع اعتبارسنجی و امنیت ورودی 

string getFilteredInput(InputMode mode, bool &isCancelled) {
    string result;
    char ch;
    isCancelled = false;

    while (true) {
        ch = _getch(); 

        if (ch == 0 || (unsigned char)ch == 224) { _getch(); continue; }
        if (ch == 27) { isCancelled = true; cout << "\n"; return ""; } // ESC
        if (ch == '\r' || ch == '\n') { cout << "\n"; break; } // Enter
        
        else if (ch == '\b') { // Backspace
            if (!result.empty()) {
                result.pop_back();
                cout << "\b \b";
            }
        } 
        else if (ch != ' ' || mode != TEXT_NO_SPACE) {
            bool isValid = false;
            if (mode == NUMERIC_ONLY) isValid = (ch >= '0' && ch <= '9');
            else if (mode == FLOAT_ONLY) isValid = ((ch >= '0' && ch <= '9') || ch == '.');
            else isValid = true; 

            if (isValid) {
                result += ch;
                cout << (mode == PASSWORD ? '*' : ch);
            }
        }
    }
    return result;
}

int getValidInt(const string& prompt) {
    bool isCancelled;
    while (true) {
        cout << prompt;
        string input = getFilteredInput(NUMERIC_ONLY, isCancelled);
        if (isCancelled) return -1; 
        if (!input.empty()) {
            try { return stoi(input); } catch (...) {}
        }
        cout << "\n[!] Error: Please enter a valid integer.\n";
    }
}

float getValidFloat(const string& prompt) {
    bool isCancelled;
    while (true) {
        cout << prompt;
        string input = getFilteredInput(FLOAT_ONLY, isCancelled);
        if (isCancelled) return -1.0f; 
        if (!input.empty()) {
            try { return stof(input); } catch (...) {}
        }
        cout << "\n[!] Error: Please enter a valid float number.\n";
    }
}

string getValidString(const string& prompt, InputMode mode, bool& isCancelled) {
    cout << prompt;
    return getFilteredInput(mode, isCancelled);
}


// 3. داشبوردها و منوهای سیستم

void showStudentMenu(ActiveSession& session) {
    while (session.isLoggedIn) {
        clearScreen();
        printDivider('=');
        cout << " Student Dashboard | User ID: " << session.userId << "\n";
        printDivider('=');
        cout << " [1] View offered courses\n";
        cout << " [2] Enroll in a course\n";
        cout << " [3] View transcript and GPA\n";
        cout << " [4] Logout\n";
        printDivider('-');

        int choice = getValidInt(" Your choice (1 to 4 | ESC to exit): ");

        if (choice == 4 || choice == -1) {
            session.isLoggedIn = false;
            break;
        }

        clearScreen();
        
        if (choice == 2) {
            // فاز 2: اخذ درس
            cout << " --- Course Enrollment ---\n";
            int classId = getValidInt(" Enter Class ID to enroll: ");
            if (classId != -1) {
                displayStatusMessage(enrollStudent(session.userId, classId));
            }
        } 
        else if (choice == 3) {
            // فاز 2 و 4: مشاهده کارنامه و معدل
            float gpa = calculateGPA(session.userId);
            Grade grades[MAX_GRADES]; int gCount = 0;
            loadAllGrades(grades, gCount);

            printDivider('=');
            cout << setw(38) << "STUDENT TRANSCRIPT\n";
            printDivider('=');
            cout << left << setw(20) << "Class ID" << setw(20) << "Score" << "\n";
            printDivider('-');
            
            bool hasGrades = false;
            for(int i = 0; i < gCount; i++) {
                if(grades[i].studentId == session.userId) {
                    hasGrades = true;
                    cout << left << setw(20) << grades[i].classId 
                         << setw(20) << (grades[i].score >= 0 ? to_string(grades[i].score).substr(0,5) : "Not Graded") << "\n";
                }
            }
            if(!hasGrades) cout << " No courses enrolled yet.\n";
            
            printDivider('-');
            cout << right << setw(30) << "Total GPA: " << fixed << setprecision(2) << gpa << "\n";
            printDivider('=');
        }
        else {
            cout << " Processing option " << choice << "...\n";
        }
        
        pauseScreen();
    }
}

void showProfessorMenu(ActiveSession& session) {
    while (session.isLoggedIn) {
        clearScreen();
        printDivider('=');
        cout << " Professor Panel | User ID: " << session.userId << "\n";
        printDivider('=');
        cout << " [1] View enrolled courses\n";
        cout << " [2] Submit grade for student\n";
        cout << " [3] Logout\n";
        printDivider('-');

        int choice = getValidInt(" Your choice (1 to 3 | ESC to exit): ");

        if (choice == 3 || choice == -1) {
            session.isLoggedIn = false;
            break;
        }

        clearScreen();
        if (choice == 2) {
            // فاز 2: ثبت/ویرایش نمره
            cout << " --- Submit Grade ---\n";
            int studentId = getValidInt(" Enter Student ID: ");
            if (studentId != -1) {
                int classId = getValidInt(" Enter Class ID: ");
                if (classId != -1) {
                    float score = getValidFloat(" Enter Score (0 to 20): ");
                    if (score != -1.0f && score >= 0 && score <= 20) {
                        if(updateGradeInFile(studentId, classId, score)) {
                            displayStatusMessage(SUCCESS);
                        } else {
                            displayStatusMessage(ERR_NOT_FOUND);
                        }
                    } else if (score != -1.0f) {
                        displayStatusMessage(ERR_INVALID_INPUT);
                    }
                }
            }
        } else {
            cout << " Processing option " << choice << "...\n";
        }
        pauseScreen();
    }
}

void showAdminMenu(ActiveSession& session) {
    while (session.isLoggedIn) {
        clearScreen();
        printDivider('=');
        cout << setw(35) << "ADMIN PANEL" << "\n";
        printDivider('=');
        cout << " [1] Manage Users (Add / Edit / Delete)\n";
        cout << " [2] Manage Courses & Classes\n";
        cout << " [3] View Top 3 Students\n";
        cout << " [4] Logout\n";
        printDivider('-');

        int choice = getValidInt(" Your choice (1 to 4 | ESC to exit): ");

        if (choice == 4 || choice == -1) {
            session.isLoggedIn = false;
            break;
        }

        clearScreen();
        
    
        // گزینه ۱: مدیریت جامع کاربران (افزودن / ویرایش / حذف)

        if (choice == 1) {
            cout << " --- User Management ---\n";
            cout << " [1] Add New User\n";
            cout << " [2] Edit Existing User\n";
            cout << " [3] Delete User\n";
            printDivider('-');
            
            int userChoice = getValidInt(" Select an action (1 to 3): ");
            clearScreen();

            User users[MAX_USERS];
            int uCount = 0;
            loadAllUsers(users, uCount);

            // ۱. افزودن کاربر جدید
            if (userChoice == 1) {
                cout << " --- Add New User ---\n";
                int newId = getValidInt(" Enter new user ID: ");
                
                if (newId != -1) {
                    bool exists = false;
                    for (int i = 0; i < uCount; i++) {
                        if (users[i].id == newId) { exists = true; break; }
                    }

                    if (exists) {
                        displayStatusMessage(ERR_DUPLICATE);
                    } else if (uCount >= MAX_USERS) {
                        cout << " [!] Error: Maximum user capacity reached.\n";
                    } else {
                        bool isCancelled;
                        string newPass = getValidString(" Enter password: ", PASSWORD, isCancelled);
                        if (!isCancelled) {
                            string newName = getValidString(" Enter full name (No spaces): ", TEXT_NO_SPACE, isCancelled);
                            if (!isCancelled) {
                                string roleStr = getValidString(" Enter role (A=Admin, P=Prof, S=Student): ", TEXT_NO_SPACE, isCancelled);
                                if (!isCancelled && !roleStr.empty()) {
                                    char role = toupper(roleStr[0]);
                                    if (role == 'A' || role == 'P' || role == 'S') {
                                        users[uCount].id = newId;
                                        strcpy(users[uCount].password, newPass.c_str());
                                        strcpy(users[uCount].name, newName.c_str());
                                        users[uCount].role = role;
                                        users[uCount].gpa = 0.0f;
                                        
                                        if (saveAllUsers(users, uCount + 1)) displayStatusMessage(SUCCESS);
                                        else cout << " [!] Error: Could not save to file.\n";
                                    } else displayStatusMessage(ERR_INVALID_INPUT);
                                }
                            }
                        }
                    }
                }
            }
            // ۲. ویرایش کاربر موجود
            else if (userChoice == 2) {
                cout << " --- Edit User ---\n";
                int targetId = getValidInt(" Enter User ID to edit: ");
                
                if (targetId != -1) {
                    int targetIndex = -1;
                    for (int i = 0; i < uCount; i++) {
                        if (users[i].id == targetId) {
                            targetIndex = i;
                            break;
                        }
                    }

                    if (targetIndex == -1) {
                        displayStatusMessage(ERR_NOT_FOUND);
                    } else {
                        cout << " Current info: Name: " << users[targetIndex].name 
                             << " | Role: " << users[targetIndex].role << "\n";
                        printDivider('-');
                        
                        bool isCancelled;
                        string newPass = getValidString(" Enter new password: ", PASSWORD, isCancelled);
                        if (!isCancelled) {
                            string newName = getValidString(" Enter new full name (No spaces): ", TEXT_NO_SPACE, isCancelled);
                            if (!isCancelled) {
                                string roleStr = getValidString(" Enter new role (A=Admin, P=Prof, S=Student): ", TEXT_NO_SPACE, isCancelled);
                                if (!isCancelled && !roleStr.empty()) {
                                    char role = toupper(roleStr[0]);
                                    if (role == 'A' || role == 'P' || role == 'S') {
                                        strcpy(users[targetIndex].password, newPass.c_str());
                                        strcpy(users[targetIndex].name, newName.c_str());
                                        users[targetIndex].role = role;
                                        
                                        if (saveAllUsers(users, uCount)) displayStatusMessage(SUCCESS);
                                        else cout << " [!] Error: Could not save to file.\n";
                                    } else displayStatusMessage(ERR_INVALID_INPUT);
                                }
                            }
                        }
                    }
                }
            }
            // ۳. حذف کاربر
            else if (userChoice == 3) {
                cout << " --- Delete User ---\n";
                int targetId = getValidInt(" Enter User ID to delete: ");
                
                if (targetId != -1) {
                    // جلوگیری از حذف خود ادمین جاری یا ادمین اصلی
                    if (targetId == session.userId) {
                        cout << " [!] Error: You cannot delete your own logged-in account!\n";
                    } else {
                        int targetIndex = -1;
                        for (int i = 0; i < uCount; i++) {
                            if (users[i].id == targetId) {
                                targetIndex = i;
                                break;
                            }
                        }

                        if (targetIndex == -1) {
                            displayStatusMessage(ERR_NOT_FOUND);
                        } else {
                            for (int i = targetIndex; i < uCount - 1; i++) {
                                users[i] = users[i + 1];
                            }
                            uCount--; // کاهش تعداد کل کاربران
                            
                            if (saveAllUsers(users, uCount)) {
                                displayStatusMessage(SUCCESS);
                            } else {
                                cout << " [!] Error: Could not save to file.\n";
                            }
                        }
                    }
                }
            }
            else {
                displayStatusMessage(ERR_INVALID_INPUT);
            }
        } 
        

        // گزینه ۲: مدیریت درس‌ها و کلاس‌ها
        
        else if (choice == 2) {
            cout << " --- Manage Courses & Classes ---\n";
            cout << " [1] Add New Course\n";
            cout << " [2] Add New Class\n";
            int subChoice = getValidInt(" Your choice (1 or 2): ");
            
            if (subChoice == 1) {
                int courseId = getValidInt(" Enter new Course ID: ");
                if (courseId != -1) {
                    Course courses[MAX_COURSES]; int cCount = 0;
                    loadAllCourses(courses, cCount);
                    
                    bool exists = false;
                    for(int i = 0; i < cCount; i++) {
                        if(courses[i].courseId == courseId) { exists = true; break; }
                    }
                    
                    if (exists) displayStatusMessage(ERR_DUPLICATE);
                    else {
                        int units = getValidInt(" Enter course units (e.g., 3): ");
                        if (units > 0 && units <= 4) {
                            bool isCancelled;
                            string title = getValidString(" Enter course title (No spaces): ", TEXT_NO_SPACE, isCancelled);
                            if (!isCancelled) {
                                courses[cCount].courseId = courseId;
                                courses[cCount].units = units;
                                strcpy(courses[cCount].title, title.c_str());
                                if(saveAllCourses(courses, cCount + 1)) displayStatusMessage(SUCCESS);
                            }
                        } else displayStatusMessage(ERR_INVALID_INPUT);
                    }
                }
            } 
            else if (subChoice == 2) {
                int classId = generateClassId(); 
                cout << " [*] Generated Class ID: " << classId << "\n";
                
                int courseId = getValidInt(" Enter Course ID for this class: ");
                int profId = getValidInt(" Enter Professor ID: ");
                int capacity = getValidInt(" Enter class capacity (e.g., 30): ");
                
                if (courseId != -1 && profId != -1 && capacity > 0) {
                    Class classes[MAX_CLASSES]; int clCount = 0;
                    loadAllClasses(classes, clCount);
                    
                    classes[clCount].classId = classId;
                    classes[clCount].courseId = courseId;
                    classes[clCount].profId = profId;
                    classes[clCount].capacity = capacity;
                    
                    if(saveAllClasses(classes, clCount + 1)) displayStatusMessage(SUCCESS);
                } else displayStatusMessage(ERR_INVALID_INPUT);
            } else {
                displayStatusMessage(ERR_INVALID_INPUT);
            }
        }
        

        // گزینه ۳: گزارش ۳ نفر برتر

        else if (choice == 3) {
            User top3[3];
            getTopThreeStudents(top3);
            
            printDivider('=');
            cout << setw(38) << "TOP 3 STUDENTS\n";
            printDivider('=');
            cout << left << setw(10) << "Rank" << setw(15) << "ID" << setw(25) << "Name" << setw(10) << "GPA" << "\n";
            printDivider('-');
            
            for (int i = 0; i < 3; i++) {
                if (top3[i].id != -1 && top3[i].gpa > 0) {
                    cout << left << setw(10) << (i + 1)
                         << setw(15) << top3[i].id
                         << setw(25) << top3[i].name
                         << setw(10) << fixed << setprecision(2) << top3[i].gpa << "\n";
                }
            }
            printDivider('=');
        }
        
        pauseScreen();
    }
}


// 4. تابع ورود و راه‌انداز برنامه 

void showMainMenu(ActiveSession& session) {
    while (true) {
        clearScreen();
        printDivider('=');
        cout << setw(38) << "Binary LMS System" << "\n";
        printDivider('=');
        cout << " [1] Sign In\n";
        cout << " [2] Exit Program\n";
        printDivider('-');

        int choice = getValidInt(" Please select an option (1 or 2): ");

        if (choice == 2 || choice == -1) {
            clearScreen();
            cout << "\n Exiting Binary LMS. Goodbye!\n\n";
            break;
        }

        if (choice == 1) {
            clearScreen();
            printDivider('=');
            cout << setw(35) << "LOGIN SCREEN" << "\n";
            printDivider('=');
            cout << " [ Guide: Press ESC to cancel ]\n\n";

            int userId = getValidInt(" User ID: ");
            if (userId == -1) continue;

            bool isCancelled;
            string passStr = getValidString(" Password: ", PASSWORD, isCancelled);
            if (isCancelled) continue;

            // فاز 1: جایگزینی کدهای آزمایشی با تابع اصلی لاگین امنیت
            StatusCode loginStatus = loginUser(userId, passStr.c_str(), session);

            if (loginStatus == SUCCESS && session.isLoggedIn) {
                displayStatusMessage(SUCCESS);
                pauseScreen();
                
                if (session.role == 'A') showAdminMenu(session);
                else if (session.role == 'P') showProfessorMenu(session);
                else if (session.role == 'S') showStudentMenu(session);
                
            } else {
                displayStatusMessage(loginStatus);
                pauseScreen();
            }
        }
    }
}

void startApplication() {
    // فاز 3: بارگذاری تمام داده‌ها پیش از اجرای برنامه
    User users[MAX_USERS]; int uCount = 0;
    Course courses[MAX_COURSES]; int cCount = 0;
    Class classes[MAX_CLASSES]; int clCount = 0;
    Grade grades[MAX_GRADES]; int gCount = 0;
    
    loadAllUsers(users, uCount);
    loadAllCourses(courses, cCount);
    loadAllClasses(classes, clCount);
    loadAllGrades(grades, gCount);

    // فاز 1: ایجاد ادمین پیش‌فرض در صورت عدم وجود
    createDefaultAdminIfMissing();

    ActiveSession currentSession = {0, ' ', false};
    showMainMenu(currentSession);
}