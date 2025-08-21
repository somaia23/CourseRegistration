#include "Admin.h"
#include "Validation.h"
#include "Student.h"
#include "Course.h"
#include"Colors.h"
#include"csvhandler.h"
#include "CourseCSVManager.h"
#include "GradeCSVManager.h"



Admin::Admin() {
}

Admin::Admin(string username, string email, string password) {
    Username = username;
    Email = email;
    Password = password;
}

void Admin::AdminRegister(map<string, string>& Admin_map) {
    cout << Colors::Cyan << "Enter your username:" << Colors::Reset << endl;
    while (true) {
        getline(cin, Username);
        if (Username.empty())
            cout << Colors::BrightRed << "You left this field empty. Please fill it in." << Colors::Reset << endl;
        else break;
    }
    bool e = 0;
    while (!e) {
        cout << Colors::Cyan << "Enter Your Email: " << Colors::Reset << endl;
        getline(cin, Email);
        e = Validation::validEmail(Email);
    }
    do {
        cout << Colors::Cyan << "Create a password with at least 8 characters: " << Colors::Reset;
        getline(cin, Password);
    } while (Password.size() < 8);
    //Load from CSV
    // vector<vector<string>> rows = CSVHandler::readRows("admin_data.csv");
    CSVHandler handler("admin_data.csv");
    if (!handler.exists()) {
        handler.createCSV({ "Username", "Email", "Password" });
    }
    handler.addRecord({ Username, Email, Password });
    handler.writeCSV();

    if (Admin_map[Email].empty()) {
        cout << endl;
        cout << Colors::BrightGreen;
        cout << "\n=============================\n";
        cout << "    Registration Successful   \n";
        cout << "=============================\n";
        cout << Colors::Reset << endl;
        Admin a(Username, Email, Password);
        //Admins.push_back(a);
        Admin_map[Email] = Password;

    }
    else {
        cout << Colors::BrightRed << "\n This email already exists. Please use a different one.\n" << Colors::Reset
            << endl;

    }
}

bool Admin::loginA(map<string, string>& Admin_map) {
    //Load from CSV
    //vector<vector<string>> rows = CSVHandler::readRows("admin_data.csv");
    CSVHandler handler("admin_data.csv");
    vector<vector<string>> rows = handler.getData();
    for (const auto& row : rows) {
        if (row.size() == 3) {
            Admin_map[row[1]] = row[2];
        }
    }

    bool e = 0;
    while (!e) {
        cout << Colors::Cyan << "Enter Your Email: " << Colors::Reset << endl;
        getline(cin, Email);
        e = Validation::validEmail(Email);
    }

    do {
        cout << Colors::Cyan << "Enter your password (minimum 8 characters): " << Colors::Reset;
        getline(cin, Password);
    } while (Password.size() < 8);


    bool both = 0;
    bool wrongPassword = 0;
    for (auto it : Admin_map) {
        if (it.first == Email && it.second == Password) both = 1;
        else if (it.first == Email && it.second != Password) wrongPassword = 1;
    }
    if (both) {
        cout << Colors::BrightGreen << " Logged in successfully." << Colors::Reset << endl << endl;
        return true;
    }
    else if (wrongPassword) {
        cout << Colors::BrightRed << " Incorrect Password!" << Colors::Reset << endl;

    }
    else
        cout << Colors::BrightRed << " This account does not exist!" << Colors::Reset << endl;


    return false;
}

void Admin::MainScreen(map<int, string>& InfCourse, vector<vector<int>>& Graph, vector<vector<int>>& AntiGraph,
    vector<Course>& Courses, vector<Student>& Students, queue<pair<int, string>>& req) {
    while (true) {
        cout << endl;
        cout << Colors::Magenta
            << "1) View all courses." << endl
            << "2) View courses with specific hour." << endl
            << "3) Add a new course." << endl
            << "4) Delete a course." << endl
            << "5) Edit a course." << endl
            << "6) Assign grades." << endl
            << "7) View the Requests." << endl
            << "8) View Course Statistics." << endl
            << "9) Exit." << Colors::Reset << endl;

        int Choice = 0;
        string x;

        Validation::validInt(x, 9, 0);
        Choice = stoi(x);
        if (Choice == 1) {

            Course::ViewAllCourses(InfCourse, Graph, Courses);


        }       // View all Courses
        else if (Choice == 2) {
            if (Courses.empty()) {
                cout << Colors::BrightRed << "No courses available to view at the moment." << Colors::Reset << endl;
                MainScreen(InfCourse, Graph, AntiGraph, Courses, Students, req);
            }
            int Hours;
            cout << Colors::BrightCyan << "Enter the number of hours: " << Colors::Reset << endl;

            Validation::validInt(x, 4, 0);
            Hours = stoi(x);
            Course::CoursesWithHours(Hours, Courses);
        }  //View courses with specific hour
        else if (Choice == 3) {
            AddCourse(InfCourse, Graph, AntiGraph, Courses);
        }  //Add Course
        else if (Choice == 4) {
            DeleteCourse(InfCourse, Graph, AntiGraph, Courses, Students);
        }  //Delete a Course
        else if (Choice == 5) {

            EditCourse(InfCourse, Graph, AntiGraph, Courses, Students, req);
        }  //Edit a Course
        else if (Choice == 6) {
            AssignGrades(InfCourse, Courses, Students);
        }
        else if (Choice == 7) {
            RecieveRequest(req, Students, InfCourse);
        }
        else if (Choice == 8) {
            AdminCourseStatistics(Courses, Students);
        }
        else if (Choice == 9) {
            break;
        }      //Exit

    }
}

