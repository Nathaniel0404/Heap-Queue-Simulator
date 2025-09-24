#include "queue_simulator.h"
#include "heap.hpp"





vector<Customer> QueueSimulator::simulateQueue(
   const vector<Customer>& customers) {
  int current_customer = 0;
  vector<Customer> output;
  vector<int> servers(_num_servers, 0);

  int server = 0;
  int current_time = 0;
  if (!_priority_order){
    //output = customers;
    vector<vector<Customer>> queues;
    for (int i = 0; i < _num_servers; i++) {
      vector<Customer> q;
      queues.push_back(q);
    }
    vector<Customer> queue;
    while (output.size() < customers.size()) {
      if (current_time == customers[current_customer].arrival_time()) {
        int shortest_index = 0;
        int min_size = queues[0].size();
        for (int i = 1; i < _num_servers; i++){
          if (queues[i].size() < min_size) {
            min_size = queues[i].size();
            shortest_index = i;
          }
        }
        queues[shortest_index].push_back(customers[current_customer]);
        current_customer += 1;
      }
      
      for (int i = 0; i < _num_servers; i++){
        if (servers[i] == 0 && !queues[i].empty()) {
          Customer next = queues[i][0];
          servers[i] = next.processing_time();
          next.set_service_time(current_time);
          output.push_back(next);
          queues[i].erase(queues[i].begin());
          servers[i] -= 1;
        } else if (servers[i] > 0) {
          servers[i] -= 1;
        }
      }
      current_time += 1;
    }
  } else {
    Heap<Customer> queue;
    vector<Heap<Customer>*> heaps;
    vector<Customer>  arrival = customers;

    for (int i = 0; i < _num_servers; i++) {
      Heap<Customer>* q = new Heap<Customer>;
      heaps.push_back(q);
    }

    while (output.size() < customers.size()) {
      if (current_time == customers[current_customer].arrival_time()) {
        int shortest_index = 0;
        int min_size = heaps[0]->size();
        for (int i = 1; i < _num_servers; i++){
          if (heaps[i]->size() < min_size) {  
            min_size = heaps[i]->size();
            shortest_index = i;
          }
        }
        customers[current_customer].set_compare_by_processing_time(true);
        heaps[shortest_index]->insert(customers[current_customer]);
        current_customer += 1;
      }
      for (int i = 0; i < _num_servers; i ++) {
        if (servers[i] == 0 && !heaps[i]->empty()) {
          Customer next = heaps[i]->extractMax();
          servers[i] = next.processing_time();
          next.set_service_time(current_time);
          output.push_back(next);
          servers[i] -= 1;
        } else if (servers[i] > 0) {
          servers[i] -= 1;;
        }
      }
      current_time += 1;
    }
    for (auto heap : heaps) {
      delete heap;
    }
  }

  return output;
}

int main(){

vector<Customer> customers{
        Customer(1, 20), Customer(2, 17), Customer(3, 15),
      Customer(4, 12), Customer(5, 10), Customer(6, 8), Customer(7, 7),
       Customer(8,6), Customer(9,5), Customer(10,4), Customer(11,3),
  };
QueueSimulator sim;
char priority;
int n_servers;

cout << "Multi-Queue \n";

cout << "Priority Queue? Y/N ";
cin >> priority;

cout << "Number of servers? ";
cin >> n_servers;

if (priority == 'Y') {
  cout << "Priority Queue: True \n";
} else {
  cout << "Priority Queue: False \n";
}

if (priority == 'Y') {
sim.set_priority_order(true);
}

sim.set_num_servers(n_servers);
cout << "Number of servers:  " << n_servers << "\n";

vector<Customer> output = sim.simulateQueue(customers);

int total_wait;
double n = 3.0 / 2;
for(auto v : output) {
  total_wait += v.service_time() - v.arrival_time();
}

double ave = total_wait / double(customers.size());



cout << "Average time: " << ave << " min";
}
