#include <iostream>
#include <iomanip>
#include <string>
#include <conio.h>
#include <cstdlib>
#include <cstring>
#include "../include/common.h"
#include "../include/colors.h"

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
    cout << YELLOW << "\n [ Press any key to continue... ]" << RESET;
    _getch();
}

void printDivider(char symbol, int length) {
    cout << CYAN << string(length, symbol) << RESET << "\n";
}

void displayStatusMessage(StatusCode code) {
    cout << "\n"; 
    printDivider('*', 50);
    switch (code) {
        case SUCCESS:
            cout << GREEN << BOLD << " [*] Operation completed successfully." << RESET << "\n";
            break;
        case ERR_MAX_UNITS:
            cout << RED << BOLD << " [!] Error: Maximum allowed units (18 units) reached." << RESET << "\n";
            break;
        case ERR_NOT_FOUND:
            cout << RED << BOLD << " [!] Error: User or record not found in the system." << RESET << "\n";
            break;
        case ERR_WRONG_PASS:
            cout << RED << BOLD << " [!] Error: Incorrect password or user ID." << RESET << "\n";
            break;
        case ERR_DUPLICATE:
            cout << RED << BOLD << " [!] Error: Duplicate record! (Already registered)." << RESET << "\n";
            break;
        case ERR_INVALID_INPUT:
            cout << RED << BOLD << " [!] Error: Invalid input. Please try again." << RESET << "\n";
            break;
        default:
            cout << RED << BOLD << " [!] An unknown error occurred." << RESET << "\n";
            break;
    }
    printDivider('*', 50);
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
        cout << RED << "\n [!] Error: Please enter a valid integer.\n" << RESET;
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
        cout << RED << "\n [!] Error: Please enter a valid float number.\n" << RESET;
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
        cout << string(10, ' ') << BOLD << CYAN << "Student Dashboard | " << RESET << "User ID: " << YELLOW << session.userId << RESET << "\n";
        printDivider('=');
        cout << "  [1] View offered courses\n";
        cout << "  [2] Enroll in a course (Max 18 Units)\n";
        cout << "  [3] View my classes (Grades, Classmates, Professor)\n";
        cout << "  [4] View Top 3 Students\n";
        cout << "  [5] Logout\n";
        printDivider('-');

        int choice = getValidInt(string(YELLOW) + "  Your choice (1 to 5 | ESC to exit): " + string(RESET));

        if (choice == 5 || choice == -1) {
            session.isLoggedIn = false;
            break;
        }

        clearScreen();
        
        // --- گزینه ۱: مشاهده لیست کلاس‌های ارائه شده ---
        if (choice == 1) {
            cout << BOLD << CYAN << right << setw(38) << "--- Offered Classes ---\n\n" << RESET;
            
            Class classes[MAX_CLASSES]; int clCount = 0;
            Course courses[MAX_COURSES]; int cCount = 0;
            
            loadAllClasses(classes, clCount);
            loadAllCourses(courses, cCount);
            
            printDivider('=');
            cout << YELLOW << "  " << left << setw(10) << "Class ID" << setw(20) << "Course Name" 
                 << setw(8) << "Units" << setw(10) << "Prof ID" << RESET << "\n";
            printDivider('-');
            
            bool hasClasses = false;
            for(int i = 0; i < clCount; i++) {
                hasClasses = true;
                
                string courseTitle = "Unknown";
                int courseUnits = 0;
                for(int j = 0; j < cCount; j++) {
                    if(courses[j].courseId == classes[i].courseId) {
                        courseTitle = courses[j].title;
                        courseUnits = courses[j].units;
                        break;
                    }
                }
                
                cout << "  " << left << setw(10) << classes[i].classId 
                     << setw(20) << courseTitle 
                     << GREEN << setw(8) << courseUnits << RESET
                     << setw(10) << classes[i].profId << "\n";
            }
            if(!hasClasses) cout << "  No classes are currently offered.\n";
            printDivider('=');
        }
        
        // --- گزینه ۲: اخذ درس ---
        else if (choice == 2) {
            cout << BOLD << CYAN << right << setw(37) << "--- Course Enrollment ---\n\n" << RESET;
            int classId = getValidInt(" Enter Class ID to enroll: ");
            if (classId != -1) {
                displayStatusMessage(enrollStudent(session.userId, classId));
            }
        } 
        
        // --- گزینه ۳: مشاهده جامع کلاس‌ها (نمره، استاد، همکلاسی‌ها) ---
        else if (choice == 3) {
            cout << BOLD << CYAN << right << setw(40) << "--- My Enrolled Classes ---\n\n" << RESET;
            
            Grade grades[MAX_GRADES]; int gCount = 0;
            Class classes[MAX_CLASSES]; int clCount = 0;
            Course courses[MAX_COURSES]; int cCount = 0;
            User users[MAX_USERS]; int uCount = 0;
            
            loadAllGrades(grades, gCount);
            loadAllClasses(classes, clCount);
            loadAllCourses(courses, cCount);
            loadAllUsers(users, uCount);

            float gpa = calculateGPA(session.userId);
            bool hasGrades = false;

            printDivider('=');
            for(int i = 0; i < gCount; i++) {
                if(grades[i].studentId == session.userId) {
                    hasGrades = true;
                    int currentClassId = grades[i].classId;
                    float score = grades[i].score;
                    
                    // پیدا کردن اطلاعات کلاس و درس
                    int profId = -1, courseId = -1;
                    for(int c = 0; c < clCount; c++) {
                        if(classes[c].classId == currentClassId) {
                            profId = classes[c].profId;
                            courseId = classes[c].courseId;
                            break;
                        }
                    }
                    
                    string courseName = "Unknown";
                    int units = 0;
                    for(int c = 0; c < cCount; c++) {
                        if(courses[c].courseId == courseId) {
                            courseName = courses[c].title;
                            units = courses[c].units;
                            break;
                        }
                    }
                    
                    // پیدا کردن نام استاد
                    string profName = "Unknown";
                    for(int u = 0; u < uCount; u++) {
                        if(users[u].id == profId) {
                            profName = users[u].name;
                            break;
                        }
                    }
                    
                    // چاپ اطلاعات درس و استاد
                    cout << YELLOW << " Class ID: " << RESET << currentClassId 
                         << YELLOW << " | Course: " << RESET << courseName 
                         << YELLOW << " | Units: " << RESET << units << "\n";
                    cout << YELLOW << " Professor: " << RESET << profName 
                         << YELLOW << " | My Score: " << GREEN << (score >= 0 ? to_string(score).substr(0,5) : "Not Graded") << RESET << "\n";
                    
                    // پیدا کردن همکلاسی‌ها
                    cout << YELLOW << " Classmates: " << RESET;
                    bool hasClassmate = false;
                    for(int j = 0; j < gCount; j++) {
                        if(grades[j].classId == currentClassId && grades[j].studentId != session.userId) {
                            for(int u = 0; u < uCount; u++) {
                                if(users[u].id == grades[j].studentId) {
                                    if (hasClassmate) cout << ", "; 
                                    cout << users[u].name;
                                    hasClassmate = true;
                                    break;
                                }
                            }
                        }
                    }
                    if(!hasClassmate) cout << "None";
                    cout << "\n";
                    printDivider('-');
                }
            }
            
            if(!hasGrades) {
                cout << "  No courses enrolled yet.\n";
                printDivider('-');
            }
            
            // چاپ معدل کل
            cout << string(17, ' ') << BOLD << "Total GPA: " << GREEN << fixed << setprecision(2) << gpa << RESET << "\n";
            printDivider('=');
        }
        
        // --- گزینه ۴: گزارش ۳ نفر برتر ---
        else if (choice == 4) {
            User top3[3];
            getTopThreeStudents(top3);
            
            printDivider('=');
            cout << BOLD << CYAN << right << setw(32) << "TOP 3 STUDENTS" << RESET << "\n";
            printDivider('=');
            
            cout << YELLOW << "  " << left << setw(6) << "Rank" << setw(12) << "ID" << setw(22) << "Name" << setw(8) << "GPA" << RESET << "\n";
            printDivider('-');
            
            for (int i = 0; i < 3; i++) {
                if (top3[i].id != -1 && top3[i].gpa > 0) {
                    cout << "  " << left << setw(6) << (i + 1)
                         << setw(12) << top3[i].id
                         << setw(22) << top3[i].name
                         << GREEN << setw(8) << fixed << setprecision(2) << top3[i].gpa << RESET << "\n";
                }
            }
            printDivider('=');
        }
        
        else {
            displayStatusMessage(ERR_INVALID_INPUT);
        }
        
        pauseScreen();
    }
}