void Admin::AddCourse(map<int, string>& InfCourse, vector<vector<int>>& Graph, vector<vector<int>>& AntiGraph,
    vector<Course>& Courses) {
    vector<vector<int>> Copygraph, AntiCopyGraph;
    vector<int> ids;
    Copygraph = Graph;
    AntiCopyGraph = AntiGraph;
    cout << Colors::BrightCyan << "Enter course data" << Colors::Reset << endl;
    cout << Colors::BrightCyan << "Enter course name" << Colors::Reset << endl;
    string s, s1;
    while (true) {
        getline(cin, s);
        if (s.empty())
            cout << Colors::BrightRed << "You left this field empty. Please fill it in." << Colors::Reset << endl;
        else break;
    }
    cout << Colors::BrightCyan << "Enter course description" << Colors::Reset << endl;
    while (true) {
        getline(cin, s1);
        if (s1.empty())
            cout << Colors::BrightRed << "You left the description field empty. Please fill it in." << Colors::Reset
            << endl;

        else break;
    }
    cout << Colors::BrightCyan << "Enter course hours" << Colors::Reset << endl;
    int hours;
    string x;
    Validation::validInt(x, 4, 0);
    hours = stoi(x);
    Course NewCourse(s, s1, hours);
    //////////////////////////////////Prerequisite////////////////////////////
    while (true) {
        string x;
        cout << endl;
        if (!Courses.empty()) {
            cout << Colors::BrightCyan << "Enter number of Prerequisite." << Colors::Reset << endl;
            int num;
            Validation::validInt(x, (int)Courses.size(), 1);
            num = stoi(x);
            if (!num) {
                break;
            }
            cout << Colors::Magenta << "Course ID" << "    " << "Course Name" << Colors::Reset << endl;
            for (auto Inf : InfCourse) {
                if (!Inf.second.empty())
                    cout << Colors::BrightCyan << Inf.first << " " << Inf.second << Colors::Reset
                    << endl, ids.push_back(Inf.first);
            }
            cout << Colors::BrightCyan << Course::ID + 1 << " Exit" << Colors::Reset << endl;
            cout << endl;
            map<int, bool> visited;
            for (int i = 0; i < num; ++i) {
                cout << Colors::BrightCyan << "Enter Course ID." << Colors::Reset << endl;
                int Choice;

                while (true) {
                    int fun = Validation::validID(x, ids);
                    if (fun == -1) {
                        ids.clear();
                        return;
                    }
                    else if (fun) {
                        break;
                    }
                }
                Choice = stoi(x);
                if (!InfCourse[Choice].empty() && !visited[Choice]) {
                    Copygraph[Course::ID].push_back(Choice);
                    AntiCopyGraph[Choice].push_back(Course::ID);
                    //CourseCSVManager::saveDependencyToCSV(Course::ID, Choice, "prerequisite");

                    visited[Choice] = true;
                }
                else {
                    Validation::validInt(x, (int)Courses.size(), 0);
                    Choice = stoi(x);
                    i--;
                }
            }
            ids.clear();
            vector<short> VisitedNode(Course::ID + 1, 0);
            bool Cycle = false;
            for (int i = 1; i <= Course::ID; ++i) {
                if (!VisitedNode[i] && !InfCourse[i].empty()) {
                    Course::HasCycle(Copygraph, VisitedNode, i, Cycle);
                }
                if (Cycle)
                    break;
            }
            if (Cycle) {
                cout << Colors::BrightRed << "Circular dependency detected!" << Colors::Reset << endl;

                return;
            }
            else 
                break;
            
        }
        else break;
    }
    //////////////////////////////////dependencies//////////////////////////////
    while (true) {
        string x;
        if (!Courses.empty()) {
            cout << endl;
            cout << Colors::BrightCyan << "Enter number of dependencies." << Colors::Reset << endl;
            int num;
            Validation::validInt(x, (int)Courses.size(), 1);
            num = stoi(x);
            if (!num) {
                Graph = Copygraph;
                AntiGraph = AntiCopyGraph;
                for (auto i : Graph[Course::ID]) {
                    CourseCSVManager::saveDependencyToCSV(Course::ID, i, "prerequisite");
                }
                Courses.push_back(NewCourse);
                CourseCSVManager::saveCourseToCSV(NewCourse);
                InfCourse[Course::ID] = NewCourse.Name;
                cout << Colors::BrightGreen << " The course has been added successfully." << Colors::Reset << endl;

                break;
            }
            cout << Colors::Magenta << "Course ID" << " " << "Course Name" << Colors::Reset << endl;
            for (auto Inf : InfCourse) {
                if (!Inf.second.empty())
                    cout << Colors::BrightCyan << Inf.first << " " << Inf.second << Colors::Reset
                    << endl, ids.push_back(Inf.first);
            }
            cout << Colors::BrightCyan << Course::ID + 1 << " Exit" << Colors::Reset << endl;
            cout << endl;
            map<int, bool> visited;
            for (int i = 0; i < num; ++i) {
                cout << Colors::BrightCyan << "Enter Course ID." << Colors::Reset << endl;
                int Choice;

                while (true) {
                    int fun = Validation::validID(x, ids);
                    if (fun == -1) {
                        ids.clear();
                        return;
                    }
                    else if (fun) {
                        break;
                    }
                }
                Choice = stoi(x);
                if (!InfCourse[Choice].empty() && !visited[Choice]) {
                    Copygraph[Choice].push_back(Course::ID);
                    AntiCopyGraph[Course::ID].push_back(Choice);
                    //CourseCSVManager::saveDependencyToCSV(Course::ID, Choice, "prerequisite");

                    visited[Choice] = true;
                }
                else {
                    Validation::validInt(x, (int)Courses.size(), 0);
                    Choice = stoi(x);
                    i--;
                }
            }
            ids.clear();
            vector<short> VisitedNode(Course::ID + 1, 0);
            bool Cycle = false;
            for (int i = 1; i <= Course::ID; ++i) {
                if (!VisitedNode[i] && !InfCourse[i].empty()) {
                    Course::HasCycle(Copygraph, VisitedNode, i, Cycle);
                }
                if (Cycle)
                    break;
            }
            if (Cycle) {
                cout << Colors::BrightRed << "Circular dependency detected!" << Colors::Reset << endl;
                return;
            }
            else {
                Graph = Copygraph;
                AntiGraph = AntiCopyGraph;
                InfCourse[Course::ID] = NewCourse.Name;
                for (auto i : Graph[Course::ID]) {
                    CourseCSVManager::saveDependencyToCSV(Course::ID, i, "prerequisite");
                }
                for (auto i : AntiGraph[Course::ID]) {
                    CourseCSVManager::saveDependencyToCSV(i, Course::ID, "prerequisite");
                }

                Courses.push_back(NewCourse);
                CourseCSVManager::saveCourseToCSV(NewCourse);
                cout << Colors::BrightGreen << " The course has been added successfully." << Colors::Reset << endl;
                break;
            }
        }
        else {
            Graph = Copygraph;
            AntiGraph = AntiCopyGraph;
            Courses.push_back(NewCourse);

            InfCourse[Course::ID] = NewCourse.Name;
            CourseCSVManager::saveCourseToCSV(NewCourse);
            cout << Colors::BrightGreen << " The course has been added successfully." << Colors::Reset << endl;
            break;
        }
    }
}

