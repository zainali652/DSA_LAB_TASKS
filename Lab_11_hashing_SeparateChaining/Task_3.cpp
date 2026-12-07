#include <iostream>
#include <string>
using namespace std;

// Employee class stores employee details
class Employee {
public:
    int id;
    string name;
    double salary;

    // Constructor initializes employee information
    Employee(int i, string n, double s) {
        id = i;
        name = n;
        salary = s;
    }
};

// Node class represents one employee in linked list
class Node {
public:
    Employee data;
    Node* next;

    // Constructor initializes node
    Node(Employee e) : data(e), next(nullptr) {}
};

// EmployeeHashTable manages employee records
class EmployeeHashTable {
private:
    static const int SIZE = 10;

    // Array of linked-list pointers
    Node* table[SIZE];

    // Hash function uses Employee ID % 10
    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    // Constructor initializes empty hash table
    EmployeeHashTable() {
        for (int i = 0; i < SIZE; i++) {
            table[i] = nullptr;
        }
    }

    // INSERTION: Add a new employee
    void insert(int id, string name, double salary) {

        // Check for duplicate employee ID
        if (search(id) != nullptr) {
            cout << "Employee ID already exists!\n";
            return;
        }

        // Find appropriate index
        int index = hashFunction(id);

        // Create employee object
        Employee e(id, name, salary);

        // Create linked-list node
        Node* newNode = new Node(e);

        // Add new node at the beginning of the chain
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Employee inserted successfully.\n";
    }

    // SEARCHING: Find employee using ID
    Node* search(int id) {

        int index = hashFunction(id);

        Node* temp = table[index];

        // Traverse the linked list
        while (temp != nullptr) {

            if (temp->data.id == id) {
                return temp;
            }

            temp = temp->next;
        }

        return nullptr;
    }

    // DELETION: Remove employee using ID
    void deleteEmployee(int id) {

        int index = hashFunction(id);

        Node* temp = table[index];
        Node* prev = nullptr;

        while (temp != nullptr) {

            if (temp->data.id == id) {

                // If deleting the first node
                if (prev == nullptr) {
                    table[index] = temp->next;
                }
                else {
                    // Connect previous node with next node
                    prev->next = temp->next;
                }

                delete temp;

                cout << "Employee deleted successfully.\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Employee not found!\n";
    }

    // UPDATING: Modify employee name and salary
    void update(int id, string name, double salary) {

        Node* temp = search(id);

        if (temp == nullptr) {
            cout << "Employee not found!\n";
            return;
        }

        temp->data.name = name;
        temp->data.salary = salary;

        cout << "Employee updated successfully.\n";
    }

    // DISPLAY: Show all employee records
    void display() {

        cout << "\n===== EMPLOYEE HASH TABLE =====\n";

        for (int i = 0; i < SIZE; i++) {

            Node* temp = table[i];

            cout << "Index " << i << ": ";

            while (temp != nullptr) {

                cout << "[ID: " << temp->data.id
                     << ", Name: " << temp->data.name
                     << ", Salary: " << temp->data.salary
                     << "] -> ";

                temp = temp->next;
            }

            cout << "NULL\n";
        }
    }

    // Destructor releases all linked-list nodes
    ~EmployeeHashTable() {

        for (int i = 0; i < SIZE; i++) {

            Node* temp = table[i];

            while (temp != nullptr) {

                Node* nextNode = temp->next;

                delete temp;

                temp = nextNode;
            }
        }
    }
};

// Main function
int main() {

    EmployeeHashTable employees;

    // Insert initial employee records
    employees.insert(301, "Ali", 50000);
    employees.insert(311, "Ahmed", 60000);
    employees.insert(321, "Usman", 55000);
    employees.insert(302, "Sara", 65000);
    employees.insert(312, "Ayesha", 70000);
    employees.insert(322, "Hassan", 58000);

    // Display initial records
    employees.display();

    // Search operation
    cout << "\n===== SEARCH OPERATION =====\n";

    Node* result = employees.search(311);

    if (result != nullptr) {
        cout << "Employee Found!\n";
        cout << "Employee ID: " << result->data.id << endl;
        cout << "Name: " << result->data.name << endl;
        cout << "Salary: " << result->data.salary << endl;
    }
    else {
        cout << "Employee not found.\n";
    }

    // Update operation
    cout << "\n===== UPDATE OPERATION =====\n";

    employees.update(311, "Ahmed Khan", 75000);

    employees.display();

    // Delete operation
    cout << "\n===== DELETE OPERATION =====\n";

    employees.deleteEmployee(321);

    employees.display();

    // Insert a new employee
    cout << "\n===== NEW INSERTION =====\n";

    employees.insert(331, "Zain", 80000);

    employees.display();

    return 0;
}
