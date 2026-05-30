#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Class representing a Book
class Book {
private:
    int id;
    string title;
    string author;
    bool isIssued;

public:
    Book(int bId, string bTitle, string bAuthor) {
        id = bId;
        title = bTitle;
        author = bAuthor;
        isIssued = false;
    }

    int getId() const { return id; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool getIssuedStatus() const { return isIssued; }

    void issueBook() { isIssued = true; }
    void returnBook() { isIssued = false; }

    void displayBook() const {
        cout << "ID: " << id 
             << " | Title: \"" << title 
             << "\" | Author: " << author 
             << " | Status: " << (isIssued ? "Borrowed" : "Available") << "\n";
    }
};

// Class representing a Library Member
class Member {
private:
    int id;
    string name;

public:
    Member(int mId, string mName) {
        id = mId;
        name = mName;
    }

    int getId() const { return id; }
    string getName() const { return name; }

    void displayMember() const {
        cout << "Member ID: " << id << " | Name: " << name << "\n";
    }
};

// Class managing Library Operations
class Library {
private:
    vector<Book> books;
    vector<Member> members;

public:
    void addBook() {
        int id;
        string title, author;
        cout << "\nEnter Book ID (Integer): ";
        cin >> id;
        cin.ignore(); // Clear newline buffer
        cout << "Enter Book Title: ";
        getline(cin, title);
        cout << "Enter Author Name: ";
        getline(cin, author);

        books.push_back(Book(id, title, author));
        cout << "Book successfully added to the catalog!\n";
    }

    void addMember() {
        int id;
        string name;
        cout << "\nEnter Member ID (Integer): ";
        cin >> id;
        cin.ignore();
        cout << "Enter Member Name: ";
        getline(cin, name);

        members.push_back(Member(id, name));
        cout << "Member successfully registered!\n";
    }

    void searchBook() const {
        if (books.empty()) {
            cout << "\nThe library catalog is currently empty.\n";
            return;
        }

        cin.ignore();
        string query;
        cout << "\nEnter search term (Title or Author): ";
        getline(cin, query);

        // Convert query to lowercase for case-insensitive search
        string lowerQuery = query;
        transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(), ::tolower);

        bool found = false;
        cout << "\n--- Search Results ---\n";
        for (const auto& book : books) {
            string lowerTitle = book.getTitle();
            string lowerAuthor = book.getAuthor();
            transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
            transform(lowerAuthor.begin(), lowerAuthor.end(), lowerAuthor.begin(), ::tolower);

            if (lowerTitle.find(lowerQuery) != string::npos || lowerAuthor.find(lowerQuery) != string::npos) {
                book.displayBook();
                found = true;
            }
        }
        if (!found) {
            cout << "No matching books found.\n";
        }
    }

    void issueBook() {
        int bookId, memberId;
        cout << "\nEnter Book ID to issue: ";
        cin >> bookId;
        cout << "Enter Member ID: ";
        cin >> memberId;

        // Verify member exists
        bool memberExists = false;
        for (const auto& member : members) {
            if (member.getId() == memberId) {
                memberExists = true;
                break;
            }
        }

        if (!memberExists) {
            cout << "Error: Member ID not found. Register the member first.\n";
            return;
        }

        // Find book and handle issuance
        for (auto& book : books) {
            if (book.getId() == bookId) {
                if (book.getIssuedStatus()) {
                    cout << "Error: This book is already checked out.\n";
                    return;
                }
                book.issueBook();
                cout << "Success: Book \"" << book.getTitle() << "\" has been issued.\n";
                return;
            }
        }
        cout << "Error: Book ID not found.\n";
    }

    void returnBook() {
        int bookId;
        cout << "\nEnter Book ID to return: ";
        cin >> bookId;

        for (auto& book : books) {
            if (book.getId() == bookId) {
                if (!book.getIssuedStatus()) {
                    cout << "Notice: This book is already in the library.\n";
                    return;
                }
                book.returnBook();
                cout << "Success: Book \"" << book.getTitle() << "\" has been returned safely.\n";
                return;
            }
        }
        cout << "Error: Book ID not found.\n";
    }

    void displayAllBooks() const {
        if (books.empty()) {
            cout << "\nNo books available in the library catalog.\n";
            return;
        }
        cout << "\n--- Library Inventory ---\n";
        for (const auto& book : books) {
            book.displayBook();
        }
    }
};

int main() {
    Library lib;
    int choice;

    do {
        cout << "\n=================================\n";
        cout << "    Library Management System    \n";
        cout << "=================================\n";
        cout << "1. Add a New Book\n";
        cout << "2. Register a New Member\n";
        cout << "3. Search for a Book\n";
        cout << "4. Issue a Book\n";
        cout << "5. Return a Book\n";
        cout << "6. View All Books\n";
        cout << "7. Exit Application\n";
        cout << "=================================\n";
        cout << "Enter your choice (1-7): ";
        cin >> choice;

        switch (choice) {
            case 1: lib.addBook(); break;
            case 2: lib.addMember(); break;
            case 3: lib.searchBook(); break;
            case 4: lib.issueBook(); break;
            case 5: lib.returnBook(); break;
            case 6: lib.displayAllBooks(); break;
            case 7: cout << "\nExiting application. Goodbye!\n"; break;
            default: cout << "\nInvalid choice! Please select an option between 1 and 7.\n";
        }
    } while (choice != 7);

    return 0;
}