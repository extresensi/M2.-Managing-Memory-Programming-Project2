#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

struct Student {
    string lastName;
    int id;
    int* scores;     // dynamically allocated
    double average;
    char letter;
};

// Function prototypes
void readData(ifstream& in, Student* roster, int numStudents, int numTests);
void calcAverages(Student* roster, int numStudents, int numTests);
void assignLetters(Student* roster, int numStudents);
void printReport(const Student* roster, int numStudents, int numTests);
void freeMemory(Student* roster, int numStudents);

int main() {
    ifstream in("student_data.txt");
    if (!in) {
        cout << "Error: Could not open input file.\n";
        return 1;
    }

    int numStudents, numTests;
    in >> numStudents >> numTests;

    // Allocate student array
    Student* roster = new Student[numStudents];

    // Read data + allocate nested arrays
    readData(in, roster, numStudents, numTests);

    // Compute averages
    calcAverages(roster, numStudents, numTests);

    // Assign letter grades
    assignLetters(roster, numStudents);

    // Print formatted report
    printReport(roster, numStudents, numTests);

    // Free all dynamic memory
    freeMemory(roster, numStudents);

    return 0;
}

void readData(ifstream& in, Student* roster, int numStudents, int numTests) {
    for (int i = 0; i < numStudents; i++) {
        in >> roster[i].lastName;
        in >> roster[i].id;

        // Allocate test score array
        roster[i].scores = new int[numTests];

        for (int j = 0; j < numTests; j++) {
            in >> roster[i].scores[j];
        }
    }
}

void calcAverages(Student* roster, int numStudents, int numTests) {
    for (int i = 0; i < numStudents; i++) {
        int sum = 0;
        for (int j = 0; j < numTests; j++) {
            sum += roster[i].scores[j];
        }
        roster[i].average = static_cast<double>(sum) / numTests;
    }
}

void assignLetters(Student* roster, int numStudents) {
    for (int i = 0; i < numStudents; i++) {
        double avg = roster[i].average;

        if (avg >= 90) roster[i].letter = 'A';
        else if (avg >= 80) roster[i].letter = 'B';
        else if (avg >= 70) roster[i].letter = 'C';
        else if (avg >= 60) roster[i].letter = 'D';
        else roster[i].letter = 'F';
    }
}

void printReport(const Student* roster, int numStudents, int numTests) {
    cout << left << setw(12) << "Name"
         << setw(8) << "ID";

    for (int t = 1; t <= numTests; t++) {
        cout << setw(8) << ("T" + to_string(t));
    }

    cout << setw(10) << "Average"
         << setw(8) << "Grade" << endl;

    cout << string(12 + 8 + 8*numTests + 10 + 8, '-') << endl;

    for (int i = 0; i < numStudents; i++) {
        cout << left << setw(12) << roster[i].lastName
             << setw(8) << roster[i].id;

        for (int j = 0; j < numTests; j++) {
            cout << setw(8) << roster[i].scores[j];
        }

        cout << setw(10) << fixed << setprecision(1) << roster[i].average
             << setw(8) << roster[i].letter
             << endl;
    }
}

void freeMemory(Student* roster, int numStudents) {
    for (int i = 0; i < numStudents; i++) {
        delete[] roster[i].scores;
    }
    delete[] roster;
}
