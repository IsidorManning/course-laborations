/** main.cpp
 * 
 * @name Isior Manning
 * @class CS2C with Prof. David Harden
 * @date 04/09/2024
 * 
 * This file includes necessary function to simulate 
 * an operating bank with customers.
*/

#include <queue>
#include <iostream>
#include <fstream>

using namespace std;


// Forward declarations: we use these so that main() can be 
// the first function in the file.
class Customer;

class Event;

bool processArrival(Event arrivalEvent, priority_queue<Event> &eventListPQueue, 
queue<Customer> &bankQueue, bool tellerAvailable);

bool processDeparture(Event departureEvent, std::priority_queue<Event> &eventListPQueue, 

queue<Customer> &bankQueue, bool tellerAvailable);

void simulate();






/**
 * @brief Main function that runs the simulation
 */
int main() {
    simulate();

    return 0;
}



/**
 * @brief Represents a customer in the bank.
 */
class Customer {
    public:
        int arrivalTime;
        int transactionTime;
        int customerID;

        /**
         * @brief Constructor for Customer class.
         * 
         * @param _arrivalTime Time at which the customer arrives.
         * 
         * @param _transactionTime Time required for the customer's transaction.
         * 
         * @param _customerID Unique identifier for the customer.
         */
        Customer(int _arrivalTime, int _transactionTime, int _customerID) :
            arrivalTime(_arrivalTime), 
            transactionTime(_transactionTime),
            customerID(_customerID) {}
};



/**
 * @brief Represents an event in the bank (arrival or departure).
 */
class Event {
    public:
        Customer customer;
        bool isArrival;

        /**
         * @brief Constructor for Event class.
         * 
         * @param _customer The customer associated with the event.
         * 
         * @param _isArrival Indicates whether the event is an arrival or departure.
         */
        Event(Customer _customer, bool _isArrival) :
            customer(_customer), 
            isArrival(_isArrival) {}

        /**
         * @brief Comparison operator for Event class needed for priority queue
         * 
         * @details Compares events based on their arrival time.
         * 
         * @param other Another Event object to compare with.
         * 
         * @return True if this event has a later arrival time than the other event.
         */
        bool operator<(const Event& other) const {
            return customer.arrivalTime > other.customer.arrivalTime;
        }    
};



/**
 * @brief Process an arrival event.
 * 
 * @param arrivalEvent The arrival event to be processed.
 * 
 * @param eventListPQueue The priority queue of events.
 * 
 * @param bankQueue The queue of customers waiting in the bank.
 * 
 * @param tellerAvailable Indicates whether a teller is available.
 * 
 * @return Updated value of tellerAvailable.
 */
bool processArrival(Event arrivalEvent, priority_queue<Event> &eventListPQueue, 
queue<Customer> &bankQueue, bool tellerAvailable) {
    eventListPQueue.pop();

    Customer customer = arrivalEvent.customer;

    // If no customers are waiting and a teller is available, 
    // customer is served immediately
    if (bankQueue.empty() && tellerAvailable) {
        int departureTime = customer.arrivalTime + customer.transactionTime;        
        customer.arrivalTime = departureTime;

        // Schedule departure event for this customer
        Event newDepartureEvent = Event(customer, false);
        eventListPQueue.push(newDepartureEvent);

        tellerAvailable = false;
    }
    // Otherwise, customer joins the queue
    else bankQueue.push(customer);

    return tellerAvailable;
}



/**
 * @brief Process a departure event.
 * 
 * @param departureEvent The departure event to be processed.
 * 
 * @param eventListPQueue The priority queue of events.
 * 
 * @param bankQueue The queue of customers waiting in the bank.
 * 
 * @param tellerAvailable Indicates whether a teller is available.
 * 
 * @return Updated value of tellerAvailable.
 */
bool processDeparture(Event departureEvent, priority_queue<Event> &eventListPQueue, 
queue<Customer> &bankQueue, bool tellerAvailable) {
    eventListPQueue.pop();
    
    if (!bankQueue.empty()) {
        // If there are customers waiting in the queue, serve the next customer
        Customer customer = bankQueue.front();
        bankQueue.pop();

        // Calculate departure time for the served customer
        int departureTime = departureEvent.customer.arrivalTime + customer.transactionTime;
        customer.arrivalTime = departureTime;
        Event newDepartureEvent = Event(customer, false);

        // Schedule departure event for the served customer
        eventListPQueue.push(newDepartureEvent);
    }
    else tellerAvailable = true;

    return tellerAvailable;
}



/**
 * @brief Fetches data from an input file and fills the event priority queue.
 * 
 * @details Reads arrival time and transaction time of customers from the input file,
 * creates Customer objects, and generates corresponding arrival events. These events
 * are then pushed into the priority queue. Additionally, calculates the initial
 * waiting time based on the arrival and transaction times of customers.
 * 
 * @param eventListPQueue The priority queue to store the generated arrival events.
 * 
 * @param waitingTimeTotal Reference to a variable to accumulate the
 * initial waiting time of customers.
 * 
 * @return The total number of customers fetched from the input file.
 */
int fetchData(priority_queue<Event> &eventListPQueue, float &waitingTimeTotal) {
    int numCustomers = 0;

    ifstream inFile("in1.txt");
    int arrivalTime, transactionTime;
    while (inFile >> arrivalTime >> transactionTime) {
        Customer newCustomer(arrivalTime, transactionTime, ++numCustomers);
        Event newArrivalEvent(newCustomer, true); // All events are initially arrivals
        eventListPQueue.push(newArrivalEvent);
        // Calculate initial waiting time
        waitingTimeTotal += -arrivalTime - transactionTime;
    }

    return numCustomers;
}



/**
 * @brief High-level function that simulates a bank system.
 * 
 * @details Reads customer data from an input file, creates arrival events
 * for each customer, and processes these events to simulate the operation
 * of a bank system. Tracks the availability of tellers, manages customer
 * queues, and calculates statistics such as the total number of customers
 * processed and the average waiting time.
 */
void simulate() {
    cout << "Simulation Begins" << endl;
    bool tellerAvailable = true;
    float waitingTimeTotal = 0;

    queue<Customer> bankQueue;
    priority_queue<Event> eventListPQueue;

    size_t numCustomers = fetchData(eventListPQueue, waitingTimeTotal);

    while (!eventListPQueue.empty()) {
        Event newEvent = eventListPQueue.top();
        int currentTime = newEvent.customer.arrivalTime;

        cout << "Processing customer #" << newEvent.customer.customerID << " ";
        
        if (newEvent.isArrival) {
            cout << "arrival at time: " << currentTime << endl;
            tellerAvailable = processArrival(newEvent, eventListPQueue, bankQueue, tellerAvailable);
        } else {
            cout << "departure at time: " << currentTime << endl;
            tellerAvailable = processDeparture(newEvent, eventListPQueue, bankQueue, tellerAvailable);
            waitingTimeTotal += currentTime;
        }
    }

    cout << "Final Statistics: " << endl; 
    cout << "    Total number of people processed: " << numCustomers << endl; 
    cout << "    Average amount of time spent waiting: " << (waitingTimeTotal / numCustomers) << endl; 
} 
