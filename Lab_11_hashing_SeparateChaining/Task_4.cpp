#include <iostream>
#include <string>
using namespace std;

// Patient class stores hospital patient information
class Patient {
public:
    int id;
    string name;
    int age;
    string doctor;

    // Constructor initializes patient information
    Patient(int i, string n, int a, string d) {
        id = i;
        name = n;
        age = a;
        doctor = d;
    }
};

// Node class represents a patient in linked list
class Node {
public:
    Patient data;
    Node* next;

    // Constructor initializes patient node
    Node(Patient p) : data(p), next(nullptr) {}
};

// HospitalHashTable manages patient records
class HospitalHashTable {
private:
    static const int SIZE = 10;

    // Array of linked-list pointers
    Node* table[SIZE];

    // Hash function calculates index using Patient ID
    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    // Constructor initializes all indexes to NULL
    HospitalHashTable() {
        for (int i = 0; i < SIZE; i++) {
            table[i] = nullptr;
        }
    }

    // INSERTION: Add a new patient
    void insert(int id, string name, int age, string doctor) {

        // Check if patient ID already exists
        if (search(id) != nullptr) {
            cout << "Patient ID already exists!\n";
            return;
        }

        // Calculate hash index
        int index = hashFunction(id);

        // Create patient object
        Patient p(id, name, age, doctor);

        // Create a new linked-list node
        Node* newNode = new Node(p);

        // Insert at the beginning of linked list
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Patient inserted successfully.\n";
    }

    // SEARCHING: Find patient using Patient ID
    Node* search(int id) {

        int index = hashFunction(id);

        Node* temp = table[index];

        // Traverse linked list to find patient
        while (temp != nullptr) {

            if (temp->data.id == id) {
                return temp;
            }

            temp = temp->next;
        }

        return nullptr;
    }

    // DELETION: Remove patient using Patient ID
    void deletePatient(int id) {

        int index = hashFunction(id);

        Node* temp = table[index];
        Node* prev = nullptr;

        while (temp != nullptr) {

            if (temp->data.id == id) {

                // If the first node is being deleted
                if (prev == nullptr) {
                    table[index] = temp->next;
                }
                else {
                    // Connect previous node to next node
                    prev->next = temp->next;
                }

                delete temp;

                cout << "Patient deleted successfully.\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Patient not found!\n";
    }

    // UPDATING: Modify patient information
    void update(int id, string name, int age, string doctor) {

        Node* temp = search(id);

        if (temp == nullptr) {
            cout << "Patient not found!\n";
            return;
        }

        // Update patient details
        temp->data.name = name;
        temp->data.age = age;
        temp->data.doctor = doctor;

        cout << "Patient updated successfully.\n";
    }

    // DISPLAY: Show all patient records
    void display() {

        cout << "\n===== HOSPITAL HASH TABLE =====\n";

        for (int i = 0; i < SIZE; i++) {

            Node* temp = table[i];

            cout << "Index " << i << ": ";

            while (temp != nullptr) {

                cout << "[ID: " << temp->data.id
                     << ", Name: " << temp->data.name
                     << ", Age: " << temp->data.age
                     << ", Doctor: " << temp->data.doctor
                     << "] -> ";

                temp = temp->next;
            }

            cout << "NULL\n";
        }
    }

    // Destructor deletes all dynamically allocated nodes
    ~HospitalHashTable() {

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

    HospitalHashTable hospital;

    // Insert initial patient records
    hospital.insert(401, "Ali", 25, "Dr. Ahmed");
    hospital.insert(411, "Sara", 30, "Dr. Khan");
    hospital.insert(421, "Usman", 40, "Dr. Aslam");
    hospital.insert(402, "Ayesha", 22, "Dr. Fatima");
    hospital.insert(412, "Hassan", 35, "Dr. Ahmed");
    hospital.insert(422, "Zain", 28, "Dr. Khan");
    hospital.insert(403, "Fatima", 45, "Dr. Aslam");

    // Display initial hash table
    hospital.display();

    // Search operation
    cout << "\n===== SEARCH OPERATION =====\n";

    Node* result = hospital.search(411);

    if (result != nullptr) {
        cout << "Patient Found!\n";
        cout << "Patient ID: " << result->data.id << endl;
        cout << "Name: " << result->data.name << endl;
        cout << "Age: " << result->data.age << endl;
        cout << "Doctor: " << result->data.doctor << endl;
    }
    else {
        cout << "Patient not found.\n";
    }

    // Update operation
    cout << "\n===== UPDATE OPERATION =====\n";

    hospital.update(411, "Sara Khan", 31, "Dr. New Ahmed");

    hospital.display();

    // Delete operation
    cout << "\n===== DELETE OPERATION =====\n";

    hospital.deletePatient(421);

    hospital.display();

    // Insert a new patient
    cout << "\n===== NEW INSERTION =====\n";

    hospital.insert(431, "Bilal", 29, "Dr. Ali");

    hospital.display();

    return 0;
}