void showProfessorMenu(ActiveSession& session) {
    while (session.isLoggedIn) {
        clearScreen();
        printDivider('=');
        cout << string(11, ' ') << BOLD << CYAN << "Professor Panel | " << RESET << "User ID: " << YELLOW << session.userId << RESET << "\n";
        printDivider('=');
        cout << "  [1] View assigned classes\n";
        cout << "  [2] Manage class grades (View & Edit)\n";
        cout << "  [3] View Top 3 Students\n";
        cout << "  [4] Logout\n";
        printDivider('-');

        int choice = getValidInt(string(YELLOW) + "  Your choice (1 to 4 | ESC to exit): " + string(RESET));

        if (choice == 4 || choice == -1) {
            session.isLoggedIn = false;
            break;
        }

        clearScreen();
        
        // --- گزینه ۱: مشاهده کلاس‌های استاد ---
        if (choice == 1) {
            cout << BOLD << CYAN << right << setw(40) << "--- Your Assigned Classes ---\n\n" << RESET;
            
            Class classes[MAX_CLASSES]; int clCount = 0;
            Course courses[MAX_COURSES]; int cCount = 0;
            
            loadAllClasses(classes, clCount);
            loadAllCourses(courses, cCount);
            
            printDivider('=');
            cout << YELLOW << "  " << left << setw(15) << "Class ID" << setw(15) << "Course ID" 
                 << setw(25) << "Course Name" << setw(10) << "Capacity" << RESET << "\n";
            printDivider('-');
            
            bool hasClasses = false;
            for(int i = 0; i < clCount; i++) {
                if(classes[i].profId == session.userId) { 
                    hasClasses = true;
                    string courseTitle = "Unknown";
                    for(int j = 0; j < cCount; j++) {
                        if(courses[j].courseId == classes[i].courseId) {
                            courseTitle = courses[j].title;
                            break;
                        }
                    }
                    cout << "  " << left << setw(15) << classes[i].classId 
                         << setw(15) << classes[i].courseId 
                         << setw(25) << courseTitle 
                         << GREEN << setw(10) << classes[i].capacity << RESET << "\n";
                }
            }
            if(!hasClasses) cout << "  You have no classes assigned yet.\n";
            printDivider('=');
        } 
        
        // --- گزینه ۲: مدیریت نمرات و مشاهده دانشجویان هر کلاس ---
        else if (choice == 2) {
            cout << BOLD << CYAN << right << setw(38) << "--- Manage Class Grades ---\n\n" << RESET;
            int classId = getValidInt(" Enter Class ID to manage: ");
            
            if (classId != -1) {
                // بررسی اینکه آیا این کلاس متعلق به این استاد است یا خیر
                Class classes[MAX_CLASSES]; int clCount = 0;
                loadAllClasses(classes, clCount);
                bool isProfClass = false;
                
                for (int i = 0; i < clCount; i++) {
                    if (classes[i].classId == classId && classes[i].profId == session.userId) {
                        isProfClass = true; 
                        break;
                    }
                }

                if (!isProfClass) {
                    cout << RED << BOLD << " [!] Error: This class does not exist or is not assigned to you.\n" << RESET;
                } else {
                    Grade grades[MAX_GRADES]; int gCount = 0;
                    User users[MAX_USERS]; int uCount = 0;
                    loadAllGrades(grades, gCount);
                    loadAllUsers(users, uCount);

                    printDivider('=');
                    cout << YELLOW << "  " << left << setw(15) << "Student ID" << setw(25) << "Name" << setw(10) << "Score" << RESET << "\n";
                    printDivider('-');

                    bool hasStudents = false;
                    for (int i = 0; i < gCount; i++) {
                        if (grades[i].classId == classId) {
                            hasStudents = true;
                            string studentName = "Unknown";
                            for (int j = 0; j < uCount; j++) {
                                if (users[j].id == grades[i].studentId) {
                                    studentName = users[j].name; 
                                    break;
                                }
                            }
                            cout << "  " << left << setw(15) << grades[i].studentId
                                 << setw(25) << studentName
                                 << GREEN << setw(10) << (grades[i].score >= 0 ? to_string(grades[i].score).substr(0,5) : "Not Graded") << RESET << "\n";
                        }
                    }
                    printDivider('=');

                    if (!hasStudents) {
                        cout << "  No students enrolled in this class yet.\n";
                    } else {
                        cout << "\n";
                        int studentId = getValidInt(" Enter Student ID to submit/edit grade (or 0 to cancel): ");
                        if (studentId > 0) {
                        
                            bool studentInClass = false;
                            for (int i = 0; i < gCount; i++) {
                                if (grades[i].classId == classId && grades[i].studentId == studentId) {
                                    studentInClass = true; 
                                    break;
                                }
                            }
                            
                            if (!studentInClass) {
                                cout << RED << BOLD << " [!] Error: Student not found in this class.\n" << RESET;
                            } else {
                                float score = getValidFloat(" Enter Score (0 to 20): ");
                                if (score >= 0 && score <= 20) {
                                    if (updateGradeInFile(studentId, classId, score)) {
                                        displayStatusMessage(SUCCESS);
                                    } else {
                                        displayStatusMessage(ERR_NOT_FOUND);
                                    }
                                } else {
                                    displayStatusMessage(ERR_INVALID_INPUT);
                                }
                            }
                        }
                    }
                }
            }
        } 
        
        // --- گزینه ۳: گزارش ۳ نفر برتر ---
        else if (choice == 3) {
            User top3[3];
            getTopThreeStudents(top3);
            
            printDivider('=');
            cout << BOLD << CYAN << right << setw(32) << "TOP 3 STUDENTS" << RESET << "\n";
            printDivider('=');
            
            cout << YELLOW << "  " << left << setw(6) << "Rank" << setw(12) << "ID" << setw(22) << "Name" << setw(8) << "GPA" << RESET << "\n";
            printDivider('-');
            
            for (int i = 0; i < 3; i++) {
                if (top3[i].id != -1 && top3[i].gpa > 0) {
                    cout << "  " << left << setw(6) << (i + 1)
                         << setw(12) << top3[i].id
                         << setw(22) << top3[i].name
                         << GREEN << setw(8) << fixed << setprecision(2) << top3[i].gpa << RESET << "\n";
                }
            }
            printDivider('=');
        }
        
        else {
            displayStatusMessage(ERR_INVALID_INPUT);
        }
        
        pauseScreen();
    }
}

