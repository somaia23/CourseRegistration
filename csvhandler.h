#ifndef CSVHANDLER_H
#define CSVHANDLER_H

#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>

class CSVHandler {
protected:
    std::string filename;
    std::vector<std::vector<std::string>> data;
    std::vector<std::string> headers;
    bool fileExists;

public:
    CSVHandler(const std::string& filename);
    virtual ~CSVHandler() = default;

    // Read all data from CSV file
    bool readCSV();

    // Write all data to CSV file
    bool writeCSV();

    // Create a new CSV file with headers
    bool createCSV(const std::vector<std::string>& headers);

    // Get all data from the CSV
    std::vector<std::vector<std::string>> getData() const;

    // Get headers from the CSV
    std::vector<std::string> getHeaders() const;

    // Find a record by value in a specific column
    int findRecord(const std::string& columnName, const std::string& value);

    // Add a new record to the CSV
    bool addRecord(const std::vector<std::string>& record);

    // Update a record in the CSV
    bool updateRecord(int recordIndex, const std::vector<std::string>& newRecord);

    // Delete a record from the CSV
    bool deleteRecord(int recordIndex);

    // Check if the file exists
    bool exists() const;

    // Display all records in the CSV
    void displayRecords();
};

#endif // CSVHANDLER_H