void Admin::DeleteCourse(map<int, string>& InfCourse, vector<vector<int>>& Graph, vector<vector<int>>& AntiGraph,
    vector<Course>& Courses, vector<Student>& Students) {
    vector<int> ids;
    string x;
    if (Courses.empty()) {
        cout << Colors::BrightYellow << " There are no courses to delete." << Colors::Reset << endl;

        return;
    }
    cout << Colors::Magenta << "Course ID" << "    " << "Course Name" << Colors::Reset << endl;
    for (auto Inf : InfCourse) {
        if (!Inf.second.empty())
            cout << Colors::BrightCyan << Inf.first << " " << Inf.second << Colors::Reset << endl, ids.push_back(
                Inf.first);
    }
    cout << Colors::BrightCyan << Course::ID + 1 << " Exit" << Colors::Reset << endl;
    cout << endl;
    cout << Colors::BrightCyan << "Choose the course that you want to delete it!" << Colors::Reset << endl;
    int Choice;

    while (true) {
        int fun = Validation::validID(x, ids);
        if (fun == -1) {
            ids.clear();
            return;
        }
        else if (fun) {
            ids.clear();
            break;
        }
    }
    Choice = stoi(x);
    bool cant_Delete = 0;
    for (auto& Student : Students) {
        if (Student.grade[Choice] != -2) {
            cant_Delete = 1;
            break;
        }
    }
    if (cant_Delete) {
        cout << Colors::BrightRed << "You can't delete this course because one or more students are registered for it."
            << Colors::Reset << endl;
        return;
    }
    vector<int> childs, parents;
    for (int Child : Graph[Choice])
        childs.push_back(Child);
    for (int Parent : AntiGraph[Choice])
        parents.push_back(Parent);

    if (!parents.empty() && !childs.empty()) {
        for (auto Parent : parents) {
            for (auto Child : childs) {
                Graph[Parent].push_back(Child);
                AntiGraph[Child].push_back(Parent);
            }
        }
    }
    for (int i = 0; i < parents.size(); i++) {
        for (int j = 0; j < Graph[parents[i]].size(); j++) {
            if (Graph[parents[i]][j] == Choice) Graph[parents[i]].erase(Graph[parents[i]].begin() + j);
        }
    }
    for (int i = 0; i < childs.size(); i++) {
        for (int j = 0; j < AntiGraph[childs[i]].size(); j++) {
            if (AntiGraph[childs[i]][j] == Choice) AntiGraph[childs[i]].erase(AntiGraph[childs[i]].begin() + j);
        }
    }
    Graph[Choice].erase(Graph[Choice].begin(), Graph[Choice].end());
    AntiGraph[Choice].erase(AntiGraph[Choice].begin(), AntiGraph[Choice].end());
    for (int i = 0; i < Courses.size(); i++) if (Courses[i].label == Choice) Courses.erase(Courses.begin() + i);
    InfCourse.erase(Choice);
    CourseCSVManager::deleteCourseFromCSV(Choice);
    CourseCSVManager::deleteDependenciesFromCSV(Choice);

    cout << Colors::BrightGreen << "This course has been deleted successfully." << Colors::Reset << endl;;
}

