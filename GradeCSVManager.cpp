#include "GradeCSVManager.h"
#include <iostream>
#include <string>
#include <sstream>

const std::string GradeCSVManager::GRADES_CSV = "grades.csv";
const std::string GradeCSVManager::ENROLLMENTS_CSV = "enrollments.csv";

bool GradeCSVManager::loadGradesFromCSV(Student& student) {
    // Initialize CSV files if they don't exist
    if (!initializeCSVFiles()) {
        return false;
    }

    // Reset student's grade vector to default (-2 means not registered)
    for (int i = 0; i < student.grade.size(); i++) {
        student.grade[i] = -2;
    }

    // Load enrollments (courses student is registered for but hasn't taken exam yet)
    CSVHandler enrollmentsHandler(ENROLLMENTS_CSV);
    if (enrollmentsHandler.exists() && enrollmentsHandler.readCSV()) {
        std::vector<std::vector<std::string>> enrollmentData = enrollmentsHandler.getData();

        // Process each enrollment
        for (const auto& row : enrollmentData) {
            if (row.size() >= 2) {
                int studentID = std::stoi(row[0]);
                int courseID = std::stoi(row[1]);

                // If this enrollment belongs to the current student
                if (studentID == student.label) {
                    // Mark as registered but not graded yet (-1)
                    student.grade[courseID] = -1;
                }
            }
        }
    }

    // Load grades (courses student has taken exam for)
    CSVHandler gradesHandler(GRADES_CSV);
    if (gradesHandler.exists() && gradesHandler.readCSV()) {
        std::vector<std::vector<std::string>> gradeData = gradesHandler.getData();

        // Process each grade
        for (const auto& row : gradeData) {
            if (row.size() >= 3) {
                int studentID = std::stoi(row[0]);
                int courseID = std::stoi(row[1]);
                int grade = std::stoi(row[2]);

                // If this grade belongs to the current student
                if (studentID == student.label) {
                    // Set the grade
                    student.grade[courseID] = grade;
                }
            }
        }
    }

    return true;
}

bool GradeCSVManager::saveGradeToCSV(int studentID, int courseID, int grade) {
    // Initialize CSV files if they don't exist
    if (!initializeCSVFiles()) {
        return false;
    }

    // Load existing grades
    CSVHandler gradesHandler(GRADES_CSV);
    if (!gradesHandler.exists() || !gradesHandler.readCSV()) {
        return false;
    }

    // Check if grade already exists
    std::vector<std::vector<std::string>> data = gradesHandler.getData();
    int recordIndex = -1;

    for (size_t i = 0; i < data.size(); i++) {
        if (data[i].size() >= 3 &&
            std::stoi(data[i][0]) == studentID &&
            std::stoi(data[i][1]) == courseID) {
            recordIndex = i;
            break;
        }
    }

    // Prepare record
    std::vector<std::string> record = {
        std::to_string(studentID),
        std::to_string(courseID),
        std::to_string(grade)
    };

    // Update or add record
    if (recordIndex >= 0) {
        // Update existing record
        gradesHandler.updateRecord(recordIndex, record);
    }
    else {
        // Add new record
        gradesHandler.addRecord(record);
    }

    // Write changes to file
    return gradesHandler.writeCSV();
}

bool GradeCSVManager::initializeCSVFiles() {
    // Initialize grades CSV if it doesn't exist
    CSVHandler gradesHandler(GRADES_CSV);
    if (!gradesHandler.exists()) {
        if (!gradesHandler.createCSV({ "StudentID", "CourseID", "Grade" })) {
            std::cerr << "Error: Could not create grades CSV file." << std::endl;
            return false;
        }
    }

    // Initialize enrollments CSV if it doesn't exist
    CSVHandler enrollmentsHandler(ENROLLMENTS_CSV);
    if (!enrollmentsHandler.exists()) {
        if (!enrollmentsHandler.createCSV({ "StudentID", "CourseID" })) {

            return false;
        }
    }

    return true;
}
