#ifndef STUDENT_H
#define STUDENT_H
#include<iostream>
#include<string>
#include<vector>
#include <map>
#include "Course.h"

#include<queue>

using namespace std;

class Student {
public:
    //map<int, bool>existCourses;
    string Email, Password, Username;
    int Level;
    int label;
    vector<float> grade;// grade = -2 >= notRegestered, grade= -1 >= Regestered but wait a grade , grade>=0 && grade<60 => failed
    static int ID;
    Student();
    Student(string username, string email, string password, int level, int lable);

    void StudentRegister(vector<Student>& Students, map<string, string>& Student_map);

    int loginS(map<string, string>& Student_map, vector<Student>& Students);

    static void MainScreen(map<int, string>& InfCourse, vector<vector<int>>& Graph, vector<vector<int>>& AntiGraph,
        vector<Course>& Courses, Student& student, queue<pair<int, string>>& req, vector<Student>& Students);

    bool CheckPrerequisites(int ID, vector<vector<int>> Graph, Student student);

    void Addcourse(map<int, string> InfCourse, vector<vector<int>> Graph, vector<Course>& Courses, Student& student);

    void ViewGrades(map<int, string> InfCourse, Student student);
    void ViewProfile(Student student);
    void ViewAvailableCourses(vector<vector<int>> AntiGraph, Student student, vector<Course>& Courses, vector<vector<int>> Graph, map<int, string> InfCourse);
    void WithdrawCourse(Student& Students, queue<pair<int, string>>& req, vector<Course>& Courses, map<int, string>& InfCourse);
    void MakeReport(map<int, string>& InfCourse, Student& student);
};


#endif //STUDENT_H