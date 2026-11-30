#include <iostream>
#include <string>
using namespace std;

// Class to store patient information
class Patient
{
public:
    int id;
    string name;
    string disease;
    bool occupied;

    // Initially, the position is empty
    Patient()
    {
        occupied = false;
    }
};

// Class to manage the Hash Table
class HashTable
{
private:
    Patient table[10]; // Hash Table of size 10

public:

    // Function to insert patient records
    void insert(int id, string name, string disease)
    {
        // Calculate index using Hash Function
        int index = id % 10;

        // Linear Probing to handle collisions
        while (table[index].occupied == true)
        {
            index = (index + 1) % 10;
        }

        // Store patient information
        table[index].id = id;
        table[index].name = name;
        table[index].disease = disease;
        table[index].occupied = true;
    }

    // Function to display the Hash Table
    void display()
    {
        cout << "\nHospital Patient Records\n";

        for (int i = 0; i < 10; i++)
        {
            cout << "Index " << i << ": ";

            // Check whether the position contains a record
            if (table[i].occupied)
            {
                cout << table[i].id << "  "
                     << table[i].name << "  "
                     << table[i].disease;
            }
            else
            {
                cout << "Empty";
            }

            cout << endl;
        }
    }
};

int main()
{
    // Create Hash Table object
    HashTable h;

    // Insert all patient records
    h.insert(201, "Ahmed", "Fever");
    h.insert(211, "Sara", "Flu");
    h.insert(221, "Ali", "Diabetes");
    h.insert(205, "Hassan", "Allergy");
    h.insert(215, "Ayesha", "Asthma");
    h.insert(208, "Bilal", "Fever");

    // Display final Hash Table
    h.display();

    return 0;
}