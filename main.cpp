#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

const int CAPACITY = 50;

// Sheet Class
class Sheet {
public:
    int id;

    Sheet(int i = 0) : id(i) {}
};

// Evaluator Class
class Evaluator {
public:
    string name;

    Evaluator() : name("Not Assigned") {}
};

// Bundle Class
class Bundle {
private:
    Sheet* sheets;
    int count;
    int capacity;

public:
    int id;
    Evaluator evaluator;

    Bundle(int i = 0) {
        id = i;
        count = 0;
        capacity = CAPACITY;
        sheets = new Sheet[capacity];

        cout << "Bundle " << id << " Created\n";
    }

    int availableSpace() {
        return capacity - count;
    }

    int getCount() {
        return count;
    }

    bool isAssigned() {
        return evaluator.name != "Not Assigned";
    }

    void addSheet(int sheetID) {
        if (count >= capacity)
            throw overflow_error("Bundle is full!");

        sheets[count++] = Sheet(sheetID);
    }

    void issue(string name) {
        if (isAssigned())
            throw runtime_error("Bundle already assigned!");

        evaluator.name = name;
        cout << "Bundle " << id
             << " issued to " << name << endl;
    }

    void returnBundle() {
        if (!isAssigned())
            throw runtime_error("Bundle is not assigned!");

        cout << "Bundle " << id
             << " returned by " << evaluator.name << endl;

        evaluator.name = "Not Assigned";
    }

    void transfer(Bundle& target, int number) {
        if (number <= 0 || number > count)
            throw runtime_error("Invalid sheet quantity!");

        if (target.availableSpace() < number)
            throw overflow_error("Target bundle capacity exceeded!");

        for (int i = 0; i < number; i++) {
            target.sheets[target.count++] = sheets[--count];
        }

        cout << number << " sheets transferred from Bundle "
             << id << " to Bundle " << target.id << endl;
    }

    void display() {
        cout << "\nBundle ID: " << id
             << "\nSheets: " << count
             << "\nAvailable Space: " << availableSpace()
             << "\nEvaluator: " << evaluator.name
             << "\n-------------------------\n";
    }

    ~Bundle() {
        delete[] sheets;
        cout << "Bundle " << id << " Destroyed\n";
    }
};

