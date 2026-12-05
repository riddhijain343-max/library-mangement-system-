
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

class Member {
private:
    int memberID;
    string memberName;

    int* issuedBooks;
    int count;
    int capacity;

    const int MAX_LIMIT;

public:
    static int totalBooksIssued;

    // Default constructor
    Member() : MAX_LIMIT(3) {
        memberID = 0;
        memberName = "Unknown";
        count = 0;
        capacity = 2;
        issuedBooks = new int[capacity];

        cout << "Default constructor called.\n";
    }

    // Parameterized constructor
    Member(int id, string name) : MAX_LIMIT(3) {
        memberID = id;
        memberName = name;
        count = 0;
        capacity = 2;
        issuedBooks = new int[capacity];

        cout << "Parameterized constructor called.\n";
    }

    // Copy constructor (Deep Copy)
    Member(const Member& m) : MAX_LIMIT(m.MAX_LIMIT) {
        memberID = m.memberID;
        memberName = m.memberName;
        count = m.count;
        capacity = m.capacity;

        issuedBooks = new int[capacity];

        for (int i = 0; i < count; i++) {
            issuedBooks[i] = m.issuedBooks[i];
        }

        cout << "Deep copy constructor called.\n";
    }

    // Destructor
    ~Member() {
        delete[] issuedBooks;
        cout << "Memory released for member "
             << memberName << endl;
    }

    int getID() {
        return memberID;
    }

    string getName() {
        return memberName;
    }

    int getCount() {
        return count;
    }

    int getLimit() {
        return MAX_LIMIT;
    }

    // Check whether member already has a book
    bool hasBook(int id) {
        for (int i = 0; i < count; i++) {
            if (issuedBooks[i] == id)
                return true;
        }
        return false;
    }

    // Add book using dynamic memory
    void addBook(int id) {
        if (count >= MAX_LIMIT) {
            cout << "Maximum issue limit reached!\n";
            return;
        }

        if (count == capacity) {
            capacity *= 2;

            int* temp = new int[capacity];

            for (int i = 0; i < count; i++)
                temp[i] = issuedBooks[i];

            delete[] issuedBooks;
            issuedBooks = temp;
        }

        issuedBooks[count++] = id;
        totalBooksIssued++;
    }

    // Remove returned book
    void removeBook(int id) {
        for (int i = 0; i < count; i++) {
            if (issuedBooks[i] == id) {
                for (int j = i; j < count - 1; j++) {
                    issuedBooks[j] = issuedBooks[j + 1];
                }

                count--;
                return;
            }
        }
    }

    // Display issued books
    void displayBooks() {
        cout << "Member: " << memberName << endl;
        cout << "Issued Books: ";

        if (count == 0)
            cout << "None";

        for (int i = 0; i < count; i++)
            cout << issuedBooks[i] << " ";

        cout << endl;
    }

    // Display member details
    void displayMember() {
        cout << "Member ID: " << memberID
             << "\nName: " << memberName
             << "\nBooks Issued: " << count
             << "/" << MAX_LIMIT << endl;
    }
};

// Initialize static data member
int Member::totalBooksIssued = 0;

class Library {
private:
    Book books[100];
    int bookCount;

    Member* members[50];
    int memberCount;

public:

    // Constructor
    Library() {
        bookCount = 0;
        memberCount = 0;
    }

    // Destructor
    ~Library() {
        for (int i = 0; i < memberCount; i++) {
            delete members[i];
        }
    }

    // Find book by ID
    int findBook(int id) {
        for (int i = 0; i < bookCount; i++) {
            if (books[i].bookID == id)
                return i;
        }
        return -1;
    }

    // Find member by ID
    Member* findMember(int id) {
        for (int i = 0; i < memberCount; i++) {
            if (members[i]->getID() == id)
                return members[i];
        }
        return NULL;
    }

    // Add new book
    void addBook() {
        if (bookCount >= 100) {
            cout << "Book storage is full!\n";
            return;
        }

        int id;
        string name;

        cout << "Enter Book ID: ";
        cin >> id;

        if (findBook(id) != -1) {
            cout << "Book ID already exists!\n";
            return;
        }

        cout << "Enter Book Name: ";
        getline(cin >> ws, name);

        books[bookCount++] = Book(id, name);

        cout << "Book added successfully!\n";
    }

    // Display all books
    void displayBooks() {
        cout << "\nID\tBook Name\tStatus\n";

        for (int i = 0; i < bookCount; i++) {
            books[i].display();
        }
    }

    // Register member
    void addMember() {
        if (memberCount >= 50) {
            cout << "Member storage is full!\n";
            return;
        }

        int id;
        string name;

        cout << "Enter Member ID: ";
        cin >> id;

        if (findMember(id) != NULL) {
            cout << "Member ID already exists!\n";
            return;
        }

        cout << "Enter Member Name: ";
        getline(cin >> ws, name);

        members[memberCount++] = new Member(id, name);

        cout << "Member registered successfully!\n";
    }

