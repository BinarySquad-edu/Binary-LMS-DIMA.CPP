#include "../include/common.h"
#include <fstream>

using namespace std;

const char *GRADE_FILE = ".../data/grades.txt";

// ذخیره تمام نمرات در فایل متنی (با فاصله)
bool saveAllGrades(const Grade grades[], int count)
{
    ofstream outFile(GRADE_FILE, ios::trunc);
    if (!outFile.is_open())
    {
        return false;
    }

    // نوشتن تعداد نمرات در خط اول
    outFile << count << endl;

    // نوشتن هر نمره در یک خط با فاصله
    for (int i = 0; i < count; i++)
    {
        outFile << grades[i].studentId << " "
                << grades[i].classId << " "
                << grades[i].score << endl;
    }

    outFile.close();
    return true;
}

// لود تمام نمرات از فایل متنی
bool loadAllGrades(Grade grades[], int &count)
{
    ifstream inFile(GRADE_FILE);
    if (!inFile.is_open())
    {
        return false;
    }

    // چک کردن اینکه فایل خالی نباشه
    inFile.seekg(0, ios::end);
    if (inFile.tellg() == 0)
    {
        count = 0;
        inFile.close();
        return true;
    }
    inFile.seekg(0, ios::beg);

    // خواندن تعداد نمرات از خط اول
    if (!(inFile >> count))
    {
        inFile.close();
        return false;
    }

    // محدودیت حافظه
    if (count > MAX_GRADES)
    {
        inFile.close();
        return false;
    }

    // خواندن مستقیم نمرات
    for (int i = 0; i < count; i++)
    {
        if (!(inFile >> grades[i].studentId >> grades[i].classId >> grades[i].score))
        {
            inFile.close();
            return false; // خطا در خواندن نمره
        }
    }

    inFile.close();
    return true;
}

// آپدیت سریع و مستقیم نمره در فایل
bool updateGradeInFile(int studentId, int classId, float newScore)
{
    Grade grades[MAX_GRADES];
    int count = 0;

    // خواندن کل نمرات موجود از فایل
    if (!loadAllGrades(grades, count))
    {
        return false;
    }

    // پیدا کردن نمره مورد نظر و ویرایش آن
    bool found = false;
    for (int i = 0; i < count; i++)
    {
        if (grades[i].studentId == studentId && grades[i].classId == classId)
        {
            grades[i].score = newScore;
            found = true;
            break;
        }
    }

    // اگر رکورد نمره وجود نداشت، اضافه می‌کنیم
    if (!found)
    {
        if (count < MAX_GRADES)
        {
            grades[count].studentId = studentId;
            grades[count].classId = classId;
            grades[count].score = newScore;
            count++;
            found = true;
        }
        else
        {
            return false;
        }
    }

    // ذخیره مجدد کل آرایه
    return saveAllGrades(grades, count);
}