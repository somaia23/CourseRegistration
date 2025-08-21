#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <iomanip>  
#include <set>
#include <queue>
#ifndef DS_VALIDATION_H
#define DS_VALIDATION_H
using namespace std;

class Validation {
public:
    static vector<short> visitedNode;
    void static validInt(string& number, int MAX, bool zero);
    bool static validEmail(string email);
    void static validFloat(string& number, float MAX);
    int static validID(string& ID, vector<int>CoursesId);

};

#endif //DS_VALIDATION_H
