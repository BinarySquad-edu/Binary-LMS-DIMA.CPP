#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <string>

//تنظیمات حافظه ایستا (مرتضی و ایلیا)
#define MAX_USERS 500
#define MAX_COURSES 50
#define MAX_CLASSES 50
#define MAX_GRADES 500

//کدهای وضعیت و خطاها
enum StatusCode {
    SUCCESS = 0,
    ERR_MAX_UNITS = -1,    // عبور از سقف ۱۸ واحد
    ERR_NOT_FOUND = -2,    // عدم یافت کاربر/درس
    ERR_WRONG_PASS = -3,   // رمز عبور اشتباه
    ERR_DUPLICATE = -4,    // رکورد تکراری
    ERR_INVALID_INPUT = -5 // ورودی نامعتبر
};

// حالت‌های فیلتر ورودی کیبورد
enum InputMode {
    TEXT_NO_SPACE, // متن بدون فاصله (برای نام کاربری)
    NUMERIC_ONLY,  // فقط اعداد صحیح
    PASSWORD,      // رمز عبور (ستاره‌دار)
    FLOAT_ONLY     // اعداد اعشاری (برای معدل و نمره)
};

// ساختارهای داده اصلی
// استفاده از آرایه کاراکتری برای سهولت در خواندن/نوشتن فایل
struct User {
    int id;
    char password[50];
    char name[50];
    char role;         // 'A' Admin, 'P' Professor, 'S' Student
    float gpa;
};

struct Course {
    int courseId;
    char title[50];
    int units;
};

struct Class {
    int classId;
    int courseId;
    int profId;
    int capacity;
};

struct Grade {
    int studentId;
    int classId;
    float score;       // -1 یعنی ثبت نشده
};

// مدیریت سِشِن
struct ActiveSession {
    int userId;
    char role;
    bool isLoggedIn;
};

// توابع مدیریت داده و فایل (مرتضی)
bool loadAllUsers(User users[], int& count);
bool saveAllUsers(const User users[], int count);

bool loadAllCourses(Course courses[], int& count);
bool saveAllCourses(const Course courses[], int count);

bool loadAllClasses(Class classes[], int& count);
bool saveAllClasses(const Class classes[], int count);

bool loadAllGrades(Grade grades[], int& count);
bool saveAllGrades(const Grade grades[], int count);

bool updateGradeInFile(int studentId, int classId, float newScore); // آپدیت سریع نمره

// توابع منطق و هسته برنامه (ایلیا) 
StatusCode enrollStudent(int studentId, int classId);   // بررسی سقف واحد و ثبت
float calculateGPA(int studentId);                      // محاسبه معدل
void getTopThreeStudents(User topThree[3]);             // ۳ نفر برتر سیستم
void getTopThreeInClass(int classId, User topThree[3]); // ۳ نفر برتر کلاس
int generateClassId();                                  // تولید آیدی یکتا

// توابع امنیت و اعتبارسنجی (دینا) 
StatusCode loginUser(int inputId, const char* inputPassword, ActiveSession& session);
void createDefaultAdminIfMissing();                     // ساخت ادمین پیش‌فرض
int getValidInt(const std::string& prompt);             // دریافت ورودی امن عددی
float getValidFloat(const std::string& prompt);
std::string getValidString(const std::string& prompt, InputMode mode, bool& isCancelled);

// توابع رابط کاربری (آهو)
void startApplication();                                // راه‌انداز اصلی برنامه
void showMainMenu(ActiveSession& session);
void showAdminMenu(ActiveSession& session);
void showProfessorMenu(ActiveSession& session);
void showStudentMenu(ActiveSession& session);
void clearScreen();                                     // پاکسازی صفحه کنسول
void pauseScreen();                                     // توقف و انتظار برای فشردن کلید
void printDivider(char symbol = '=', int length = 50);  // چاپ خط جداکننده
void startApplication(); 

bool processShortcut(const std::string& command, ActiveSession& session); // مفسر شورتکات‌ها
void displayStatusMessage(StatusCode code);             // نمایش پیام وضعیت/خطا

#endif // COMMON_H
