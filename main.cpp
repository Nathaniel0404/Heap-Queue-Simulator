

#include "queue_simulator.h"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

int main(){

    QueueSimulator sim;
     vector<Customer> customers = {Customer(0, 1)};
    vector<Customer> output = sim.simulateQueue(customers);
    std::cout << output[0].service_time();
    return 0;
}