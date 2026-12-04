
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

class Book {
public:
    int bookID;
    string bookName;
    bool available;
    vector<int> reservations;

    // Default constructor
    Book() {
        bookID = 0;
        bookName = "";
        available = true;
    }

    // Parameterized constructor
    Book(int id, string name) {
        bookID = id;
        bookName = name;
        available = true;
    }

    // Display book details
    void display() {
        cout << bookID << "\t"
             << bookName << "\t"
             << (available ? "Available" : "Issued")
             << endl;
    }
};
