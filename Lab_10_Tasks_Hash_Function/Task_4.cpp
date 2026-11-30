#include <iostream>
#include <string>
using namespace std;

// Class to store order information
class Order
{
public:
    int id;
    string customerName;
    string productName;
    bool occupied;

    // Initially, the position is empty
    Order()
    {
        occupied = false;
    }
};

// Class to manage the Hash Table
class HashTable
{
private:
    Order table[10]; // Hash Table of size 10

public:

    // Function to insert order records
    void insert(int id, string customerName, string productName)
    {
        // Calculate index using Hash Function
        int index = id % 10;

        // Linear Probing to handle collisions
        while (table[index].occupied == true)
        {
            index = (index + 1) % 10;
        }

        // Store order information
        table[index].id = id;
        table[index].customerName = customerName;
        table[index].productName = productName;
        table[index].occupied = true;
    }

    // Function to display the Hash Table
    void display()
    {
        cout << "\nOnline Shopping Order Records\n";

        for (int i = 0; i < 10; i++)
        {
            cout << "Index " << i << ": ";

            // Check whether the position contains an order
            if (table[i].occupied)
            {
                cout << table[i].id << "  "
                     << table[i].customerName << "  "
                     << table[i].productName;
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

    // Insert all order records
    h.insert(501, "Ali", "Laptop");
    h.insert(511, "Ahmed", "Mobile");
    h.insert(521, "Sara", "Headphones");
    h.insert(506, "Bilal", "Keyboard");
    h.insert(516, "Ayesha", "Mouse");
    h.insert(526, "Hassan", "Monitor");
    h.insert(508, "Fatima", "Printer");
    h.insert(518, "Usman", "Tablet");

    // Display final Hash Table
    h.display();

    return 0;
}