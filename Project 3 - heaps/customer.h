#pragma once
#include <cstdlib>
#include<string>
using namespace std;

class customer {
private:
    string name_;
    int service_time_;
    int priority_level_;
public:
    customer(string name = "Unknown", int service_time = 0);
    void SetPriorityLevel();
    void SetServiceTime();
    bool operator<(const customer& other) const;
    bool operator>(const customer& other) const;

    int getServiceTime() const;

};

