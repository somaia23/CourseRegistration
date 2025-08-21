#include "CourseCSVManager.h"
#include "Course.h"
#include <iostream>
#include <string>
#include <sstream>
using namespace std;

const string CourseCSVManager::COURSES_CSV = "courses.csv";
const string CourseCSVManager::DEPENDENCIES_CSV = "course_dependencies.csv";

bool CourseCSVManager::loadCoursesFromCSV(
    vector<Course>& Courses,
    map<int, string>& InfCourse,
    vector<vector<int>>& Graph,
    vector<vector<int>>& AntiGraph
) {
    // Initialize CSV files if they don't exist
    if (!initializeCSVFiles()) {
        return false;
    }

    // Load courses
    CSVHandler coursesHandler(COURSES_CSV);
    if (!coursesHandler.exists() || !coursesHandler.readCSV()) {
        cerr << "Error: Could not read courses CSV file." << endl;
        return false;
    }

    // Clear existing data
    Courses.clear();
    InfCourse.clear();

    // Get course data
    vector<vector<string>> courseData = coursesHandler.getData();
    int maxID = 0;

    // Process each course
    for (const auto& row : courseData) {
        if (row.size() >= 4) { // ID, Name, Description, CreditHours
            int id = stoi(row[0]);
            string name = row[1];
            string description = row[2];
            int creditHours = stoi(row[3]);

            // Create course object
            Course course;
            course.label = id;
            course.Name = name;
            course.Description = description;
            course.CreditHours = creditHours;

            // Add to collections
            Courses.push_back(course);
            InfCourse[id] = name;

            // Track highest ID
            if (id > maxID) {
                maxID = id;
            }
        }
    }

    // Update Course::ID static counter to match highest ID
    Course::ID = maxID;

    // Load dependencies
    CSVHandler dependenciesHandler(DEPENDENCIES_CSV);
    if (!dependenciesHandler.exists() || !dependenciesHandler.readCSV()) {
        cerr << "Error: Could not read dependencies CSV file." << endl;
        return false;
    }

    // Get dependency data
    vector<vector<string>> dependencyData = dependenciesHandler.getData();

    // Process each dependency
    for (const auto& row : dependencyData) {
        if (row.size() >= 3) { // CourseID, PrerequisiteID, Type
            int courseID = stoi(row[0]);
            int prerequisiteID = stoi(row[1]);
            string type = row[2];

            // Update Graph and AntiGraph based on dependency type
            if (type == "prerequisite") {
                // Course requires prerequisite
                Graph[courseID].push_back(prerequisiteID);       // course needs prerequisite
                AntiGraph[prerequisiteID].push_back(courseID);
            }

        }
    }

    return true;
}

bool CourseCSVManager::saveCourseToCSV(const Course& course) {
    CSVHandler handler(COURSES_CSV);
    if (!handler.exists() || !handler.readCSV()) {
        return false;
    }

    // Check if course already exists
    int recordIndex = handler.findRecord("ID", to_string(course.label));

    vector<string> record = {
        to_string(course.label),
        course.Name,
        course.Description,
        to_string(course.CreditHours)
    };

    if (recordIndex >= 0) {
        // Update existing record
        return handler.updateRecord(recordIndex, record) && handler.writeCSV();
    }
    else {
        // Add new record
        return handler.addRecord(record) && handler.writeCSV();
    }
}

bool CourseCSVManager::saveDependencyToCSV(int courseID, int prerequisiteID, const string& type) {
    CSVHandler handler(DEPENDENCIES_CSV);
    if (!handler.exists() || !handler.readCSV()) {
        return false;
    }

    // Check if dependency already exists
    vector<vector<string>> data = handler.getData();
    for (size_t i = 0; i < data.size(); i++) {
        if (data[i].size() >= 3 &&
            stoi(data[i][0]) == courseID &&
            stoi(data[i][1]) == prerequisiteID &&
            data[i][2] == type) {
            // Dependency already exists
            return true;
        }
    }

    // Add new dependency
    vector<string> record = {
        to_string(courseID),
        to_string(prerequisiteID),
        type
    };

    return handler.addRecord(record) && handler.writeCSV();
}

bool CourseCSVManager::deleteCourseFromCSV(int courseID) {
    CSVHandler handler(COURSES_CSV);
    if (!handler.exists() || !handler.readCSV()) {
        return false;
    }

    // Find course record
    int recordIndex = handler.findRecord("ID", to_string(courseID));
    if (recordIndex < 0) {
        // Course not found
        return true;
    }

    // Delete course record
    return handler.deleteRecord(recordIndex) && handler.writeCSV();
}

bool CourseCSVManager::deleteDependenciesFromCSV(int courseID) {
    CSVHandler handler(DEPENDENCIES_CSV);
    if (!handler.exists() || !handler.readCSV()) {
        return false;
    }

    vector<vector<string>> data = handler.getData();
    vector<int> indicesToDelete;

    // Find all dependencies involving the course
    for (int i = data.size() - 1; i >= 0; i--) {
        if (data[i].size() >= 2 &&
            (stoi(data[i][0]) == courseID || stoi(data[i][1]) == courseID)) {
            indicesToDelete.push_back(i);
        }
    }

    // Delete dependencies in reverse order to avoid index shifting
    for (int index : indicesToDelete) {
        if (!handler.deleteRecord(index)) {
            return false;
        }
    }

    return handler.writeCSV();
}

bool CourseCSVManager::initializeCSVFiles() {
    // Initialize courses CSV if it doesn't exist
    CSVHandler coursesHandler(COURSES_CSV);
    if (!coursesHandler.exists()) {
        if (!coursesHandler.createCSV({ "ID", "Name", "Description", "CreditHours" })) {
            cerr << "Error: Could not create courses CSV file." << std::endl;
            return false;
        }
    }

    // Initialize dependencies CSV if it doesn't exist
    CSVHandler dependenciesHandler(DEPENDENCIES_CSV);
    if (!dependenciesHandler.exists()) {
        if (!dependenciesHandler.createCSV({ "CourseID", "PrerequisiteID", "Type" })) {
            cerr << "Error: Could not create dependencies CSV file." << endl;
            return false;
        }
    }

    return true;
}
