#include <iostream>
#include <fstream>   // for file handling
#include <cstring>   // for strcmp
using namespace std;
// Book data
struct Book {
    int id;                 // book ID
    char name[50];          // book name
    char type[30];          // book category
    bool issued;             // issue status
};
// Member data
struct Member {
    int id;                 // member ID
    char name[50];          // member name
    char contact[30];       // contact info
	};
// Files used to store data
const char BOOK_FILE[] = "books.dat";
const char MEMBER_FILE[] = "members.dat";
// Function declarations
void adminMenu();
void studentMenu();
void memberMenu();
void addBook();
void viewBooks();
void searchBookById();
void searchBookByName();
void searchBookByType();
void updateBook();
void deleteBook();
void addMember();
void viewMembers();
void updateMember();
void deleteMember();
void clearInput();           // clears wrong input
int main() {
    int choice;
    do {
        cout << "\n=====** LIBRARY MANAGEMENT SYSTEM** =====\n";
        cout << "1. Admin\n2. Student\n3. Member\n4. Exit\n";
        cout << "Enter choice =  ";
        cin >> choice;
        if (cin.fail()) {           // checks invalid input
            clearInput();
            cout << "Invalid input!\n";
            continue;}
        switch (choice) {
            case 1: adminMenu(); break;
            case 2: studentMenu(); break;
            case 3: memberMenu(); break;
            case 4: cout << "Program closed\n"; break;
            default: cout << "Wrong choice\n";}
    } while (choice != 4);
    return 0;}
void clearInput() {
    cin.clear();              // clears error flag
    cin.ignore(1000, '\n');   // removes bad input
	}
void adminMenu() {
    int choice;
    do {
        cout << "\n---** ADMIN MENU **---\n";
        cout << "1. Add Book\n2. View Books\n3. Search by ID\n4. Update Book\n5. Delete Book\n6. Exit\n";
        cout << "Enter choice = ";
        cin >> choice;
        if (cin.fail()) {
            clearInput();
            continue;}
        switch (choice) {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: searchBookById(); break;
            case 4: updateBook(); break;
            case 5: deleteBook(); break;}
    } while (choice != 6);}
void studentMenu() {
    int choice;
    do {
        cout << "\n---** STUDENT MENU **---\n";
        cout << "1. View Books\n2. Search by Name\n3. Search by Type\n4. Exit\n";
        cout << "Enter choice = ";
        cin >> choice;
        if (cin.fail()) {
            clearInput();
            continue;}
        switch (choice) {
            case 1: viewBooks(); break;
            case 2: searchBookByName(); break;
            case 3: searchBookByType(); break;}
    } while (choice != 4);}
void memberMenu() {
    int choice;
    do {
        cout << "\n---** MEMBER MENU **---\n";
        cout << "1. Add Member\n2. View Members\n3. Update Member\n4. Delete Member\n5. Exit\n";
        cout << "Enter choice = ";
        cin >> choice;
        if (cin.fail()) {
            clearInput();
            continue;}
        switch (choice) {
            case 1: addMember(); break;
            case 2: viewMembers(); break;
            case 3: updateMember(); break;
            case 4: deleteMember(); break;}
    } while (choice != 5);}
void addBook() {
    Book b;
    ofstream file(BOOK_FILE, ios::binary | ios::app); // open file to add data
    cout << "Book ID: ";
    cin >> b.id;
    clearInput();
    cout << "Book Name: ";
    cin.getline(b.name, 50);
    cout << "Book Type: ";
    cin.getline(b.type, 30);
    b.issued = false;         // book is available
    file.write((char*)&b, sizeof(b));  // save book
    file.close();
    cout << "Book added\n";}
void viewBooks() {
    Book b;
    ifstream file(BOOK_FILE, ios::binary);
    if (!file) {
        cout << "No books found\n";
        return;}
    while (file.read((char*)&b, sizeof(b))) { // read all books
        cout << "ID: " << b.id
             << " | Name: " << b.name
             << " | Type: " << b.type
             << " | Status: " << (b.issued ? "Issued" : "Available") << endl;}
    file.close();}
void searchBookById() {
    Book b;
    int id;
    bool found = false;
    cout << "Enter Book ID: ";
    cin >> id;
    ifstream file(BOOK_FILE, ios::binary);
    while (file.read((char*)&b, sizeof(b))) {
        if (b.id == id) {     // ID match
            cout << "Book Found: " << b.name << endl;
            found = true;
            break;}}
    if (!found)
        cout << "Book not found\n";
    file.close();}
