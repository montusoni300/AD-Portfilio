#include <iostream>
#include <map>
#include <string>
using namespace std;

struct Book {
    string title;
    string issuedTo;   // khali ho to book available hai
};

map<int, Book> books;  // id -> book

int main() {
    int ch;
    do {
        cout << "\n1.Add 2.Issue 3.Return 4.List 0.Exit\n> ";
        cin >> ch;

        if (ch == 1) {
            int id; string title;
            cout << "ID aur Title: ";
            cin >> id >> title;
            books[id] = {title, ""};
        }
        else if (ch == 2) {
            int id; string name;
            cout << "Book ID aur Member name: ";
            cin >> id >> name;
            if (!books.count(id))                 cout << "Book nahi mili.\n";
            else if (books[id].issuedTo != "")    cout << "Pehle se issued hai.\n";
            else { books[id].issuedTo = name;     cout << "Issued!\n"; }
        }
        else if (ch == 3) {
            int id;
            cout << "Book ID: ";
            cin >> id;
            if (books.count(id)) { books[id].issuedTo = ""; cout << "Returned!\n"; }
            else cout << "Book nahi mili.\n";
        }
        else if (ch == 4) {
            for (auto& [id, b] : books)
                cout << id << ": " << b.title
                     << (b.issuedTo == "" ? " [available]" : " [issued to " + b.issuedTo + "]") << "\n";
        }
    } while (ch != 0 && cin);
}
