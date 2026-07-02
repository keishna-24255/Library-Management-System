#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstring>

using namespace std;

// Class to manage Book Records
class Book {
private:
    int id;
    char title[50];
    char author[50];
    bool isIssued;

public:
    void addBookDetails() {
        cout << "\nEnter Book ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Book Title: ";
        cin.getline(title, 50);
        cout << "Enter Author Name: ";
        cin.getline(author, 50);
        isIssued = false;
        cout << "\nBook Added Successfully!\n";
    }

    void showBookDetails() const {
        cout << left << setw(10) << id 
             << setw(25) << title 
             << setw(20) << author 
             << (isIssued ? "Issued" : "Available") << endl;
    }

    int getId() const { return id; }
    const char* getTitle() const { return title; }
    const char* getAuthor() const { return author; }
    bool getIssuedStatus() const { return isIssued; }
    
    void setIssuedStatus(bool status) { isIssued = status; }
};

// Function Declarations
void addNewBook();
void displayAllBooks();
void searchBook();
void issueBook();
void returnBook();

int main() {
    int choice;

    while (true) {
        cout << "\n====================================";
        cout << "\n      LIBRARY MANAGEMENT SYSTEM     ";
        cout << "\n====================================";
        cout << "\n1. Add New Book";
        cout << "\n2. Display All Books";
        cout << "\n3. Search Book (Title/Author)";
        cout << "\n4. Issue a Book";
        cout << "\n5. Return a Book";
        cout << "\n6. Exit";
        cout << "\n------------------------------------";
        cout << "\nEnter your choice (1-6): ";
        cin >> choice;

        switch (choice) {
            case 1: addNewBook(); break;
            case 2: displayAllBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: 
                cout << "\nExiting Library System. Goodbye!\n"; 
                return 0;
            default: 
                cout << "\nInvalid choice! Please try again.\n";
        }
    }
    return 0;
}

// 1. Add Book to File
void addNewBook() {
    Book b;
    ofstream outFile("library.dat", ios::binary | ios::app);
    if (!outFile) {
        cout << "\nFile Error.\n";
        return;
    }
    b.addBookDetails();
    outFile.write(reinterpret_cast<char*>(&b), sizeof(Book));
    outFile.close();
}

// 2. Display All Books
void displayAllBooks() {
    Book b;
    ifstream inFile("library.dat", ios::binary);
    if (!inFile) {
        cout << "\nNo books found in the library database!\n";
        return;
    }

    cout << "\n========================================================================\n";
    cout << left << setw(10) << "Book ID" << setw(25) << "Title" << setw(20) << "Author" << "Status" << endl;
    cout << "========================================================================\n";
    while (inFile.read(reinterpret_cast<char*>(&b), sizeof(Book))) {
        b.showBookDetails();
    }
    cout << "------------------------------------------------------------------------\n";
    inFile.close();
}

// 3. Search for a Book by Title or Author
void searchBook() {
    Book b;
    char query[50];
    bool found = false;

    ifstream inFile("library.dat", ios::binary);
    if (!inFile) {
        cout << "\nLibrary database empty.\n";
        return;
    }

    cin.ignore();
    cout << "\nEnter Book Title or Author to search: ";
    cin.getline(query, 50);

    cout << "\n============================== Search Results ==============================\n";
    while (inFile.read(reinterpret_cast<char*>(&b), sizeof(Book))) {
        // Cases-insensitive or exact keyword checking match
        if (strstr(b.getTitle(), query) || strstr(b.getAuthor(), query)) {
            b.showBookDetails();
            found = true;
        }
    }
    if (!found) cout << "\nNo books found matching your search term.\n";
    inFile.close();
}

// 4. Issue a Book
void issueBook() {
    int targetId;
    Book b;
    bool found = false;

    fstream file("library.dat", ios::binary | ios::in | ios::out);
    if (!file) {
        cout << "\nDatabase Error.\n";
        return;
    }

    cout << "\nEnter Book ID to issue: ";
    cin >> targetId;

    while (file.read(reinterpret_cast<char*>(&b), sizeof(Book))) {
        if (b.getId() == targetId) {
            found = true;
            if (b.getIssuedStatus()) {
                cout << "\nSorry, this book is already issued to someone else.\n";
            } else {
                b.setIssuedStatus(true);
                int pos = -1 * static_cast<int>(sizeof(Book));
                file.seekp(pos, ios::cur);
                file.write(reinterpret_cast<char*>(&b), sizeof(Book));
                cout << "\nBook successfully issued!\n";
            }
            break;
        }
    }
    file.close();
    if (!found) cout << "\nBook ID not found.\n";
}

// 5. Return a Book
void returnBook() {
    int targetId;
    Book b;
    bool found = false;

    fstream file("library.dat", ios::binary | ios::in | ios::out);
    if (!file) {
        cout << "\nDatabase Error.\n";
        return;
    }

    cout << "\nEnter Book ID to return: ";
    cin >> targetId;

    while (file.read(reinterpret_cast<char*>(&b), sizeof(Book))) {
        if (b.getId() == targetId) {
            found = true;
            if (!b.getIssuedStatus()) {
                cout << "\nThis book is already sitting in the library archive.\n";
            } else {
                b.setIssuedStatus(false);
                int pos = -1 * static_cast<int>(sizeof(Book));
                file.seekp(pos, ios::cur);
                file.write(reinterpret_cast<char*>(&b), sizeof(Book));
                cout << "\nBook successfully returned to shelf inventory!\n";
            }
            break;
        }
    }
    file.close();
    if (!found) cout << "\nBook ID not found.\n";
}