void showAdminMenu(ActiveSession& session) {
    while (session.isLoggedIn) {
        clearScreen();
        printDivider('=');
        cout << BOLD << CYAN << right << setw(30) << "ADMIN PANEL" << RESET << "\n";
        printDivider('=');
        cout << "  [1] Manage Users (Add / Edit / Delete)\n";
        cout << "  [2] Manage Courses & Classes\n";
        cout << "  [3] View Top 3 Students\n";
        cout << "  [4] View All Students & GPAs\n";
        cout << "  [5] Logout\n";
        printDivider('-');

        int choice = getValidInt(string(YELLOW) + "  Your choice (1 to 5 | ESC to exit): " + string(RESET));

        if (choice == 5 || choice == -1) {
            session.isLoggedIn = false;
            break;
        }

        clearScreen();
        
        // --- گزینه ۱: مدیریت جامع کاربران ---
        if (choice == 1) {
            cout << BOLD << CYAN << right << setw(36) << "--- User Management ---\n" << RESET;
            cout << "  [1] Add New User\n";
            cout << "  [2] Edit Existing User\n";
            cout << "  [3] Delete User\n";
            printDivider('-');
            
            int userChoice = getValidInt(string(YELLOW) + "  Select an action (1 to 3): " + string(RESET));
            clearScreen();

            User users[MAX_USERS];
            int uCount = 0;
            loadAllUsers(users, uCount);

            // ۱. افزودن کاربر جدید
            if (userChoice == 1) {
                cout << BOLD << CYAN << right << setw(35) << "--- Add New User ---\n\n" << RESET;
                int newId = getValidInt(" Enter new user ID: ");
                
                if (newId != -1) {
                    bool exists = false;
                    for (int i = 0; i < uCount; i++) {
                        if (users[i].id == newId) { exists = true; break; }
                    }

                    if (exists) {
                        displayStatusMessage(ERR_DUPLICATE);
                    } else if (uCount >= MAX_USERS) {
                        cout << RED << BOLD << " [!] Error: Maximum user capacity reached.\n" << RESET;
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
                                        else cout << RED << BOLD << " [!] Error: Could not save to file.\n" << RESET;
                                    } else displayStatusMessage(ERR_INVALID_INPUT);
                                }
                            }
                        }
                    }
                }
            }
            // ۲. ویرایش کاربر موجود
            else if (userChoice == 2) {
                cout << BOLD << CYAN << right << setw(33) << "--- Edit User ---\n\n" << RESET;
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
                        cout << "\n Current info: Name: " << GREEN << users[targetIndex].name << RESET 
                             << " | Role: " << GREEN << users[targetIndex].role << RESET << "\n";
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
                                        else cout << RED << BOLD << " [!] Error: Could not save to file.\n" << RESET;
                                    } else displayStatusMessage(ERR_INVALID_INPUT);
                                }
                            }
                        }
                    }
                }
            }
            // ۳. حذف کاربر
            else if (userChoice == 3) {
                cout << BOLD << CYAN << right << setw(34) << "--- Delete User ---\n\n" << RESET;
                int targetId = getValidInt(" Enter User ID to delete: ");
                
                if (targetId != -1) {
                    if (targetId == session.userId) {
                        cout << RED << BOLD << " [!] Error: You cannot delete your own logged-in account!\n" << RESET;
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
                            uCount--;
                            
                            if (saveAllUsers(users, uCount)) {
                                displayStatusMessage(SUCCESS);
                            } else {
                                cout << RED << BOLD << " [!] Error: Could not save to file.\n" << RESET;
                            }
                        }
                    }
                }
            }
            else {
                displayStatusMessage(ERR_INVALID_INPUT);
            }
        } 
        
        // --- گزینه ۲: مدیریت درس‌ها و کلاس‌ها ---
        else if (choice == 2) {
            cout << BOLD << CYAN << right << setw(41) << "--- Manage Courses & Classes ---\n" << RESET;
            cout << "  [1] Course Management (Add / Edit / Delete)\n";
            cout << "  [2] Class Management (Add / Edit / Delete)\n";
            int subChoice = getValidInt(string(YELLOW) + "  Your choice (1 or 2): " + string(RESET));
            cout << "\n";
            
            // --- مدیریت دروس ---
            if (subChoice == 1) {
                cout << BOLD << CYAN << right << setw(36) << "--- Course Management ---\n" << RESET;
                cout << "  [1] Add New Course\n";
                cout << "  [2] Edit Existing Course\n";
                cout << "  [3] Delete Course\n";
                int action = getValidInt(string(YELLOW) + "  Select an action (1 to 3): " + string(RESET));
                
                Course courses[MAX_COURSES]; int cCount = 0;
                loadAllCourses(courses, cCount);
                
                if (action == 1) { 
                    int courseId = getValidInt(" Enter new Course ID: ");
                    if (courseId != -1) {
                        bool exists = false;
                        for(int i = 0; i < cCount; i++) {
                            if(courses[i].courseId == courseId) { exists = true; break; }
                        }
                        if (exists) displayStatusMessage(ERR_DUPLICATE);
                        else if (cCount >= MAX_COURSES) cout << RED << BOLD << " [!] Error: Maximum courses reached.\n" << RESET;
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
                } else if (action == 2) { 
                    int courseId = getValidInt(" Enter Course ID to edit: ");
                    if (courseId != -1) {
                        int index = -1;
                        for (int i = 0; i < cCount; i++) {
                            if (courses[i].courseId == courseId) { index = i; break; }
                        }
                        if (index == -1) displayStatusMessage(ERR_NOT_FOUND);
                        else {
                            cout << "\n Current info: Title: " << GREEN << courses[index].title << RESET 
                                 << " | Units: " << GREEN << courses[index].units << RESET << "\n";
                            printDivider('-');
                            
                            int units = getValidInt(" Enter new course units (1 to 4): ");
                            if (units > 0 && units <= 4) {
                                bool isCancelled;
                                string title = getValidString(" Enter new course title (No spaces): ", TEXT_NO_SPACE, isCancelled);
                                if (!isCancelled) {
                                    courses[index].units = units;
                                    strcpy(courses[index].title, title.c_str());
                                    if(saveAllCourses(courses, cCount)) displayStatusMessage(SUCCESS);
                                }
                            } else displayStatusMessage(ERR_INVALID_INPUT);
                        }
                    }
                } else if (action == 3) { 
                    int courseId = getValidInt(" Enter Course ID to delete: ");
                    if (courseId != -1) {
                        int index = -1;
                        for (int i = 0; i < cCount; i++) {
                            if (courses[i].courseId == courseId) { index = i; break; }
                        }
                        if (index == -1) displayStatusMessage(ERR_NOT_FOUND);
                        else {
                            for (int i = index; i < cCount - 1; i++) {
                                courses[i] = courses[i + 1];
                            }
                            cCount--;
                            if (saveAllCourses(courses, cCount)) displayStatusMessage(SUCCESS);
                        }
                    }
                } else displayStatusMessage(ERR_INVALID_INPUT);
            } 
            // --- مدیریت کلاس‌ها ---
            else if (subChoice == 2) {
                cout << BOLD << CYAN << right << setw(35) << "--- Class Management ---\n" << RESET;
                cout << "  [1] Add New Class\n";
                cout << "  [2] Edit Existing Class\n";
                cout << "  [3] Delete Class\n";
                int action = getValidInt(string(YELLOW) + "  Select an action (1 to 3): " + string(RESET));
                
                Class classes[MAX_CLASSES]; int clCount = 0;
                loadAllClasses(classes, clCount);

                if (action == 1) { 
                    int classId = generateClassId(); 
                    cout << GREEN << BOLD << " [*] Generated Class ID: " << classId << "\n" << RESET;
                    
                    int courseId = getValidInt(" Enter Course ID for this class: ");
                    int profId = getValidInt(" Enter Professor ID: ");
                    int capacity = getValidInt(" Enter class capacity (e.g., 30): ");
                    
                    if (courseId != -1 && profId != -1 && capacity > 0) {
                        if (clCount >= MAX_CLASSES) cout << RED << BOLD << " [!] Error: Maximum classes reached.\n" << RESET;
                        else {
                            classes[clCount].classId = classId;
                            classes[clCount].courseId = courseId;
                            classes[clCount].profId = profId;
                            classes[clCount].capacity = capacity;
                            if(saveAllClasses(classes, clCount + 1)) displayStatusMessage(SUCCESS);
                        }
                    } else displayStatusMessage(ERR_INVALID_INPUT);
                } else if (action == 2) { 
                    int classId = getValidInt(" Enter Class ID to edit: ");
                    if (classId != -1) {
                        int index = -1;
                        for (int i = 0; i < clCount; i++) {
                            if (classes[i].classId == classId) { index = i; break; }
                        }
                        if (index == -1) displayStatusMessage(ERR_NOT_FOUND);
                        else {
                            cout << "\n Current info: Course ID: " << GREEN << classes[index].courseId << RESET 
                                 << " | Prof ID: " << GREEN << classes[index].profId << RESET 
                                 << " | Capacity: " << GREEN << classes[index].capacity << RESET << "\n";
                            printDivider('-');
                            
                            int courseId = getValidInt(" Enter new Course ID: ");
                            int profId = getValidInt(" Enter new Professor ID: ");
                            int capacity = getValidInt(" Enter new capacity: ");
                            
                            if (courseId != -1 && profId != -1 && capacity > 0) {
                                classes[index].courseId = courseId;
                                classes[index].profId = profId;
                                classes[index].capacity = capacity;
                                if(saveAllClasses(classes, clCount)) displayStatusMessage(SUCCESS);
                            } else displayStatusMessage(ERR_INVALID_INPUT);
                        }
                    }
                } else if (action == 3) { 
                    int classId = getValidInt(" Enter Class ID to delete: ");
                    if (classId != -1) {
                        int index = -1;
                        for (int i = 0; i < clCount; i++) {
                            if (classes[i].classId == classId) { index = i; break; }
                        }
                        if (index == -1) displayStatusMessage(ERR_NOT_FOUND);
                        else {
                            for (int i = index; i < clCount - 1; i++) {
                                classes[i] = classes[i + 1];
                            }
                            clCount--;
                            if (saveAllClasses(classes, clCount)) displayStatusMessage(SUCCESS);
                        }
                    }
                } else displayStatusMessage(ERR_INVALID_INPUT);
            } else {
                displayStatusMessage(ERR_INVALID_INPUT);
            }
        }
        
        // --- گزینه ۳: گزارش ۳ نفر برتر ---
        else if (choice == 3) {
            User top3[3];
            getTopThreeStudents(top3);
            
            printDivider('=');
            cout << BOLD << CYAN << right << setw(32) << "TOP 3 STUDENTS" << RESET << "\n";
            printDivider('=');
            
            cout << YELLOW << "  " << left << setw(6) << "Rank" << setw(12) << "ID" << setw(22) << "Name" << setw(8) << "GPA" << RESET << "\n";
            printDivider('-');
            
            for (int i = 0; i < 3; i++) {
                if (top3[i].id != -1 && top3[i].gpa > 0) {
                    cout << "  " << left << setw(6) << (i + 1)
                         << setw(12) << top3[i].id
                         << setw(22) << top3[i].name
                         << GREEN << setw(8) << fixed << setprecision(2) << top3[i].gpa << RESET << "\n";
                }
            }
            printDivider('=');
        }

        // --- گزینه ۴: مشاهده تمامی دانشجویان و معدل آن‌ها ---
        else if (choice == 4) {
            cout << BOLD << CYAN << right << setw(39) << "--- All Students & GPAs ---\n\n" << RESET;
            
            User users[MAX_USERS];
            int uCount = 0;
            loadAllUsers(users, uCount);
            
            printDivider('=');
            cout << YELLOW << "  " << left << setw(15) << "Student ID" << setw(25) << "Name" << setw(10) << "GPA" << RESET << "\n";
            printDivider('-');
            
            bool hasStudents = false;
            for (int i = 0; i < uCount; i++) {
                if (users[i].role == 'S' || users[i].role == 's') {
                    hasStudents = true;
                    // محاسبه زنده و دقیق معدل دانشجو از طریق فایل نمرات
                    float currentGPA = calculateGPA(users[i].id);
                    
                    cout << "  " << left << setw(15) << users[i].id
                         << setw(25) << users[i].name
                         << GREEN << setw(10) << fixed << setprecision(2) << currentGPA << RESET << "\n";
                }
            }
            
            if (!hasStudents) {
                cout << "  No students registered in the system.\n";
            }
            printDivider('=');
        }
        
        else {
            displayStatusMessage(ERR_INVALID_INPUT);
        }
        
        pauseScreen();
    }
}


