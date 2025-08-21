#include "Course.h"
#include "Student.h"
#include <iostream>
#include <string>
#include <vector>
#include <map>
#ifndef DS_ADMIN_H
#define DS_ADMIN_H

using namespace std;

class Admin {
public:
    string Name;
    //bool Aflag;
    string Email, Password, Username;
    Admin(string username, string email, string password);
    Admin();
    void AdminRegister(map<string, string>& Admin_map);
    bool loginA(map<string, string>& Admin_map);
    void AddCourse(map<int, string>& InfCourse, vector<vector<int>>& Graph, vector<vector<int>>& AntiGraph, vector<Course>& Courses);
    void DeleteCourse(map<int, string>& InfCourse, vector<vector<int>>& Graph, vector<vector<int>>& AntiGraph,
        vector<Course>& Courses, vector<Student>& Students);
    void EditCourse(map<int, string>& InfCourse, vector<vector<int>>& Graph, vector<vector<int>>& AntiGraph,
        vector<Course>& Courses, vector<Student>& Students, queue<pair<int, string>>& req);
    void MainScreen(map<int, string>& InfCourse, vector<vector<int>>& Graph, vector<vector<int>>& AntiGraph, vector<Course>& Courses, vector<Student>& Students, queue<pair<int, string>>& req);
    void AssignGrades(map<int, string>& InfCourse, vector<Course>& Courses, vector<Student>& Students);
    void RecieveRequest(queue<pair<int, string>>& req, vector<Student>& Students, map<int, string>& InfCourse);
    void AdminCourseStatistics(vector<Course>& Courses, vector<Student>& Students);

};


#endif //DS_ADMIN_H