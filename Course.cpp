#include "Admin.h"
#include "Validation.h"
#include "Student.h"
#include "Course.h"
#include"Colors.h"
#include "CourseCSVManager.h"
using namespace std;
int Course::ID = 0;

Course::Course() {

}

Course::Course(string name, string description, int creditHours) {
    ID++;
    Name = name;
    Description = description;
    CreditHours = creditHours;
    label = ID;
}


void Course::ViewAllCourses(map<int, string>& InfCourse, vector<vector<int>>& Graph, vector<Course>& Courses) {
    //Courses.clear();
    //InfCourse.clear();
    //Graph.assign(1000, {});

    vector<vector<int>> AntiGraph(1000);
 //   CourseCSVManager::loadCoursesFromCSV(Courses, InfCourse, Graph, AntiGraph);

    if (Courses.empty()) {
        cout << Colors::Yellow << "There are no available courses right now!" << Colors::Reset << endl;
        return;
    }

    for (const Course& course : Courses) {
        int id = course.label;
        if (InfCourse[id].empty()) continue;

        cout << Colors::BrightCyan << "Course: " << InfCourse[id] << Colors::Reset << endl;
        cout << Colors::Cyan << "Description: " << course.Description << Colors::Reset << endl;

        cout << Colors::Magenta << "Prerequisites: " << Colors::Reset;

        if (Graph[id].empty()) {
            cout << Colors::Yellow << "This course is independent and does not require any prerequisite courses." << Colors::Reset;
        }
        else {
            for (int pre : Graph[id]) {
                cout << Colors::BrightCyan << InfCourse[pre] << " " << Colors::Reset;
            }
        }

        cout << endl << endl;
    }

}


void Course::HasCycle(vector<vector<int>>& graph, vector<short> &VisitedNode, int Node, bool& Cycle) {
    VisitedNode[Node] = 1;
    for (auto Child : graph[Node]) {
        if (!VisitedNode[Child])
            HasCycle(graph, VisitedNode, Child, Cycle);
        else if (VisitedNode[Child] == 1)
            Cycle = true;
    }
    VisitedNode[Node] = 2;
}

void Course::CoursesWithHours(int Hours, vector<Course>Courses) {

    bool notexist = 1;
    for (auto course : Courses) {
        if (Hours == course.CreditHours) {
            notexist = 0;
        }
    }
    if (notexist) {
        cout << Colors::BrightRed << "No course is available with " << Hours << " hours!" << Colors::Reset << endl;
        return;
    }
    cout << Colors::BrightCyan << "The courses with " << Hours << " hours are:" << Colors::Reset << endl;

    for (auto course : Courses) {
        if (Hours == course.CreditHours) {
            cout << course.Name << endl;
        }
    }
}