    // Issue book
    void issueBook() {
        int bid, mid;

        cout << "Enter Book ID: ";
        cin >> bid;

        cout << "Enter Member ID: ";
        cin >> mid;

        int index = findBook(bid);
        Member* m = findMember(mid);

        if (index == -1 || m == NULL) {
            cout << "Book or Member not found!\n";
            return;
        }

        if (m->hasBook(bid)) {
            cout << "Member already has this book!\n";
            return;
        }

        if (!books[index].available) {
            cout << "Book is unavailable. Please reserve it.\n";
            return;
        }

        if (m->getCount() >= m->getLimit()) {
            cout << "Maximum issue limit reached!\n";
            return;
        }

        if (!books[index].reservations.empty()) {
            if (books[index].reservations[0] != mid) {
                cout << "Book is reserved for another member!\n";
                return;
            }

            books[index].reservations.erase(
                books[index].reservations.begin());
        }

        books[index].available = false;
        m->addBook(bid);

        ofstream file("issue_history.txt", ios::app);

        file << "Book ID: " << bid
             << " | Member ID: " << mid
             << " | Issued\n";

        file.close();

        cout << "Book issued successfully!\n";
    }

    // Return book and calculate fine
    void returnBook() {
        int bid, mid, daysLate;

        cout << "Enter Book ID: ";
        cin >> bid;

        cout << "Enter Member ID: ";
        cin >> mid;

        int index = findBook(bid);
        Member* m = findMember(mid);

        if (index == -1 || m == NULL || !m->hasBook(bid)) {
            cout << "Invalid return details!\n";
            return;
        }

        cout << "Enter number of days late: ";
        cin >> daysLate;

        if (daysLate < 0) {
            cout << "Invalid number of days!\n";
            return;
        }

        const int FINE_PER_DAY = 5;
        int fine = daysLate * FINE_PER_DAY;

        cout << "Fine Amount: Rs. " << fine << endl;

        m->removeBook(bid);

        ofstream file("issue_history.txt", ios::app);

        file << "Book ID: " << bid
             << " | Member ID: " << mid
             << " | Returned | Fine: Rs. "
             << fine << endl;

        // Give book to first eligible reserved member
        bool assigned = false;

        while (!books[index].reservations.empty()) {
            int nextID = books[index].reservations[0];
            Member* nextMember = findMember(nextID);

            if (nextMember != NULL &&
                !nextMember->hasBook(bid) &&
                nextMember->getCount() < nextMember->getLimit()) {

                books[index].reservations.erase(
                    books[index].reservations.begin());

                nextMember->addBook(bid);
                assigned = true;

                cout << "Book issued to reserved member: "
                     << nextMember->getName() << endl;

                file << "Book issued from reservation to Member ID: "
                     << nextID << endl;

                break;
            }

            books[index].reservations.erase(
                books[index].reservations.begin());
        }

        books[index].available = !assigned;

        file.close();

        cout << "Book returned successfully!\n";
    }

    // Reserve a book
    void reserveBook() {
        int bid, mid;

        cout << "Enter Book ID: ";
        cin >> bid;

        cout << "Enter Member ID: ";
        cin >> mid;

        int index = findBook(bid);
        Member* m = findMember(mid);

        if (index == -1 || m == NULL) {
            cout << "Book or Member not found!\n";
            return;
        }

        if (m->hasBook(bid)) {
            cout << "You already have this book!\n";
            return;
        }

        if (books[index].available &&
            books[index].reservations.empty()) {
            cout << "Book is available. You can issue it directly.\n";
            return;
        }

        for (int id : books[index].reservations) {
            if (id == mid) {
                cout << "Already reserved!\n";
                return;
            }
        }

        books[index].reservations.push_back(mid);

        cout << "Book reserved successfully!\n";
    }

    // Display all members
    void displayMembers() {
        for (int i = 0; i < memberCount; i++) {
            members[i]->displayMember();
            members[i]->displayBooks();

            cout << "-------------------\n";
        }
    }

    // Demonstrate deep copy
    void copyDemo() {
        int id;

        cout << "Enter Member ID to copy: ";
        cin >> id;

        Member* original = findMember(id);

        if (original == NULL) {
            cout << "Member not found!\n";
            return;
        }

        Member copied(*original);

        cout << "\nOriginal Member:\n";
        original->displayBooks();

        cout << "\nCopied Member:\n";
        copied.displayBooks();

        cout << "Deep copy completed successfully!\n";
    }

    // Display total issued books
    void showTotalIssued() {
        cout << "Total Books Issued: "
             << Member::totalBooksIssued << endl;
    }

    // Display issue history
    void showHistory() {
        ifstream file("issue_history.txt");

        if (!file) {
            cout << "No history found!\n";
            return;
        }

        string line;

        cout << "\n===== ISSUE HISTORY =====\n";

        while (getline(file, line)) {
            cout << line << endl;
        }

        file.close();
    }
};
