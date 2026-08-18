#include "../include/common.h"
#include <cstring>

StatusCode enrollStudent(int studentId , int classId) {
    Grade listenomreh[MAX_GRADES];
    Course listedars[MAX_COURSES];
    Class listeclass[MAX_CLASSES];
    int tedadnomreh = 0 , tedaddars = 0 , tedadkelas = 0;        
    if (!loadAllGrades(listenomreh , tedadnomreh) ||
        !loadAllCourses(listedars , tedaddars) ||
        !loadAllClasses(listeclass , tedadkelas)) {
        return ERR_NOT_FOUND;
    }    
    int targetcourse = -1;
    for (int i = 0; i < tedadkelas; i++) {
        if (classId == listeclass[i].classId) {
            targetcourse = listeclass[i].courseId;
            break;
        }
    }
    if (targetcourse == -1) return ERR_NOT_FOUND;    
    
    for (int i = 0; i < tedadnomreh; i++) {
        if (listenomreh[i].classId == classId && listenomreh[i].studentId == studentId) {
            return ERR_DUPLICATE;
        }
    }        
    int newunits = 0;
    for (int i = 0; i < tedaddars; i++) {
        if (listedars[i].courseId == targetcourse) {
            newunits = listedars[i].units;
            break;
        }
    }       
    int sumunits = 0;
    for (int i = 0; i < tedadnomreh; i++) {
        if (studentId == listenomreh[i].studentId) {
            for (int j = 0; j < tedadkelas; j++) {
                if (listeclass[j].classId == listenomreh[i].classId) {
                    for (int k = 0; k < tedaddars; k++) {
                        if (listedars[k].courseId == listeclass[j].courseId) {
                            sumunits += listedars[k].units;
                        }
                    }
                }
            }
        }
    }   
    if (sumunits + newunits > 18) {
        return ERR_MAX_UNITS;
    }        
    listenomreh[tedadnomreh].studentId = studentId;
    listenomreh[tedadnomreh].classId = classId;
    listenomreh[tedadnomreh].score = -1.0f;
    tedadnomreh++;        
    if (saveAllGrades(listenomreh , tedadnomreh)) {
        return SUCCESS;
    }    
    return ERR_INVALID_INPUT;
}
int generateClassId() {
    Class listeclass[MAX_CLASSES];
    int count = 0;    
    if (!loadAllClasses(listeclass , count) || count == 0) {
        return 101;
    }    
    int maxid = 100;
    for (int idx = 0; idx < count; idx++) {
        if (listeclass[idx].classId > maxid) {
            maxid = listeclass[idx].classId;
        }
    }
    return maxid + 1;
}
float calculateGPA(int studentId) {
    Grade listenomreh[MAX_GRADES];
    Course listedars[MAX_COURSES];
    Class listeclass[MAX_CLASSES];    
    int nnomreh = 0 , ndars = 0 , nkelas = 0;      
    loadAllGrades(listenomreh , nnomreh);
    loadAllCourses(listedars , ndars);
    loadAllClasses(listeclass , nkelas);        
    float totalscorezarb = 0.0f;
    int totalvahed = 0;    
    for (int i = 0; i < nnomreh; i++) {
        if (listenomreh[i].score >= 0 && listenomreh[i].studentId == studentId) {          
            int courseid = -1;
            for (int j = 0; j < nkelas; j++) {
                if (listeclass[j].classId == listenomreh[i].classId) {
                    courseid = listeclass[j].courseId;
                    break;
                }
            }            
            if (courseid != -1) {
                for (int k = 0; k < ndars; k++) {
                    if (listedars[k].courseId == courseid) {
                        int u = listedars[k].units;
                        totalscorezarb += (listenomreh[i].score * u);
                        totalvahed += u;
                        break;
                    }
                }
            }
        }
    }    
    if (totalvahed == 0) return 0.0f;    
    float resultgpa = totalscorezarb / totalvahed;    
    User userlist[MAX_USERS];
    int nuser = 0;
    if (loadAllUsers(userlist , nuser)) {
        for (int i = 0; i < nuser; i++) {
            if (studentId == userlist[i].id) {
                userlist[i].gpa = resultgpa;
                saveAllUsers(userlist , nuser);
                break;
            }
        }
    }    
    return resultgpa;
}
void getTopThreeInClass(int classId , User topThree[3]) {
    Grade listenomreh[MAX_GRADES];
    User userlist[MAX_USERS];
    User classstudents[MAX_USERS];    
    int nnomreh = 0 , nuser = 0 , countclassst = 0;

    for (int i = 0; i < 3; i++) {
        topThree[i].id = -1;
        topThree[i].gpa = 0.0f;
    }    
    loadAllGrades(listenomreh , nnomreh);
    loadAllUsers(userlist , nuser);   
    for (int i = 0; i < nnomreh; i++) {
        if (listenomreh[i].classId == classId && listenomreh[i].score >= 0) {
            for (int j = 0; j < nuser; j++) {
                if (userlist[j].id == listenomreh[i].studentId) {
                    User st = userlist[j];
                    st.gpa = listenomreh[i].score;
                    classstudents[countclassst++] = st;
                    break;
                }
            }
        }
    }       
    for (int i = 0; i < countclassst - 1; i++) {
        for (int j = 0; j < countclassst - i - 1; j++) {
            if (classstudents[j].gpa < classstudents[j + 1].gpa) {
                User temp = classstudents[j];
                classstudents[j] = classstudents[j + 1];
                classstudents[j + 1] = temp;
            }
        }
    }        
    for (int i = 0; i < 3 && i < countclassst; i++) {
        topThree[i] = classstudents[i];
    }
}
void getTopThreeStudents(User topThree[3]) {
    User userlist[MAX_USERS];
    User onlystudents[MAX_USERS];
    int nuser = 0 , stcount = 0;   

    for (int i = 0; i < 3; i++) {
        topThree[i].id = -1;
        topThree[i].gpa = 0.0f;
    }   
    if (!loadAllUsers(userlist , nuser)) return;
    
    for (int i = 0; i < nuser; i++) {
        if (userlist[i].role == 'S') {
            userlist[i].gpa = calculateGPA(userlist[i].id);
            onlystudents[stcount++] = userlist[i];
        }
    }       
    for (int i = 0; i < stcount - 1; i++) {
        for (int j = 0; j < stcount - i - 1; j++) {
            if (onlystudents[j].gpa < onlystudents[j + 1].gpa) {
                User tmp = onlystudents[j];
                onlystudents[j] = onlystudents[j + 1];
                onlystudents[j + 1] = tmp;
            }
        }
    }        
    for (int i =0; i < 3 && i < stcount; i++) {
        topThree[i] = onlystudents[i];
    }
}
