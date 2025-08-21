#include "Admin.h"
#include "Validation.h"
#include "Student.h"
#include "Course.h"
#include"Colors.h"
#include "csvhandler.h"
#include "GradeCSVManager.h"
#include <iomanip>  // Required for setprecision

int Student::ID = 0;

Student::Student() : grade(100, -2) {};
Student::Student(string username, string email, string password, int level, int id) {
    grade.resize(100, -2);
    Username = username;
    Email = email;
    Password = password;
    Level = level;
    label = id;
}
void Student::StudentRegister(vector<Student>& Students, map<string, string>& Student_map) {
    string x;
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

    cout << Colors::Cyan << "Enter your level: " << Colors::Reset;
    Validation::validInt(x, 4, 0);
    Level = stoi(x);
    if (Student_map[Email].empty()) {
        ID++;
        cout << endl;
        cout << Colors::BrightGreen;
        cout << "\n=============================\n";
        cout << "    Registration Successful   \n";
        cout << "=============================\n";
        cout << Colors::Reset << endl;

        cout << Colors::Cyan << "Your ID is : " << Colors::Reset << ID << endl;
        Student s(Username, Email, Password, Level, ID);
        Student_map[Email] = Password;
        Students.push_back(s);
        CSVHandler handler("student_data.csv");
        if (!handler.exists()) {
            handler.createCSV({ "Username", "Email", "Password", "Level", "ID" });
        }
        handler.addRecord({ Username, Email, Password, to_string(Level), to_string(ID) });
        handler.writeCSV();

    }
    else {
        cout << Colors::BrightRed << "\n? This email already exists. Please use a different one.\n" << Colors::Reset << endl;
    }
}
int Student::loginS(map<string, string>& Student_map, vector<Student>& Students) {
    bool e = 0;
    CSVHandler handler("student_data.csv");
    vector<vector<string>> rows = handler.getData();
    //Students.clear();

    for (const auto& row : rows) {
        if (row.size() >= 5) {
            Student s(row[0], row[1], row[2], stoi(row[3]), stoi(row[4]));
            Students.push_back(s);
            Student_map[row[1]] = row[2];
        }
    }
    while (!e) {
        cout << Colors::Cyan << "Enter Your Email: " << Colors::Reset << endl;
        getline(cin, Email);
        e = Validation::validEmail(Email);
    }
    do {
        cout << Colors::Cyan << "Enter your password (minimum 8 characters): " << Colors::Reset;
        getline(cin, Password);
    } while (Password.size() < 8);

    for (int i = 0; i < Students.size(); i++) {

        if (Students[i].Email == Email && Students[i].Password == Password) {
            cout << Colors::BrightGreen << " Logged in successfully." << Colors::Reset << endl << endl;
            return i;
        }
        else if (Students[i].Email == Email && Students[i].Password != Password) {
            cout << Colors::BrightRed << " Incorrect password!" << Colors::Reset << endl << endl;
        }
    }
    return -1;
}
void Student::MainScreen(map<int, string>& InfCourse, vector<vector<int>>& Graph, vector<vector<int>>& AntiGraph, vector<Course>& Courses,
    Student& student, queue<pair<int, string>>& req, vector<Student>& Students) {
    string x;
    while (true) {
        cout << Colors::Magenta << "1) Add course" << endl
            << "2) View grades" << endl
            << "3) Make a report" << endl
            << "4) View Prerequisites" << endl
            << "5) Withdraws" << endl
            << "6) Available Courses" << endl
            << "7) View your profile" << endl
            << "8) Exit" << Colors::Reset << endl;

        int choice;
        Validation::validInt(x, 8, 0);
        choice = stoi(x);
        Student s;
        if (choice == 1) {
            s.Addcourse(InfCourse, Graph, Courses, student);
        }
        else if (choice == 2) {
            GradeCSVManager::loadGradesFromCSV(student);
            s.ViewGrades(InfCourse, student);
        }
        else if (choice == 3) {
            if (Courses.empty()) {
                cout << Colors::BrightRed << "No courses available to view at the moment." << Colors::Reset << endl;
                MainScreen(InfCourse, Graph, AntiGraph, Courses, student, req, Students);
            }
            s.MakeReport(InfCourse, student);
        }
        else if (choice == 4) {
            Course::ViewAllCourses(InfCourse, Graph, Courses);
        }
        else if (choice == 5) {
            s.WithdrawCourse(student, req, Courses, InfCourse);
        }
        else if (choice == 6) {
            s.ViewAvailableCourses(AntiGraph, student, Courses, Graph, InfCourse);
        }
        else if (choice == 7) {
            s.ViewProfile(student);
        }
        else if (choice == 8) {
            break;
        }
    }
};
bool Student::CheckPrerequisites(int ID, vector<vector<int>> Graph, Student student) { // need
    if (Graph[ID].empty()) {
        return true;
    }
    else {
        for (auto i : Graph[ID]) {
            if (student.grade[i] < 60)return false;
        }
    }
    return true;
}
void Student::ViewProfile(Student student) {
    cout << endl;
    cout << Colors::BgWhite << Colors::BrightBlack << "                                                         Your profile                                                   " << Colors::Reset << endl;
    cout << Colors::White << "                                                       ----------------" << Colors::Reset << endl;
    cout << Colors::Blue << "                                           ID : " << student.label << Colors::Reset << endl;
    cout << Colors::Blue << "                                           Name : " << student.Username << Colors::Reset << endl;
    cout << Colors::Blue << "                                           Level : " << student.Level << Colors::Reset << endl;
    cout << Colors::Blue << "                                           Email : " << student.Email << Colors::Reset << endl;
    cout << Colors::Blue << "                                           Password : " << student.Password << Colors::Reset << endl;
    cout << Colors::Reset << endl;
}
void Student::Addcourse(map<int, string> InfCourse, vector<vector<int>> Graph, vector<Course>& Courses, Student& student) {
    vector<int>ids;
    string x;
    if (Courses.empty()) {
        cout << Colors::Yellow << "There are no available courses right now!" << Colors::Reset << endl;
    }
    else {
        int ChoiceCourse = 0;
        while (true) {
            for (int i = 1; i <= Course::ID; ++i) {
                if (!InfCourse[i].empty())
                    cout << Colors::BrightCyan << i << " " << InfCourse[i] << Colors::Reset << endl,
                    ids.push_back(i);
            }
            cout << Colors::BrightCyan << Course::ID + 1 << " Exit" << Colors::Reset << endl;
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
            ChoiceCourse = stoi(x);
            if (student.grade[ChoiceCourse] != -2) {
                cout << Colors::Yellow << "You've already registered for this course. Please select a different one." << Colors::Reset << endl;
            }
            else {
                break;
            }
        }
        if (CheckPrerequisites(ChoiceCourse, Graph, student)) {
            student.grade[ChoiceCourse] = -1;
            CSVHandler handler("enrollments.csv");
            if (!handler.exists()) {
                handler.createCSV({ "StudentID", "CourseID" });
            }
            handler.addRecord({ to_string(student.label), to_string(ChoiceCourse) });
            handler.writeCSV();
            cout << Colors::BrightGreen << "The course has been added successfully." << Colors::Reset << endl;


        }
        else {
            vector<int> notRegestered;
            vector<int> failed;
            vector<int> needExam;
            for (auto id : Graph[ChoiceCourse]) {
                if (student.grade[id] == -2) {
                    notRegestered.push_back(id);
                }
                else if (student.grade[id] == -1) {
                    needExam.push_back(id);
                }
                else if (student.grade[id] >= 0 && student.grade[id] < 60) {
                    failed.push_back(id);
                }
            }
            if (!notRegestered.empty()) {
                cout << "Courses You have to register: " << endl;
                for (auto id : notRegestered)
                    cout << InfCourse[id] << " ";
            }
            cout << endl;
            if (!needExam.empty()) {
                cout << Colors::Magenta << "These courses have pending exams:" << Colors::Reset << endl;
                for (auto id : needExam)
                    cout << Colors::BrightCyan << InfCourse[id] << " " << Colors::Reset;
            }
            cout << endl;
            if (!failed.empty()) {
                cout << Colors::Magenta << "You must pass the following courses first: " << Colors::Reset << endl;
                for (auto id : failed)
                    cout << Colors::BrightCyan << InfCourse[id] << " " << Colors::Reset;
            }
            cout << endl;
        }
    }
    return;

}
void Student::ViewGrades(map<int, string> InfCourse, Student student) {
    vector<int> notCompleted;
    vector<int> failed;
    vector<int> pass;
    GradeCSVManager::loadGradesFromCSV(student);

    for (int i = 1; i < student.grade.size(); ++i) {
        if (student.grade[i] >= 0 && student.grade[i] < 60) {
            failed.push_back(i);
        }
        else if (student.grade[i] == -1) {
            notCompleted.push_back(i);
        }
        else if (student.grade[i] >= 60) {
            pass.push_back(i);
        }
    }
    if (notCompleted.empty() && failed.empty() && pass.empty()) {
        cout << Colors::BrightYellow << "No grades are available to display at the moment." << Colors::Reset << endl;
    }
    else {
        if (!notCompleted.empty()) {
            cout << Colors::Magenta << "In-progress courses: " << Colors::Reset << endl;
            for (auto id : notCompleted)
                cout << Colors::BrightCyan << InfCourse[id] << " " << Colors::Reset;
            cout << endl;
        }
        if (!pass.empty()) {
            cout << Colors::Magenta << "Courses you�ve passed: " << Colors::Reset << endl;
            for (auto id : pass)
                cout << Colors::BrightCyan << InfCourse[id] << ", grade : " << student.grade[id] << Colors::Reset << endl;
        }
        if (!failed.empty()) {
            cout << Colors::Magenta << "Courses you didn�t pass: " << Colors::Reset << endl;
            for (auto id : failed)
                cout << Colors::BrightCyan << InfCourse[id] << ", grade : " << student.grade[id] << Colors::Reset << endl;
        }
    }
}
void Student::ViewAvailableCourses(vector<vector<int>> AntiGraph, Student student, vector<Course>& Courses, vector<vector<int>> Graph, map<int, string> InfCourse) {
    set<int> availableCourses;

    for (int i = 1; i < Graph.size(); ++i) {
        if (Graph[i].empty() && i < student.grade.size() && student.grade[i] == -2 && !InfCourse[i].empty()) {
            availableCourses.insert(i);
        }
    }

    for (int i = 1; i < student.grade.size(); ++i) {
        if (student.grade[i] >= 60) {
            for (int neighbor : AntiGraph[i]) {
                if (student.grade[neighbor] == -2 && CheckPrerequisites(neighbor, Graph, student)) {
                    availableCourses.insert(neighbor);
                }
            }
        }
    }

    if (!availableCourses.empty()) {
        cout << Colors::Magenta << "Courses currently available for you: " << Colors::Reset << endl;
        for (int courseID : availableCourses) {
            cout << Colors::BrightCyan << courseID << ": " << InfCourse[courseID] << Colors::Reset << endl;
        }
    }
    else {
        cout << Colors::BrightYellow << "No courses are available for registration at the moment." << Colors::Reset << endl;

    }

}
void Student::WithdrawCourse(Student& student, queue<pair<int, string>>& req, vector<Course>& Courses, map<int, string>& InfCourse) {
    //the function make the grade[course]= -3
    // push the reqiest in queue that send to Admin
    // if The Admin accept the request  grade[course] will become -2 if not will bacame -1 
    vector<int>ids;
    string x;
    bool reg = 0;
    for (auto r : student.grade) {
        if (r != -2) reg = 1;
    }
    if (!reg) {
        cout << Colors::Yellow << "You haven't registered for any courses yet." << Colors::Reset << endl;
        return;
    }
    if (Courses.empty()) {
        cout << Colors::Yellow << "Unfortunately, there are no courses available at the moment." << Colors::Reset << endl;
        return;
    }
    else {
        int ChoiceCourse;
        string description;
        while (true) {
            for (int i = 1; i <= Course::ID; ++i) {
                if (!InfCourse[i].empty())
                    cout << Colors::BrightCyan << i << " " << InfCourse[i] << Colors::Reset << endl, ids.push_back(i);
            }
            cout << Colors::BrightCyan << Course::ID + 1 << " Exit" << Colors::Reset << endl;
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
            ChoiceCourse = stoi(x);
            if (student.grade[ChoiceCourse] == -2)
                cout << Colors::BrightRed << "This course is not registered. You can't withdraw from it. Please choose another course." << Colors::Reset << endl;

            else if (student.grade[ChoiceCourse] == -3)
            {
                cout << Colors::BrightGreen << "Your request has already been processed and sent." << Colors::Reset << endl;

                return;
            }
            else  if (student.grade[ChoiceCourse] != -1)
                cout << Colors::Yellow << "You already have an exam scheduled for this course. Please choose another." << Colors::Reset << endl;
            else {
                cout << Colors::Magenta << "What is the reason for withdrawing from this course?" << Colors::Reset << endl;
                while (true) {
                    getline(cin, description);
                    if (description.empty())
                        cout << Colors::BrightCyan << "The description cannot be empty. Please provide details." << Colors::Reset << endl;

                    else break;
                }
                student.grade[ChoiceCourse] = -3;
                req.push({ student.label,description });
                cout << Colors::Blue << "Your request has been sent. Please wait for it to be reviewed." << Colors::Reset << endl;

                return;
            }

        }

    }
}
void Student::MakeReport(map<int, string>& InfCourse, Student& student) {
    // Border for the report
    const string border = "============================================";

    // Print top border and title
    cout << Colors::Cyan << border << Colors::Reset << endl;
    cout << Colors::Cyan << "|            Student Report               |" << Colors::Reset << endl;
    cout << Colors::Cyan << border << Colors::Reset << endl;

    // Print Name and ID
    cout << Colors::Yellow << "| Name: " << Colors::Reset << student.Username << "|";
    cout << Colors::Yellow << "          | ID: " << Colors::Reset << student.label << "|" << endl;
    cout << Colors::Cyan << "|-----------------------------------------|" << Colors::Reset << endl;

    double totalGradePoints = 0;
    int coursesCounted = 0;
    bool reg = 0;

    // Check if student has registered for any course
    for (auto r : student.grade) {
        if (r != -2) reg = 1;
    }

    if (!reg) {
        cout << Colors::Yellow << "| You haven't registered for any course yet.|" << Colors::Reset << endl;
        cout << Colors::Cyan << border << Colors::Reset << endl;
        return;
    }

    // Print Courses Taken header
    cout << Colors::Magenta << "| Courses Taken:                           |" << Colors::Reset << endl;
    cout << Colors::Cyan << "|-----------------------------------------|" << Colors::Reset << endl;

    // Loop through courses and display grades
    for (int i = 1; i < student.grade.size(); ++i) {
        if (student.grade[i] == -1) {
            cout << Colors::BrightYellow << "| - " << Colors::Reset << InfCourse[i] << " | Grade: In Progress  |" << endl;
        }
        else if (student.grade[i] >= 0) {
            double gradePoint = 0.0;
            if (student.grade[i] >= 90) gradePoint = 4.0;    // A
            else if (student.grade[i] >= 80) gradePoint = 3.0; // B
            else if (student.grade[i] >= 70) gradePoint = 2.0; // C
            else if (student.grade[i] >= 60) gradePoint = 1.0; // D
            else gradePoint = 0.0;                              // F

            cout << Colors::BrightGreen << "| - " << Colors::Reset << InfCourse[i] << " | Grade: " << student.grade[i] << " | Grade Points: " << gradePoint << " |" << endl;
            totalGradePoints += gradePoint;
            coursesCounted++;
        }
    }

    // Print GPA
    cout << Colors::Cyan << "|------------------------------------------|" << Colors::Reset << endl;
    if (coursesCounted > 0) {
        double gpa = totalGradePoints / coursesCounted;
        if (gpa > 4.0) gpa = 4.0;  // Ensure GPA doesn't exceed 4.0
        cout << Colors::Cyan << "| Overall GPA: " << fixed << setprecision(2) << gpa << "                   |" << Colors::Reset << endl;
    }
    else {
        cout << Colors::Yellow << "| Overall GPA: No completed courses yet   |" << Colors::Reset << endl;
    }

    // Print bottom border
    cout << Colors::Cyan << border << Colors::Reset << endl;
}



// Fady ----->>   Addcourse / ViewAvailableCourses / CheckPrerequisites 
// Ereny ----->>   WithdrawCourse / RecieveRequest / viewAllCourses  / viewAllCourses-Specific-Hours
// Bavly SH ---->> viewGrades / AssignGrades / Files
// Reem --->> MakeReport / ViewProfile / AdminCourseStatistics
// Somaia --->>  login / Register / DeleteCourse
// Bavly MA --->> EditCourses / Validition
// Arsanious --->> AddCourses / HasCycle