void Admin::EditCourse(map<int, string>& InfCourse, vector<vector<int>>& Graph, vector<vector<int>>& AntiGraph,
    vector<Course>& Courses, vector<Student>& Students, queue<pair<int, string>>& req) {
    string x;
    vector<int> ids;
    if (Courses.empty()) {
        cout << Colors::BrightYellow << "There are no courses to edit." << Colors::Reset << endl;

        return;
    }
    cout << endl
        << Colors::Magenta << "1) Edit The Course Name" << endl
        << "2) Edit The Course Description" << endl
        << "3) Edit The Course Hours" << endl
        << "4) Edit Prerequisites" << endl
        << "5) Edit Dependencies" << endl
        << "6) Exit" << Colors::Reset << endl;
    int Choice;
    Validation::validInt(x, 6, 0);
    Choice = stoi(x);
    if (Choice == 1) {
        cout << Colors::Magenta << "Course ID" << " " << "Course Name" << Colors::Reset << endl;
        for (auto Inf : InfCourse) {
            if (!Inf.second.empty())
                cout << Colors::BrightCyan << Inf.first << " " << Inf.second << Colors::Reset << endl, ids.push_back(
                    Inf.first);
        }
        cout << Colors::BrightCyan << Course::ID + 1 << " Exit" << Colors::Reset << endl;
        cout << endl;
        cout << Colors::BrightCyan << "Please choose the course you want to edit." << Colors::Reset << endl;

        int id;

        while (true) {
            int fun = Validation::validID(x, ids);
            if (fun == -1) {
                ids.clear();
                return;
            }
            else if (fun) {
                ids.clear();
                break;
            }
        }
        id = stoi(x);
        cout << Colors::BrightCyan << "Enter New Name: " << Colors::Reset << endl;
        string NewName;

        while (true) {
            getline(cin, NewName);
            if (NewName.empty())
                cout << Colors::BrightRed << "You left this field empty. Please fill it in." << Colors::Reset << endl;
            else break;
        }
        InfCourse[id] = NewName;
        for (int i = 0; i < Courses.size(); i++) {
            if (Courses[i].label == id) Courses[i].Name = NewName;
            CourseCSVManager::saveCourseToCSV(Courses[i]);

        }
    }
    else if (Choice == 2) {
        cout << Colors::Magenta << "Course ID" << " " << "Course Name" << Colors::Reset << endl;
        for (auto Inf : InfCourse) {
            if (!Inf.second.empty())
                cout << Colors::BrightCyan << Inf.first << " " << Inf.second << Colors::Reset << endl, ids.push_back(
                    Inf.first);
        }
        cout << Colors::BrightCyan << Course::ID + 1 << " Exit" << Colors::Reset << endl;
        cout << endl;
        cout << Colors::BrightCyan << "Please choose the course you want to edit." << Colors::Reset << endl;
        int id;

        while (true) {
            int fun = Validation::validID(x, ids);
            if (fun == -1) {
                ids.clear();
                return;
            }
            else if (fun) {
                ids.clear();
                break;
            }
        }
        id = stoi(x);
        cout << Colors::BrightCyan << "Enter New Description: " << Colors::Reset << endl;
        string NewDescription;
        while (true) {
            getline(cin, NewDescription);
            if (NewDescription.empty())
                cout << Colors::BrightRed << "You left this field empty. Please fill it in." << Colors::Reset << endl;
            else break;
        }
        for (int i = 0; i < Courses.size(); i++) {
            if (Courses[i].label == id) Courses[i].Description = NewDescription;
            CourseCSVManager::saveCourseToCSV(Courses[i]);

        }
    }
    else if (Choice == 3) {
        cout << Colors::Magenta << "Course ID" << " " << "Course Name" << Colors::Reset << endl;
        for (auto Inf : InfCourse) {
            if (!Inf.second.empty())
                cout << Colors::BrightCyan << Inf.first << " " << Inf.second << Colors::Reset << endl, ids.push_back(
                    Inf.first);
        }
        cout << Colors::BrightCyan << Course::ID + 1 << " Exit" << Colors::Reset << endl;
        cout << endl;
        cout << Colors::BrightCyan << "Please choose the course you want to edit." << Colors::Reset << endl;
        int id;
        while (true) {
            int fun = Validation::validID(x, ids);
            if (fun == -1) {
                ids.clear();
                return;
            }
            else if (fun) {
                ids.clear();
                break;
            }
        }
        id = stoi(x);
        cout << Colors::BrightCyan << "Enter New Hours: " << Colors::Reset << endl;
        int NewHours;
        Validation::validInt(x, 4, 0);
        NewHours = stoi(x);
        for (int i = 0; i < Courses.size(); i++) {
            if (Courses[i].label == id) Courses[i].CreditHours = NewHours;
            CourseCSVManager::saveCourseToCSV(Courses[i]);
        }


    }
    else if (Choice == 4) {
        int id;

        cout << endl
            << Colors::Magenta << "1) Add Prerequisite" << endl
            << "2) Delete Prerequisite" << endl
            << "3) Exit" << endl << Colors::Reset;
        int decision, preqID;
        Validation::validInt(x, 3, 0);
        decision = stoi(x);
        cout << endl;

        if (decision == 1) {
            while (true) {
                if (!Courses.empty()) {
                    cout << Colors::Magenta << "Course ID" << " " << "Course Name" << Colors::Reset << endl;
                    for (auto Inf : InfCourse) {
                        if (!Inf.second.empty())
                            cout << Colors::BrightCyan << Inf.first << " " << Inf.second << Colors::Reset
                            << endl, ids.push_back(Inf.first);
                    }
                    cout << Colors::BrightCyan << Course::ID + 1 << " Exit" << Colors::Reset << endl;
                    cout << endl;

                    cout << Colors::BrightCyan << "Enter Course ID: " << Colors::Reset << endl;
                    while (true) {
                        int fun = Validation::validID(x, ids);
                        if (fun == -1) {
                            ids.clear();
                            return;
                        }
                        else if (fun) {
                            break;
                        }
                    }
                    id = stoi(x);

                }
                else {
                    cout << Colors::BrightRed << " There are no courses available!" << Colors::Reset << endl;
                    break;
                }
                cout << Colors::BrightCyan << "Enter Prerequisite ID: " << Colors::Reset << endl;
                while (true) {
                    int fun = Validation::validID(x, ids);
                    if (fun == -1) {
                        ids.clear();
                        return;
                    }
                    else if (fun) {
                        ids.clear();
                        break;
                    }
                }
                preqID = stoi(x);
                vector<vector<int>> Copygraph, AntiCopyGraph;
                Copygraph = Graph;
                AntiCopyGraph = AntiGraph;


                for (int i = 0; i < Copygraph[id].size(); i++) {
                    if (Copygraph[id][i] == preqID) {
                        cout << Colors::BrightRed << "This prerequisite already exists!" << Colors::Reset << endl;

                        continue;
                    }
                }
                Copygraph[id].push_back(preqID);
                AntiCopyGraph[preqID].push_back(id);
                vector<short> VisitedNode(Course::ID + 1, 0);
                bool Cycle = false;
                for (int i = 1; i <= Course::ID; ++i) {
                    if (!VisitedNode[i] && !InfCourse[i].empty()) {
                        Course::HasCycle(Copygraph, VisitedNode, i, Cycle);
                    }
                    if (Cycle)
                        break;
                }
                if (Cycle) {
                    cout << Colors::BrightRed << "Circular dependency detected!" << Colors::Reset << endl;
                    return;
                }
                else {
                    Graph = Copygraph;
                    AntiGraph = AntiCopyGraph;
                    CourseCSVManager::saveDependencyToCSV(id, preqID, "prerequisite");
                    cout << Colors::BrightGreen << "Added successfully." << Colors::Reset << endl;

                    EditCourse(InfCourse, Graph, AntiGraph, Courses, Students, req);
                    break;
                }
            }
        }
        else if (decision == 2) {
            while (true) {
                if (Courses.size()) {
                    cout << Colors::Magenta << "Course ID" << " " << "Course Name" << Colors::Reset << endl;
                    for (auto Inf : InfCourse) {
                        if (!Inf.second.empty())
                            cout << Colors::BrightCyan << Inf.first << " " << Inf.second << Colors::Reset
                            << endl, ids.push_back(Inf.first);
                    }
                    cout << Colors::BrightCyan << Course::ID + 1 << " Exit" << Colors::Reset << endl;
                    cout << endl;

                    cout << Colors::BrightCyan << "Enter Course ID: " << Colors::Reset << endl;
                    while (true) {
                        int fun = Validation::validID(x, ids);
                        if (fun == -1) {
                            ids.clear();
                            return;
                        }
                        else if (fun) {
                            break;
                        }
                    }
                    id = stoi(x);

                    cout << endl;
                }
                else {
                    cout << Colors::BrightRed << "There are no courses!" << Colors::Reset << endl;

                    break;
                }
                cout << Colors::BrightCyan << "Enter Prerequisite ID: " << Colors::Reset << endl;
                while (true) {
                    int fun = Validation::validID(x, ids);
                    if (fun == -1) {
                        ids.clear();
                        return;
                    }
                    else if (fun) {
                        ids.clear();
                        break;
                    }
                }
                preqID = stoi(x);
                vector<vector<int>> Copygraph, AntiCopyGraph;
                Copygraph = Graph;
                AntiCopyGraph = AntiGraph;
                bool NotExist = 1;
                for (int i = 0; i < Copygraph[id].size(); i++) {
                    if (Copygraph[id][i] != preqID) {
                        NotExist = 1;
                    }
                    else {
                        NotExist = 0;
                        Copygraph[id].erase(Copygraph[id].begin() + i);
                        break;
                    }
                }
                for (int i = 0; i < AntiCopyGraph[preqID].size(); i++) {
                    if (AntiCopyGraph[preqID][i] != id) {
                        NotExist = 1;
                    }
                    else {
                        NotExist = 0;
                        AntiCopyGraph[preqID].erase(AntiCopyGraph[preqID].begin() + i);
                        break;
                    }
                }
                if (NotExist) {
                    cout << Colors::BrightRed << "This prerequisite doesn't exist!" << Colors::Reset << endl;
                    continue;
                }
                else {
                    Graph = Copygraph;
                    AntiGraph = AntiCopyGraph;
                    CourseCSVManager::deleteDependenciesFromCSV(id);
                    for (int pre : Graph[id]) {
                        CourseCSVManager::saveDependencyToCSV(id, pre, "prerequisite");
                    }

                    cout << Colors::BrightGreen << "Deleted successfully." << Colors::Reset << endl;

                    EditCourse(InfCourse, Graph, AntiGraph, Courses, Students, req);
                    break;
                }

            }
        }
        else if (decision == 3) {
            EditCourse(InfCourse, Graph, AntiGraph, Courses, Students, req);
        }
    }
    else if (Choice == 5) {
        int id;

        cout << endl
            << Colors::Magenta << "1) Add Dependencie." << endl
            << "2) Delete Dependencie." << endl
            << "3) Exit." << Colors::Reset << endl;
        int decision, depID;
        Validation::validInt(x, 3, 0);
        decision = stoi(x);
        //////////////////////////////////// Dependencie ////////////////////////////////////////////////
        if (decision == 1) {
            while (true) {
                if (!Courses.empty()) {
                    cout << Colors::Magenta << "Course ID" << " " << "Course Name" << Colors::Reset << endl;
                    for (auto Inf : InfCourse) {
                        if (!Inf.second.empty())
                            cout << Colors::BrightCyan << Inf.first << " " << Inf.second << Colors::Reset
                            << endl, ids.push_back(Inf.first);
                    }
                    cout << Colors::BrightCyan << Course::ID + 1 << " Exit" << Colors::Reset << endl;
                    cout << endl;

                    cout << Colors::BrightCyan << "Enter Course ID: " << Colors::Reset << endl;
                    while (true) {
                        int fun = Validation::validID(x, ids);
                        if (fun == -1) {
                            ids.clear();
                            return;
                        }
                        else if (fun) {
                            break;
                        }
                    }
                    id = stoi(x);
                    cout << endl;
                }
                else {
                    cout << Colors::BrightRed << "There are no courses available!" << Colors::Reset << endl;

                    break;
                }
                cout << Colors::BrightCyan << "Enter Dependencie ID: " << Colors::Reset << endl;
                while (true) {
                    int fun = Validation::validID(x, ids);
                    if (fun == -1) {
                        ids.clear();
                        return;
                    }
                    else if (fun) {
                        ids.clear();
                        break;
                    }
                }
                depID = stoi(x);
                vector<vector<int>> Copygraph, AntiCopyGraph;
                Copygraph = Graph;
                AntiCopyGraph = AntiGraph;

                for (int i = 0; i < AntiCopyGraph[id].size(); i++) {
                    if (AntiCopyGraph[id][i] == depID) {
                        cout << Colors::BrightYellow << "This dependency already exists!" << Colors::Reset << endl;

                        continue;
                    }
                }

                AntiCopyGraph[id].push_back(depID);
                Copygraph[depID].push_back(id);
                vector<short> VisitedNode(Course::ID + 1, 0);
                bool Cycle = false;
                for (int i = 1; i <= Course::ID; ++i) {
                    if (!VisitedNode[i] && !InfCourse[i].empty()) {
                        Course::HasCycle(Copygraph, VisitedNode, i, Cycle);
                    }
                    if (Cycle)
                        break;
                }
                if (Cycle) {
                    cout << Colors::BrightRed << "Circular dependency detected!" << Colors::Reset << endl;
                    return;
                }
                else {
                    Graph = Copygraph;
                    AntiGraph = AntiCopyGraph;


                    cout << Colors::BrightGreen << "Added successfully." << Colors::Reset << endl;

                    EditCourse(InfCourse, Graph, AntiGraph, Courses, Students, req);
                    break;
                }
            }
        }
        else if (decision == 2) {
            while (true) {

                if (Courses.size()) {
                    cout << Colors::Magenta << "Course ID" << " " << "Course Name" << Colors::Reset << endl;
                    for (auto Inf : InfCourse) {
                        if (!Inf.second.empty())
                            cout << Colors::BrightCyan << Inf.first << " " << Inf.second << Colors::Reset
                            << endl, ids.push_back(Inf.first);
                    }
                    cout << Colors::BrightCyan << Course::ID + 1 << " Exit" << Colors::Reset << endl;
                    cout << endl;

                    cout << Colors::BrightCyan << "Enter Course ID: " << Colors::Reset << endl;
                    while (true) {
                        int fun = Validation::validID(x, ids);
                        if (fun == -1) {
                            ids.clear();
                            return;
                        }
                        else if (fun) {
                            break;
                        }
                    }
                    id = stoi(x);
                    cout << endl;
                }
                else {
                    cout << Colors::BrightRed << "There are no courses available!" << Colors::Reset << endl;

                    break;
                }
                cout << Colors::BrightCyan << "Enter Dependencie ID: " << Colors::Reset << endl;
                while (true) {
                    int fun = Validation::validID(x, ids);
                    if (fun == -1) {
                        ids.clear();
                        return;
                    }
                    else if (fun) {
                        ids.clear();
                        break;
                    }
                }
                depID = stoi(x);
                vector<vector<int>> Copygraph, AntiCopyGraph;
                Copygraph = Graph;
                AntiCopyGraph = AntiGraph;
                bool NotExist = 1;
                for (int i = 0; i < AntiCopyGraph[id].size(); i++) {
                    if (AntiCopyGraph[id][i] != depID) {
                        NotExist = 1;
                    }
                    else {
                        NotExist = 0;
                        AntiCopyGraph[id].erase(AntiCopyGraph[id].begin() + i);
                        break;
                    }
                }
                for (int i = 0; i < Copygraph[depID].size(); i++) {
                    if (Copygraph[depID][i] != id) {
                        NotExist = 1;
                    }
                    else {
                        NotExist = 0;
                        Copygraph[depID].erase(Copygraph[depID].begin() + i);
                        break;
                    }
                }
                if (NotExist) {
                    cout << Colors::BrightRed << "This prerequisite does not exist!" << Colors::Reset << endl;

                    continue;
                }
                else {
                    Graph = Copygraph;
                    AntiGraph = AntiCopyGraph;
                    CourseCSVManager::deleteDependenciesFromCSV(id);
                    for (int dep : AntiGraph[id]) {
                        CourseCSVManager::saveDependencyToCSV(dep, id, "dependency");
                    }

                    cout << Colors::BrightGreen << "Deleted successfully." << Colors::Reset << endl;

                    EditCourse(InfCourse, Graph, AntiGraph, Courses, Students, req);
                    break;
                }

            }
        }
        else if (decision == 3) {
            EditCourse(InfCourse, Graph, AntiGraph, Courses, Students, req);
        }
    }
    else if (Choice == 6) {
        return;
    }

}

