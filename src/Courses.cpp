#include "../include/common.h"
#include <fstream>
#include <cstring>
#include <string>

using namespace std;

// ذخیره تمام درس‌ها
bool saveAllCourses(const Course courses[], int count)
{
    ofstream outFile(".../data/Courses.txt", ios::trunc);
    if (!outFile.is_open())
    {
        return false;
    }

    outFile << count << endl;

    // فرمت: courseId units title
    for (int i = 0; i < count; i++)
    {
        outFile << courses[i].courseId << " "
                << courses[i].units << " "
                << courses[i].title << endl;
    }

    outFile.close();
    return true;
}

// لود تمام درس‌ها
bool loadAllCourses(Course courses[], int &count)
{
    ifstream inFile(".../data/Courses.txt");
    if (!inFile.is_open())
    {
        return false;
    }

    // چک کردن فایل خالی
    inFile.seekg(0, ios::end);
    if (inFile.tellg() == 0)
    {
        count = 0;
        inFile.close();
        return true;
    }
    inFile.seekg(0, ios::beg);

    // خواندن تعداد درس‌ها
    if (!(inFile >> count))
    {
        inFile.close();
        return false;
    }
    inFile.ignore(1000, '\n');

    // محدودیت حافظه
    if (count > MAX_COURSES)
    {
        inFile.close();
        return false;
    }

    // خواندن هر درس
    for (int i = 0; i < count; i++)
    {
        // خواندن فیلدهای عددی
        if (!(inFile >> courses[i].courseId >> courses[i].units))
        {
            inFile.close();
            return false;
        }

        // خواندن بقیه خط (عنوان می‌تونه فاصله داشته باشه)
        inFile.ignore(); // نادیده گرفتن یک فاصله

        string title;
        if (!getline(inFile, title))
        {
            inFile.close();
            return false;
        }

        // کپی عنوان به آرایه کاراکتری
        strcpy(courses[i].title, title.c_str());
    }

    inFile.close();
    return true;
}