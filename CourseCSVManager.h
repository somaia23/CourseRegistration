#ifndef COURSECSVMANAGER_H
#define COURSECSVMANAGER_H

#include <vector>
#include <map>
#include <string>
#include "Course.h"
#include "csvhandler.h"

class CourseCSVManager {
private:
    static const std::string COURSES_CSV;
    static const std::string DEPENDENCIES_CSV;
    static const std::string PREREQUISITE_CSV;

public:
    // Load courses and dependencies from CSV files
    static bool loadCoursesFromCSV(
        std::vector<Course>& Courses,
        std::map<int, std::string>& InfCourse,
        std::vector<std::vector<int>>& Graph,
        std::vector<std::vector<int>>& AntiGraph
    );

    // Save a course to CSV
    static bool saveCourseToCSV(const Course& course);

    // Save a dependency relationship to CSV
    static bool saveDependencyToCSV(int courseID, int prerequisiteID, const std::string& type);

    // Delete a course from CSV
    static bool deleteCourseFromCSV(int courseID);

    // Delete all dependencies for a course from CSV
    static bool deleteDependenciesFromCSV(int courseID);

    // Initialize CSV files if they don't exist
    static bool initializeCSVFiles();
};

#endif // COURSECSVMANAGER_H
