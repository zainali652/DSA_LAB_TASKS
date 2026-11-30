#include <iostream>
#include <string>
using namespace std;

// Class to store book information
class Book
{
public:
    int id;
    string title;
    string author;
    bool occupied;

    // Initially, the position is empty
    Book()
    {
        occupied = false;
    }
};

// Class to manage the Hash Table
class HashTable
{
private:
    Book table[10]; // Hash Table of size 10

public:

    // Function to insert book records
    void insert(int id, string title, string author)
    {
        // Calculate index using Hash Function
        int index = id % 10;

        // Linear Probing to handle collisions
        while (table[index].occupied == true)
        {
            index = (index + 1) % 10;
        }

        // Store book information
        table[index].id = id;
        table[index].title = title;
        table[index].author = author;
        table[index].occupied = true;
    }

    // Function to display the Hash Table
    void display()
    {
        cout << "\nLibrary Book Records\n";

        for (int i = 0; i < 10; i++)
        {
            cout << "Index " << i << ": ";

            // Check whether the position contains a book
            if (table[i].occupied)
            {
                cout << table[i].id << "  "
                     << table[i].title << "  "
                     << table[i].author;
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

    // Insert all book records
    h.insert(301, "Data Structures", "Mark Allen");
    h.insert(311, "C++ Programming", "Bjarne");
    h.insert(321, "Database Systems", "Elmasri");
    h.insert(305, "Computer Networks", "Tanenbaum");
    h.insert(315, "Operating Systems", "Galvin");
    h.insert(308, "Artificial Intelligence", "Russell");

    // Display final Hash Table
    h.display();

    return 0;
}