
#include "customer.h"
#include "MaxHeap.h"
#include <ctime>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

int main(){
    srand(time(0));
    vector<customer> history; // record of served customers
    //created 17 random customers --> store in max heap
    MaxHeap<customer> customerHeap;
    for (int i = 1; i <= 17; ++i) {
        string name = "Customer " + to_string(i);
        customer c(name, 0);
        customerHeap.insert(c);
    } 
    //served customers - update service time
    while (customerHeap.getSize() > 0) {
        customer served = customerHeap.deleteMax();

        // update service time 
        served.SetServiceTime();
        history.push_back(served); // record served customer
    }
    //sort served customers by service time -- sort(start it, end it, comparison fx)
    std::sort(history.begin(), history.end(), [](const customer& a, const customer& b) {
        return a.getServiceTime() < b.getServiceTime(); // if a < b, it returns true so a stays
        });
    cout << "Customers sorted by service time:" << endl;
    for (const auto& c : history) {
        cout << c.getServiceTime() << " ";
    }
    cout << endl;

    return 0;

}