// 4. تابع ورود و راه‌انداز برنامه 

void showMainMenu(ActiveSession& session) {
    while (true) {
        clearScreen();
        printDivider('=');
        cout << BOLD << MAGENTA << right << setw(33) << "Binary LMS System" << RESET << "\n";
        printDivider('=');
        cout << "  [1] Sign In\n";
        cout << "  [2] Exit Program\n";
        printDivider('-');

        int choice = getValidInt(string(YELLOW) + "  Please select an option (1 or 2): " + string(RESET));

        if (choice == 2 || choice == -1) {
            clearScreen();
            cout << GREEN << BOLD << "\n Exiting Binary LMS. Goodbye!\n\n" << RESET;
            break;
        }

        if (choice == 1) {
            clearScreen();
            printDivider('=');
            cout << BOLD << CYAN << right << setw(31) << "LOGIN SCREEN" << RESET << "\n";
            printDivider('=');
            cout << YELLOW << "  [ Guide: Press ESC to cancel ]\n\n" << RESET;

            int userId = getValidInt("  User ID: ");
            if (userId == -1) continue;

            bool isCancelled;
            string passStr = getValidString("  Password: ", PASSWORD, isCancelled);
            if (isCancelled) continue;

            StatusCode loginStatus = loginUser(userId, passStr.c_str(), session);

            if (loginStatus == SUCCESS && session.isLoggedIn) {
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
    User users[MAX_USERS]; int uCount = 0;
    Course courses[MAX_COURSES]; int cCount = 0;
    Class classes[MAX_CLASSES]; int clCount = 0;
    Grade grades[MAX_GRADES]; int gCount = 0;
    
    loadAllUsers(users, uCount);
    loadAllCourses(courses, cCount);
    loadAllClasses(classes, clCount);
    loadAllGrades(grades, gCount);

    createDefaultAdminIfMissing();

    ActiveSession currentSession = {0, ' ', false};
    showMainMenu(currentSession);
}