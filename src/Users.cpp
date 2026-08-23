#include "../include/common.h"
#include <fstream>
#include <cstring>
#include <string>

using namespace std;

// ذخیره تمام کاربران
bool saveAllUsers(const User users[], int count)
{
    ofstream outFile(".../data/Users.txt", ios::trunc);
    if (!outFile.is_open())
    {
        return false;
    }

    outFile << count << endl;

    // فرمت: id password role gpa name
    for (int i = 0; i < count; i++)
    {
        outFile << users[i].id << " "
                << users[i].password << " "
                << users[i].role << " "
                << users[i].gpa << " "
                << users[i].name << endl;
    }

    outFile.close();
    return true;
}

// لود تمام کاربران
bool loadAllUsers(User users[], int &count)
{
    ifstream inFile(".../data/Users.txt");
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

    // خواندن تعداد کاربران
    if (!(inFile >> count))
    {
        inFile.close();
        return false;
    }
    inFile.ignore(1000, '\n'); // پرش از خط اول

    // محدودیت حافظه
    if (count > MAX_USERS)
    {
        inFile.close();
        return false;
    }

    // خواندن هر کاربر
    for (int i = 0; i < count; i++)
    {
        // خواندن فیلدهای عددی و رشته کوتاه
        if (!(inFile >> users[i].id >> users[i].password >> users[i].role >> users[i].gpa))
        {
            inFile.close();
            return false;
        }

        // خواندن بقیه خط (اسم می‌تونه فاصله داشته باشه)
        inFile.ignore(); // نادیده گرفتن یک فاصله بعد از gpa

        string name;
        if (!getline(inFile, name))
        {
            inFile.close();
            return false;
        }

        // کپی اسم به آرایه کاراکتری
        strcpy(users[i].name, name.c_str());
    }

    inFile.close();
    return true;
}