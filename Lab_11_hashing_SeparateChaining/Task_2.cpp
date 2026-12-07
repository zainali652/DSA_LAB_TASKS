#include <iostream>
#include <string>
using namespace std;

// Book class stores book information
class Book {
public:
    int id;
    string title;
    string author;

    // Constructor initializes book information
    Book(int i, string t, string a) {
        id = i;
        title = t;
        author = a;
    }
};

// Node class represents a linked-list node
class Node {
public:
    Book data;
    Node* next;

    // Constructor initializes node
    Node(Book b) : data(b), next(nullptr) {}
};

// LibraryHashTable class manages library records
class LibraryHashTable {
private:
    static const int SIZE = 10;

    // Array containing linked-list heads
    Node* table[SIZE];

    // Hash function calculates index using Book ID
    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    // Constructor initializes all indexes
    LibraryHashTable() {
        for (int i = 0; i < SIZE; i++) {
            table[i] = nullptr;
        }
    }

    // INSERTION: Add a new book
    void insert(int id, string title, string author) {

        // Prevent duplicate Book IDs
        if (search(id) != nullptr) {
            cout << "Book ID already exists!\n";
            return;
        }

        // Calculate hash index
        int index = hashFunction(id);

        // Create Book object
        Book b(id, title, author);

        // Create new linked-list node
        Node* newNode = new Node(b);

        // Insert node at the beginning of the chain
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Book inserted successfully.\n";
    }

    // SEARCHING: Find a book using Book ID
    Node* search(int id) {

        int index = hashFunction(id);

        // Start from the first node of the chain
        Node* temp = table[index];

        while (temp != nullptr) {

            if (temp->data.id == id) {
                return temp;
            }

            temp = temp->next;
        }

        return nullptr;
    }

    // DELETION: Remove a book using Book ID
    void deleteBook(int id) {

        int index = hashFunction(id);

        Node* temp = table[index];
        Node* prev = nullptr;

        while (temp != nullptr) {

            if (temp->data.id == id) {

                // Delete first node
                if (prev == nullptr) {
                    table[index] = temp->next;
                }
                else {
                    // Skip the node being deleted
                    prev->next = temp->next;
                }

                delete temp;

                cout << "Book deleted successfully.\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Book not found!\n";
    }

    // UPDATING: Modify book title and author
    void update(int id, string title, string author) {

        Node* temp = search(id);

        if (temp == nullptr) {
            cout << "Book not found!\n";
            return;
        }

        temp->data.title = title;
        temp->data.author = author;

        cout << "Book updated successfully.\n";
    }

    // DISPLAY: Show all books according to hash indexes
    void display() {

        cout << "\n===== LIBRARY HASH TABLE =====\n";

        for (int i = 0; i < SIZE; i++) {

            Node* temp = table[i];

            cout << "Index " << i << ": ";

            while (temp != nullptr) {

                cout << "[ID: " << temp->data.id
                     << ", Title: " << temp->data.title
                     << ", Author: " << temp->data.author
                     << "] -> ";

                temp = temp->next;
            }

            cout << "NULL\n";
        }
    }

    // Destructor frees allocated memory
    ~LibraryHashTable() {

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

    LibraryHashTable library;

    // Insert initial books
    library.insert(201, "C++ Programming", "Bjarne Stroustrup");
    library.insert(211, "Data Structures", "Mark Allen");
    library.insert(221, "Algorithms", "Thomas Cormen");
    library.insert(202, "Database Systems", "Elmasri");
    library.insert(212, "Operating Systems", "Galvin");
    library.insert(222, "Computer Networks", "Andrew Tanenbaum");
    library.insert(203, "Software Engineering", "Ian Sommerville");

    // Display initial hash table
    library.display();

    // Search operation
    cout << "\n===== SEARCH OPERATION =====\n";

    Node* result = library.search(211);

    if (result != nullptr) {
        cout << "Book Found!\n";
        cout << "Book ID: " << result->data.id << endl;
        cout << "Title: " << result->data.title << endl;
        cout << "Author: " << result->data.author << endl;
    }
    else {
        cout << "Book not found.\n";
    }

    // Update operation
    cout << "\n===== UPDATE OPERATION =====\n";

    library.update(211, "Advanced Data Structures", "Mark Allen");

    library.display();

    // Delete operation
    cout << "\n===== DELETE OPERATION =====\n";

    library.deleteBook(202);

    library.display();

    // Insert a new book
    cout << "\n===== NEW INSERTION =====\n";

    library.insert(213, "Programming Basics", "John Smith");

    library.display();

    return 0;
}
