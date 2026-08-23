#include "../include/common.h"
#include <fstream>

using namespace std;

bool saveAllClasses(const Class classes[], int count)
{
    ofstream outFile(".../data/classes.txt", ios::trunc);
    if (!outFile.is_open())
    {
        return false;
    }

    outFile << count << endl;

    // فرمت: classId courseId profId capacity
    for (int i = 0; i < count; i++)
    {
        outFile << classes[i].classId << " "
                << classes[i].courseId << " "
                << classes[i].profId << " "
                << classes[i].capacity << endl;
    }

    outFile.close();
    return true;
}

bool loadAllClasses(Class classes[], int &count)
{
    ifstream inFile(".../data/classes.txt");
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

    // خواندن تعداد کلاس‌ها
    if (!(inFile >> count))
    {
        inFile.close();
        return false;
    }

    // محدودیت حافظه
    if (count > MAX_CLASSES)
    {
        inFile.close();
        return false;
    }

    // خواندن مستقیم کلاس‌ها
    for (int i = 0; i < count; i++)
    {
        if (!(inFile >> classes[i].classId >> classes[i].courseId >> classes[i].profId >> classes[i].capacity))
        {
            inFile.close();
            return false;
        }
    }

    inFile.close();
    return true;
}