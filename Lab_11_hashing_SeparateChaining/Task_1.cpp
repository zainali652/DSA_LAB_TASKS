#include <iostream>
#include <string>
using namespace std;

// Student class stores information about each student
class Student {
public:
    int id;
    string name;
    string department;

    // Constructor to initialize student information
    Student(int i, string n, string d) {
        id = i;
        name = n;
        department = d;
    }
};

// Node class represents one node of the linked list
class Node {
public:
    Student data;
    Node* next;

    // Constructor initializes student data and next pointer
    Node(Student s) : data(s), next(nullptr) {}
};

// StudentHashTable class manages student records
class StudentHashTable {
private:
    static const int SIZE = 10;

    // Array of linked-list pointers
    Node* table[SIZE];

    // Hash function calculates index using Student ID
    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    // Constructor initializes all hash table indexes to NULL
    StudentHashTable() {
        for (int i = 0; i < SIZE; i++) {
            table[i] = nullptr;
        }
    }

    // INSERTION: Add a new student to the hash table
    void insert(int id, string name, string department) {

        // Check whether student ID already exists
        if (search(id) != nullptr) {
            cout << "Student ID already exists!\n";
            return;
        }

        // Calculate hash index
        int index = hashFunction(id);

        // Create a new student object
        Student s(id, name, department);

        // Create a new linked-list node
        Node* newNode = new Node(s);

        // Insert node at the beginning of the linked list
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Student inserted successfully.\n";
    }

    // SEARCHING: Find a student using Student ID
    Node* search(int id) {

        // Calculate index using hash function
        int index = hashFunction(id);

        // Start searching from the first node
        Node* temp = table[index];

        while (temp != nullptr) {

            // Check whether current node contains required ID
            if (temp->data.id == id) {
                return temp;
            }

            // Move to the next node
            temp = temp->next;
        }

        // Return NULL if student is not found
        return nullptr;
    }

    // DELETION: Remove a student using Student ID
    void deleteStudent(int id) {

        int index = hashFunction(id);

        Node* temp = table[index];
        Node* prev = nullptr;

        // Traverse the linked list
        while (temp != nullptr) {

            if (temp->data.id == id) {

                // If the first node is to be deleted
                if (prev == nullptr) {
                    table[index] = temp->next;
                }
                else {
                    // Connect previous node to next node
                    prev->next = temp->next;
                }

                // Release memory
                delete temp;

                cout << "Student deleted successfully.\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Student not found!\n";
    }

    // UPDATING: Modify existing student information
    void update(int id, string name, string department) {

        // Search for the student
        Node* temp = search(id);

        if (temp == nullptr) {
            cout << "Student not found!\n";
            return;
        }

        // Update student information
        temp->data.name = name;
        temp->data.department = department;

        cout << "Student updated successfully.\n";
    }

    // DISPLAY: Show all hash table indexes and student records
    void display() {

        cout << "\n===== STUDENT HASH TABLE =====\n";

        for (int i = 0; i < SIZE; i++) {

            Node* temp = table[i];
            int count = 0;

            cout << "Index " << i << ": ";

            // Display all students at the current index
            while (temp != nullptr) {

                cout << "[ID: " << temp->data.id
                     << ", Name: " << temp->data.name
                     << ", Department: " << temp->data.department
                     << "] -> ";

                count++;
                temp = temp->next;
            }

            cout << "NULL";

            // Display total students at each index
            cout << " | Total Students: " << count << endl;
        }
    }

    // Destructor releases all dynamically allocated nodes
    ~StudentHashTable() {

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

    // Create hash table object
    StudentHashTable students;

    // Insert initial student records
    students.insert(105, "Ali", "Computer Science");
    students.insert(115, "Ahmed", "Software Engineering");
    students.insert(125, "Sara", "IT");
    students.insert(135, "Ayesha", "Computer Science");
    students.insert(106, "Usman", "IT");
    students.insert(116, "Hassan", "Software Engineering");
    students.insert(126, "Fatima", "Computer Science");

    // Display initial hash table
    students.display();

    // Search operation
    cout << "\n===== SEARCH OPERATION =====\n";

    Node* result = students.search(115);

    if (result != nullptr) {
        cout << "Student Found!\n";
        cout << "ID: " << result->data.id << endl;
        cout << "Name: " << result->data.name << endl;
        cout << "Department: " << result->data.department << endl;
    }
    else {
        cout << "Student not found.\n";
    }

    // Update operation
    cout << "\n===== UPDATE OPERATION =====\n";

    students.update(115, "Ahmed Khan", "Computer Science");

    students.display();

    // Delete operation
    cout << "\n===== DELETE OPERATION =====\n";

    students.deleteStudent(125);

    students.display();

    // Insert another student
    cout << "\n===== NEW INSERTION =====\n";

    students.insert(145, "Zain", "IT");

    students.display();

    return 0;
}