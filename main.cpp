#include "Admin.h"
#include "Validation.h"
#include "Student.h"
#include "Course.h"
#include "csvhandler.h"
#include "CourseCSVManager.h"
#include "Colors.h"
using namespace std;

int main() {
    vector<Course> Courses;
    //vector<Admin> Admins;
    vector<Student> Students;
    map<int, string> InfCourse;
    map<string, string> Admin_map, Student_map;
    queue<pair<int, string>> req;
    vector<vector<int>> Graph(1000);
    vector<vector<int>> AntiGraph(1000);


    CourseCSVManager::loadCoursesFromCSV(Courses, InfCourse, Graph, AntiGraph);
    // If loading fails or no courses exist, initialize with default courses
    if (Courses.empty()) {
        Course sp("SP", "intro to computers", 3);    //1
        InfCourse[Course::ID] = "SP";
        Courses.push_back(sp);
        Course electro("Electro", "circuits", 4); //2
        InfCourse[Course::ID] = "Electro";
        Courses.push_back(electro);
        Course data("Data", "sql", 3);  //3
        InfCourse[Course::ID] = "Data";
        Courses.push_back(data);
        Course Physics("Physics", "waves", 2);//4
        InfCourse[Course::ID] = "Physics";
        Courses.push_back(Physics);
        Course Math("Math", "integration", 3); //5
        InfCourse[Course::ID] = "Math";
        Courses.push_back(Math);
        Course Algorithms("Algorithms", "dfs,bfs,dp", 4);//6
        InfCourse[Course::ID] = "Algorithms";
        Courses.push_back(Algorithms);
        Course dataStructure("Data Structure", "intermediate Course", 2);//7
        InfCourse[Course::ID] = "Data Structure";
        Courses.push_back(dataStructure);

        // Set up default dependencies
        AntiGraph[1].push_back(2);    // electro -> sp   // electro need sp
        AntiGraph[1].push_back(3);
        AntiGraph[1].push_back(4);
        AntiGraph[3].push_back(6);
        AntiGraph[4].push_back(6);
        AntiGraph[6].push_back(7);

        Graph[2].push_back(1);      // sp -> electro   // sp opens electro   sp prereq for electro
        Graph[3].push_back(1);
        Graph[4].push_back(1);
        Graph[6].push_back(3);
        Graph[6].push_back(4);
        Graph[7].push_back(6);

        // Save default courses and dependencies to CSV
        for (const auto& course : Courses) {
            CourseCSVManager::saveCourseToCSV(course);
        }

        // Save prerequisites (Graph)

        for (int i = 1; i <= Course::ID; i++) {
            for (int prereq : Graph[i]) {
                CourseCSVManager::saveDependencyToCSV(i, prereq, "prerequisite");
            }
        }

   
    }

    Admin admin;
    Student student;
    CSVHandler studentHandler("student_data.csv");
    if (studentHandler.exists() && studentHandler.readCSV()) {
        for (auto& row : studentHandler.getData()) {
            if (row.size() >= 5) {
                Student s;
                s.Username = row[0];
                s.Email = row[1];
                s.Password = row[2];
                s.Level = stoi(row[3]); 
                s.label = stoi(row[4]);
                Students.push_back(s);
            }
        }
        int  maxID = 0;
        for (const auto& s : Students) {
            if (s.label > maxID) maxID = s.label;
        }
        Student::ID = maxID;
    }
    
    CSVHandler enrollHandler("enrollments.csv");
    if (enrollHandler.exists() && enrollHandler.readCSV()) {
        for (auto row : enrollHandler.getData()) {
            if (row.size() == 2) {
                int sid = stoi(row[0]);
                int cid = stoi(row[1]);
                for (auto& student : Students) {
                    if (student.label == sid) {
                        //if (student.grade.size() <= cid) student.grade.resize(cid + 1, -2);
                        if (student.grade[cid] == -2)
                            student.grade[cid] = -1; 
                    }
                }
            }
        }
    }


    CSVHandler gradeHandler("grades.csv");
    if (gradeHandler.exists() && gradeHandler.readCSV()) {
        for (auto& row : gradeHandler.getData()) {
            if (row.size() == 3) {
                int sid = stoi(row[0]);
                int cid = stoi(row[1]);
                float g = stof(row[2]);

                for (auto& student : Students) {
                    if (student.label == sid) {
                        if (student.grade.size() <= cid) student.grade.resize(cid + 1, -2);
                        student.grade[cid] = g;
                    }
                }
            }
        }
    }


    while (true) {
        cout << Colors::BgBrightBlue << Colors::BrightWhite << "                                            Welcome to the Course Registration System!                                  " << Colors::Reset << endl;
        cout << Colors::BrightBlue << "                                                 ------------------------------" << Colors::Reset << endl;
        cout << Colors::Magenta << "Sign in as a Admin press 1" << endl << "Sign in as a Student press 2" << endl << "Exit press 3" << Colors::Reset << endl;
        int Choice;
        string x;
        Validation::validInt(x, 3, 0);
        Choice = stoi(x);
        while (true) {
            if (Choice == 1) {
                cout << Colors::BgBrightBlue << Colors::BrightWhite << "             Welcome to your domain. Here, you make the rules and take the lead. The system is in your hands.           " << Colors::Reset << endl;
                cout << Colors::BrightBlue << "                                        -----------------------------------------" << Colors::Reset << endl;

                cout << Colors::Cyan << "1) Register" << endl << "2) Log in" << endl << "3) Exit" << Colors::Reset << endl;
                int op;
                Validation::validInt(x, 3, 0);
                op = stoi(x);
                if (op == 1) {
                    admin.AdminRegister(Admin_map);
                    continue;
                }
                else if (op == 2) {
                    bool re = 0;
                    while (!admin.loginA(Admin_map)) {
                        cout << Colors::Cyan << "1) Try Again" << endl << "2) return to Main Screen" << Colors::Reset << endl;
                        int ch;
                        Validation::validInt(x, 2, 0);
                        ch = stoi(x);
                        if (ch == 2) {
                            re = 1;
                            break;
                        }
                    }
                    if (re) continue;
                    admin.MainScreen(InfCourse, Graph, AntiGraph, Courses, Students, req);
                }
                else if (op == 3) {
                    break;
                }
            }
            else if (Choice == 2) {
                cout << Colors::BgBrightBlue << Colors::BrightWhite << "                                Welcome! You have full access - explore ,learn and grow.                                " << Colors::Reset << endl;
                cout << Colors::BrightBlue << "                                               ------------------------------" << Colors::Reset << endl;

                cout << Colors::Cyan << "1) Register" << endl << "2) Log in" << endl << "3) Exit" << Colors::Reset << endl;
                int op;
                Validation::validInt(x, 3, 0);
                op = stoi(x);
                if (op == 1) {
                    student.StudentRegister(Students, Student_map);
                    continue;
                }
                else if (op == 2) {
                    int idx = -1;
                    bool re = 0;
                    while (idx == -1) {
                        idx = student.loginS(Student_map, Students);
                        if (idx != -1) break;
                        cout << Colors::Cyan << "1) Try Again" << endl << "2) return to Main Screen" << Colors::Reset << endl;
                        int ch;
                        Validation::validInt(x, 2, 0);
                        ch = stoi(x);
                        if (ch == 2) {
                            re = 1;
                            break;
                        }
                    }
                    if (re) continue;
                    Student::MainScreen(InfCourse, Graph, AntiGraph, Courses, Students[idx], req, Students);
                }
                else if (op == 3) {
                    break;
                }
            }
            else if (Choice == 3) {
                cout << Colors::Red <<
                    "                                                     ***       ***     \n";
                cout << "                                                   *******   *******   \n";
                cout << "                                                  ********* *********  \n";
                cout << "                                                  *******************  \n";
                cout << "                                                   *****************   \n";
                cout << "                                                    ***************    \n";
                cout << "                                                     *************     \n";
                cout << "                                                      ***********      \n";
                cout << "                                                       *********       \n";
                cout << "                                                        *******        \n";
                cout << "                                                         *****         \n";
                cout << "                                                          ***          \n";
                cout << "                                                           *       \n\n" << Colors::Reset;
                cout << Colors::Yellow
                    << "                    *******  *   *    *    *     *   *   *     *     *    ***      *    *         \n"
                    << "                       *     *   *   * *   **    *   * *        *   *    *   *     *    *         \n"
                    << "                       *     *****  *****  * *   *   **          * *    *     *    *    *         \n"
                    << "                       *     *   *  *   *  *  *  *   *  *         *      *   *     *    *           \n"
                    << "                       *     *   *  *   *  *   * *   *   *        *        **      ******               \n\n\n"


                    << "                              ****    ****            ***      *     *     ***        \n"
                    << "                              *   *   *   *          *   *      *   *     *   *        \n"
                    << "                              *    *  *   *         *     *      * *     *     *         \n"
                    << "                              *    *  ****          *     *       *      *     *           \n"
                    << "                              *    *  * *           *******       *      *******             \n"
                    << "                              *   *   *  *          *     *       *      *     *          \n"
                    << "                              ****    *   *   *     *     *       *      *     *           \n" << Colors::Reset;

                return 0;
            }

        }
    }
}