void Admin::AssignGrades(map<int, string>& InfCourse, vector<Course>& Courses, vector<Student>& Students) {
    string x;
    vector<int> ids;
    if (Courses.empty()) {
        cout << Colors::BrightRed << "There are no courses!" << Colors::Reset << endl;
        return;
    }
    cout << Colors::Magenta << "Course ID" << " " << "Course Name" << Colors::Reset << endl;
    for (auto Inf : InfCourse) {
        if (!Inf.second.empty())
            cout << Colors::BrightCyan << Inf.first << " " << Inf.second << Colors::Reset << endl, ids.push_back(
                Inf.first);
    }
    cout << Colors::BrightCyan << Course::ID + 1 << " Exit" << Colors::Reset << endl;
    cout << endl;

    int courseId;

    while (true) {
        int fun = Validation::validID(x, ids);
        if (fun == -1) {
            ids.clear();
            return;
        }
        else if (fun) {
            ids.clear();
            break;
        }
    }
    courseId = stoi(x);

    vector<int> studentIndexes;
    for (int i = 0; i < Students.size(); ++i) {
        if (Students[i].grade.size() > courseId && Students[i].grade[courseId] == -1) {
            cout << Colors::BrightCyan << "Student " << i + 1 << ": " << Students[i].Username << Colors::Reset << endl;
            studentIndexes.push_back(i);
        }
    }
    if (studentIndexes.empty()) {
        cout << Colors::BrightRed << "There are no students available." << Colors::Reset << endl;

        return;
    }
    for (int idx : studentIndexes) {
        float grade;
        cout << Colors::BrightCyan << "Enter grade for student " << Students[idx].Username << " (0 to 100): "
            << Colors::Reset;
        Validation::validFloat(x, 100);
        grade = stof(x);
        Students[idx].grade[courseId] = grade;


        GradeCSVManager::saveGradeToCSV(Students[idx].label, courseId, grade);


    }
    cout << Colors::BrightGreen << "Grades assigned successfully." << Colors::Reset << endl;

}

