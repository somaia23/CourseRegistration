#include <iostream>
#include <string>
#include <vector>
#include <map>
#ifndef DS_COURSE_H
#define DS_COURSE_H
using namespace std;

class Course {
public:
    static int ID;
    string Name;
    string Description;
    int CreditHours;
    int label;
    Course();

    Course(string Name, string Description, int CreditHours);

    void static ViewAllCourses(map<int, string>& InfCourse, vector<vector<int>>& Graph, vector<Course>& Courses);

    void static HasCycle(vector<vector<int>>& graph, vector<short>& VisitedNode, int Node, bool& Cycle);

    void static CoursesWithHours(int Hours, vector<Course>Courses);

    void static ViewAllCoursesFromFile(vector<vector<int>>& Graph, map<int, string>& InfCourse);

};

#endif //DS_COURSE_H