void searchBookByName() {
    Book b;
    char name[50];
    bool found = false;
    clearInput();
    cout << "Enter Book Name: ";
    cin.getline(name, 50);
    ifstream file(BOOK_FILE, ios::binary);
    while (file.read((char*)&b, sizeof(b))) {
        if (strcmp(b.name, name) == 0) {  // compare names
            cout << "ID: " << b.id << " | Type: " << b.type << endl;
            found = true;}}
    if (!found)
        cout << "Book not found\n";
    file.close();}
void searchBookByType() {
    Book b;
    char type[30];
    bool found = false;
    clearInput();
    cout << "Enter Book Type: ";
    cin.getline(type, 30);
    ifstream file(BOOK_FILE, ios::binary);
    while (file.read((char*)&b, sizeof(b))) {
        if (strcmp(b.type, type) == 0) {
            cout << "ID: " << b.id << " | Name: " << b.name << endl;
            found = true;}}
    if (!found)
        cout << "No books found\n";
    file.close();
}
void updateBook() {
    Book b;
    int id;
    bool found = false;
    fstream file(BOOK_FILE, ios::binary | ios::in | ios::out);
    cout << "Enter Book ID: ";
    cin >> id;
    clearInput();
    while (file.read((char*)&b, sizeof(b))) {
        if (b.id == id) {
            cout << "New Name: ";
            cin.getline(b.name, 50);
            file.seekp(-sizeof(b), ios::cur); // move pointer back
            file.write((char*)&b, sizeof(b));
            found = true;
            break;}}
    if (!found)
        cout << "Book not found\n";
    file.close();}
void deleteBook() {
    Book b;
    int id;
    bool found = false;
    ifstream in(BOOK_FILE, ios::binary);
    ofstream out("temp.dat", ios::binary); // temp file
    cout << "Enter Book ID: ";
    cin >> id;
    while (in.read((char*)&b, sizeof(b))) {
        if (b.id != id)
            out.write((char*)&b, sizeof(b));
        else
            found = true;}
    in.close();
    out.close();
    remove(BOOK_FILE);            // delete old file
    rename("temp.dat", BOOK_FILE); // rename temp
    if (found) cout << "Book deleted.\n";
    else cout << "Book not found\n";}
void addMember() {
    Member m;
    ofstream file(MEMBER_FILE, ios::binary | ios::app);
    cout << "Member ID: ";
    cin >> m.id;
    clearInput();
    cout << "Member Name: ";
    cin.getline(m.name, 50);
    cout << "Contact: ";
    cin.getline(m.contact, 30);
    file.write((char*)&m, sizeof(m));
    file.close();
    cout << "Member added\n";}
void viewMembers() {
    Member m;
    ifstream file(MEMBER_FILE, ios::binary);
    while (file.read((char*)&m, sizeof(m))) {
        cout << "ID: " << m.id
             << " | Name: " << m.name
             << " | Contact: " << m.contact << endl;}
    file.close();}
void updateMember() {
    Member m;
    int id;
    bool found = false;
    fstream file(MEMBER_FILE, ios::binary | ios::in | ios::out);
    cout << "Enter Member ID: ";
    cin >> id;
    clearInput();
    while (file.read((char*)&m, sizeof(m))) {
        if (m.id == id) {
            cout << "New Name: ";
            cin.getline(m.name, 50);
            file.seekp(-sizeof(m), ios::cur);
            file.write((char*)&m, sizeof(m));
            found = true;
            break;}}
    if (!found)
        cout << "Member not found\n";
    file.close();}
void deleteMember() {
    Member m;
    int id;
    bool found = false;
    ifstream in(MEMBER_FILE, ios::binary);
    ofstream out("tempM.dat", ios::binary);
    cout << "Enter Member ID: ";
    cin >> id;
    while (in.read((char*)&m, sizeof(m))) {
        if (m.id != id)
            out.write((char*)&m, sizeof(m));
        else
            found = true;}
    in.close();
    out.close();
    remove(MEMBER_FILE);
    rename("tempM.dat", MEMBER_FILE);
    if (found) cout << "Member deleted\n";
    else cout << "Member not found\n";}
