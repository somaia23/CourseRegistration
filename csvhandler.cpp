#include "csvhandler.h"
#include <algorithm>
#include <filesystem>

CSVHandler::CSVHandler(const std::string& filename) : filename(filename) {
    fileExists = std::filesystem::exists(filename);
    if (fileExists) {
        readCSV();
    }
}

bool CSVHandler::readCSV() {
    std::ifstream file(filename);
    if (!file.is_open()) {
      //  std::cerr << "Error: Could not open file " << filename << std::endl;
        return false;
    }

    data.clear();
    headers.clear();

    std::string line;

    // Read headers
    if (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string cell;

        while (std::getline(ss, cell, ',')) {
            headers.push_back(cell);
        }
    }

    // Read data
    while (std::getline(file, line)) {
        std::vector<std::string> row;
        std::stringstream ss(line);
        std::string cell;

        while (std::getline(ss, cell, ',')) {
            row.push_back(cell);
        }

        if (row.size() == headers.size()) {
            data.push_back(row);
        }
    }

    file.close();
    return true;
}

bool CSVHandler::writeCSV() {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << " for writing" << std::endl;
        return false;
    }

    // Write headers
    for (size_t i = 0; i < headers.size(); ++i) {
        file << headers[i];
        if (i < headers.size() - 1) {
            file << ",";
        }
    }
    file << "\n";

    // Write data
    for (const auto& row : data) {
        for (size_t i = 0; i < row.size(); ++i) {
            file << row[i];
            if (i < row.size() - 1) {
                file << ",";
            }
        }
        file << "\n";
    }

    file.close();
    return true;
}

bool CSVHandler::createCSV(const std::vector<std::string>& headers) {
    this->headers = headers;
    this->data.clear();

    return writeCSV();
}

std::vector<std::vector<std::string>> CSVHandler::getData() const {
    return data;
}

std::vector<std::string> CSVHandler::getHeaders() const {
    return headers;
}

int CSVHandler::findRecord(const std::string& columnName, const std::string& value) {
    // Find the column index
    auto it = std::find(headers.begin(), headers.end(), columnName);
    if (it == headers.end()) {
        return -1; // Column not found
    }

    int columnIndex = std::distance(headers.begin(), it);

    // Search for the value in the column
    for (size_t i = 0; i < data.size(); ++i) {
        if (data[i][columnIndex] == value) {
            return static_cast<int>(i);
        }
    }

    return -1; // Record not found
}

bool CSVHandler::addRecord(const std::vector<std::string>& record) {
    if (record.size() != headers.size()) {
        std::cerr << "Error: Record size does not match header size" << std::endl;
        return false;
    }

    data.push_back(record);
    return true;
}

bool CSVHandler::updateRecord(int recordIndex, const std::vector<std::string>& newRecord) {
    if (recordIndex < 0 || recordIndex >= static_cast<int>(data.size())) {
        std::cerr << "Error: Invalid record index" << std::endl;
        return false;
    }

    if (newRecord.size() != headers.size()) {
        std::cerr << "Error: Record size does not match header size" << std::endl;
        return false;
    }

    data[recordIndex] = newRecord;
    return true;
}

bool CSVHandler::deleteRecord(int recordIndex) {
    if (recordIndex < 0 || recordIndex >= static_cast<int>(data.size())) {
        std::cerr << "Error: Invalid record index" << std::endl;
        return false;
    }

    data.erase(data.begin() + recordIndex);
    return true;
}

bool CSVHandler::exists() const {
    return fileExists;
}

void CSVHandler::displayRecords() {
    // Display headers
    for (size_t i = 0; i < headers.size(); ++i) {
        std::cout << headers[i] << "\t";
    }
    std::cout << std::endl;

    // Display separator
    for (size_t i = 0; i < headers.size(); ++i) {
        std::cout << std::string(headers[i].length() + 8, '-');
    }
    std::cout << std::endl;

    // Display data
    for (const auto& row : data) {
        for (const auto& cell : row) {
            std::cout << cell << "\t";
        }
        std::cout << std::endl;
    }
}
