// Library Management System - OOP, class relationships, STL map
#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;

class Book {
public:
    int id;
    string title, author;
    bool issued = false;
    string issuedTo;
    Book(int id, string t, string a) : id(id), title(move(t)), author(move(a)) {}
};

class Library {
    map<int, Book> books;
    map<string, vector<int>> borrowed;  // member -> book ids
    static const size_t MAX_BOOKS = 3;

public:
    void addBook(int id, const string& t, const string& a) {
        if (books.count(id)) { cout << "Book ID already exists.\n"; return; }
        books.emplace(id, Book(id, t, a));
        cout << "Added: " << t << "\n";
    }
    void issue(int id, const string& member) {
        auto it = books.find(id);
        if (it == books.end()) { cout << "No such book.\n"; return; }
        if (it->second.issued) { cout << "Already issued to " << it->second.issuedTo << ".\n"; return; }
        if (borrowed[member].size() >= MAX_BOOKS) { cout << "Limit of 3 books reached.\n"; return; }
        it->second.issued = true;
        it->second.issuedTo = member;
        borrowed[member].push_back(id);
        cout << "Issued '" << it->second.title << "' to " << member << ".\n";
    }
    void giveBack(int id) {
        auto it = books.find(id);
        if (it == books.end() || !it->second.issued) { cout << "Invalid return.\n"; return; }
        auto& list = borrowed[it->second.issuedTo];
        list.erase(remove(list.begin(), list.end(), id), list.end());
        it->second.issued = false;
        it->second.issuedTo.clear();
        cout << "Returned '" << it->second.title << "'.\n";
    }
    void search(const string& keyword) const {
        bool found = false;
        for (auto& [id, b] : books)
            if (b.title.find(keyword) != string::npos || b.author.find(keyword) != string::npos) {
                cout << id << ": " << b.title << " by " << b.author << (b.issued ? " [issued]" : "") << "\n";
                found = true;
            }
        if (!found) cout << "No match.\n";
    }
    void listAll() const {
        for (auto& [id, b] : books)
            cout << id << ": " << b.title << " by " << b.author
                 << (b.issued ? " [issued to " + b.issuedTo + "]" : " [available]") << "\n";
    }
};

int main() {
    Library lib;
    int ch;
    do {
        cout << "\n1.Add 2.Issue 3.Return 4.Search 5.List 0.Exit\n> ";
        cin >> ch;
        if (ch == 1) {
            int id; string t, a;
            cout << "ID: "; cin >> id; cin.ignore();
            cout << "Title: "; getline(cin, t);
            cout << "Author: "; getline(cin, a);
            lib.addBook(id, t, a);
        } else if (ch == 2) {
            int id; string m;
            cout << "Book ID and member name: "; cin >> id >> m;
            lib.issue(id, m);
        } else if (ch == 3) {
            int id; cout << "Book ID: "; cin >> id;
            lib.giveBack(id);
        } else if (ch == 4) {
            string k; cout << "Keyword: "; cin >> k;
            lib.search(k);
        } else if (ch == 5) lib.listAll();
    } while (ch != 0 && cin);
    return 0;
}
