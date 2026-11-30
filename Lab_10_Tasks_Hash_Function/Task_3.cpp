#include <iostream>
#include <string>
using namespace std;

// Class to store registration information
class Registration
{
public:
    int id;
    string studentName;
    string courseCode;
    bool occupied;

    // Initially, the position is empty
    Registration()
    {
        occupied = false;
    }
};

// Class to manage the Hash Table
class HashTable
{
private:
    Registration table[10]; // Hash Table of size 10

public:

    // Function to insert registration records
    void insert(int id, string studentName, string courseCode)
    {
        // Calculate index using Hash Function
        int index = id % 10;

        // Linear Probing to handle collisions
        while (table[index].occupied == true)
        {
            index = (index + 1) % 10;
        }

        // Store registration information
        table[index].id = id;
        table[index].studentName = studentName;
        table[index].courseCode = courseCode;
        table[index].occupied = true;
    }

    // Function to display the Hash Table
    void display()
    {
        cout << "\nUniversity Registration Records\n";

        for (int i = 0; i < 10; i++)
        {
            cout << "Index " << i << ": ";

            // Check whether the position contains a record
            if (table[i].occupied)
            {
                cout << table[i].id << "  "
                     << table[i].studentName << "  "
                     << table[i].courseCode;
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

    // Insert all registration records
    h.insert(401, "Usman", "CS101");
    h.insert(411, "Fatima", "AI201");
    h.insert(421, "Hamza", "SE301");
    h.insert(406, "Zain", "CS102");
    h.insert(416, "Maryam", "AI202");
    h.insert(426, "Hassan", "SE302");
    h.insert(408, "Ayesha", "CS103");

    // Display final Hash Table
    h.display();

    return 0;
}