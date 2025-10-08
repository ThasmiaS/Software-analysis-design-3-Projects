#include "customer.h"
#include <cstdlib>

customer::customer(string name, int service_time) 
        : name_(name), service_time_(service_time) {
    SetPriorityLevel();
}

void customer::SetPriorityLevel(){
    priority_level_ = rand () % 101; //0 to 100
}

void customer::SetServiceTime(){
    service_time_ = rand () % 61; //0 to 60
}
//heap organizes customers by priority automatically
bool customer::operator<(const customer& other) const {
        return this->priority_level_ < other.priority_level_;
}

int customer::getServiceTime() const { return service_time_; }

bool customer::operator>(const customer& other) const {
    return other < *this;
}