void Admin::RecieveRequest(queue<pair<int, string>>& req, vector<Student>& Students, map<int, string>& InfCourse) {
    string answer;
    if (req.empty()) {
        cout << Colors::BrightYellow << "There are no requests." << Colors::Reset << endl;

    }
    while (!req.empty()) {
        auto index = &Students[req.front().first - 1];
        int id;

        for (int i = 1; i < index->grade.size(); i++) {
            if (index->grade[i] == -3) {
                id = i;
                break;
            }
        }
        cout << Colors::BrightCyan << "The Student : " << index->Username << " want to delete " << InfCourse[id]
            << " course because "
            << req.front().second << Colors::Reset << endl;

        cout << Colors::BrightCyan << "Enter Yes or No : " << Colors::Reset;
        while (true) {
            getline(cin, answer);
            if (answer.empty())
                cout << Colors::BrightRed << "You left this field empty. Please fill it in." << Colors::Reset << endl;
            else break;
        }
        if (answer == "Yes" || answer == "yes" || answer == "YES") {
            index->grade[id] = -2;
            cout << Colors::BrightGreen << "The course was deleted successfully." << Colors::Reset << endl;

            req.pop();
        }
        else if (answer == "No" || answer == "no" || answer == "NO") {
            index->grade[id] = -1;
            cout << Colors::BrightRed << "The course could not be deleted." << Colors::Reset << endl;

            req.pop();
        }
        else {
            cout << Colors::BrightRed << "Please enter a valid number ." << Colors::Reset << endl;
            return;
        }

    }

}

