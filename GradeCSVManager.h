#ifndef GRADECSVMANAGER_H
#define GRADECSVMANAGER_H

#include <vector>
#include <map>
#include <string>
#include "Student.h"
#include "csvhandler.h"

class GradeCSVManager {
private:
    static const std::string GRADES_CSV;
    static const std::string ENROLLMENTS_CSV;

public:
    // Load grades from CSV files into student's grade vector
    static bool loadGradesFromCSV(Student& student);

    // Save a grade to CSV
    static bool saveGradeToCSV(int studentID, int courseID, int grade);

    // Initialize CSV files if they don't exist
    static bool initializeCSVFiles();
};

#endif // GRADECSVMANAGER_H
