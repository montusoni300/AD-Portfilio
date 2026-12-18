// Student Record System - structs, vectors, sorting, file handling
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Student {
    int roll;
    string name;
    double cgpa;
};

const string FILE_NAME = "students.dat";

vector<Student> load() {
    vector<Student> v;
    ifstream in(FILE_NAME);
    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        Student s;
        string roll, cgpa;
        getline(ss, roll, ',');
        getline(ss, s.name, ',');
        getline(ss, cgpa, ',');
        s.roll = stoi(roll);
        s.cgpa = stod(cgpa);
        v.push_back(s);
    }
    return v;
}

void save(const vector<Student>& v) {
    ofstream out(FILE_NAME);
    for (auto& s : v) out << s.roll << ',' << s.name << ',' << s.cgpa << '\n';
}

void display(const vector<Student>& v) {
    cout << left << setw(8) << "Roll" << setw(15) << "Name" << "CGPA\n";
    for (auto& s : v)
        cout << setw(8) << s.roll << setw(15) << s.name << fixed << setprecision(2) << s.cgpa << "\n";
}

int main() {
    vector<Student> students = load();
    int ch;
    do {
        cout << "\n1.Add 2.List 3.Search 4.Delete 5.Sort by CGPA 6.Topper 0.Exit\n> ";
        cin >> ch;
        if (ch == 1) {
            Student s;
            cout << "Roll Name CGPA: ";
            cin >> s.roll >> s.name >> s.cgpa;
            students.push_back(s);
        } else if (ch == 2) {
            display(students);
        } else if (ch == 3) {
            int r; cout << "Roll: "; cin >> r;
            auto it = find_if(students.begin(), students.end(), [r](const Student& s) { return s.roll == r; });
            if (it != students.end()) display({*it}); else cout << "Not found\n";
        } else if (ch == 4) {
            int r; cout << "Roll: "; cin >> r;
            auto it = remove_if(students.begin(), students.end(), [r](const Student& s) { return s.roll == r; });
            cout << (it != students.end() ? "Deleted\n" : "Not found\n");
            students.erase(it, students.end());
        } else if (ch == 5) {
            sort(students.begin(), students.end(), [](const Student& a, const Student& b) { return a.cgpa > b.cgpa; });
            display(students);
        } else if (ch == 6 && !students.empty()) {
            auto top = max_element(students.begin(), students.end(), [](const Student& a, const Student& b) { return a.cgpa < b.cgpa; });
            cout << "Topper: " << top->name << " (" << top->cgpa << ")\n";
        }
        save(students);
    } while (ch != 0 && cin);
    return 0;
}