void Admin::AdminCourseStatistics(vector<Course>& Courses, vector<Student>& Students) {
    if (Courses.empty()) {
        cout << Colors::BrightRed << "There is no Course to View" << Colors::Reset << endl;
        return;
    }
    if (Students.empty()) {
        cout << Colors::BrightRed << "There is no Student to View" << Colors::Reset << endl;
        return;
    }

    struct Stats {
        int registered = 0;
        int passed = 0;
        int failed = 0;
        int inProgress = 0;
    };

    map<int, Stats> courseStats;

    for (auto& student : Students) {
        for (int i = 1; i < student.grade.size(); ++i) {
            int grade = student.grade[i];
            if (grade == -2) continue;
            courseStats[i].registered++;
            if (grade == -1) {
                courseStats[i].inProgress++;
            }
            else if (grade >= 60) {
                courseStats[i].passed++;
            }
            else if (grade >= 0 && grade < 60) {
                courseStats[i].failed++;
            }
        }
    }

    int mostRegisteredID = -1, leastRegisteredID = -1;
    int maxRegistered = -1, minRegistered = 1000000;

    // Start of course statistics display
    cout << Colors::Cyan << "\n==== Course Statistics ====" << Colors::Reset << endl;
    for (auto& course : Courses) {
        int id = course.label;
        Stats& s = courseStats[id];

        if (s.registered == 0) continue;

        double passPerc = (s.passed * 100.0) / s.registered;
        double failPerc = (s.failed * 100.0) / s.registered;
        double inProgressPerc = (s.inProgress * 100.0) / s.registered;

        cout << "Course: " << Colors::BrightYellow << course.Name << Colors::Reset
            << " (ID: " << Colors::BrightMagenta << id << Colors::Reset << ")\n";
        cout << "  Registered Students: " << Colors::Green << s.registered << Colors::Reset << endl;
        cout << "  Passed: " << Colors::BrightGreen << s.passed << Colors::Reset << " (" << passPerc << "%)\n";
        cout << "  Failed: " << Colors::BrightRed << s.failed << Colors::Reset << " (" << failPerc << "%)\n";
        cout << "  In Progress: " << Colors::BrightCyan << s.inProgress << Colors::Reset << " (" << inProgressPerc
            << "%)\n";
        cout << "-----------------------------\n";

        if (s.registered > maxRegistered) {
            maxRegistered = s.registered;
            mostRegisteredID = id;
        }
        if (s.registered < minRegistered) {
            minRegistered = s.registered;
            leastRegisteredID = id;
        }
    }

    // Summary of most and least registered courses
    cout << Colors::Cyan << "\n==== Summary ====" << Colors::Reset << endl;
    if (mostRegisteredID != -1) {
        for (auto& course : Courses) {
            if (course.label == mostRegisteredID) {
                cout << Colors::BrightGreen << "Most Registered Course: " << Colors::Reset
                    << course.Name << " (" << maxRegistered << " students)\n";
                break;
            }
        }
    }
    if (leastRegisteredID != -1) {
        for (auto& course : Courses) {
            if (course.label == leastRegisteredID) {
                cout << Colors::BrightRed << "Least Registered Course: " << Colors::Reset
                    << course.Name << " (" << minRegistered << " students)\n";
                break;
            }
        }
    }
}

