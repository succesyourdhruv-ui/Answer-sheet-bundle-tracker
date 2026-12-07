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



class ExamCell {
private:
    Bundle** bundles;
    int totalBundles;
    int nextSheetID;

public:
    ExamCell(int totalSheets) {
        if (totalSheets <= 0)
            throw invalid_argument("Enter a valid sheet count!");

        totalBundles = (totalSheets + CAPACITY - 1) / CAPACITY;
        nextSheetID = 1;

        bundles = new Bundle*[totalBundles];

        int created = 0;

        try {
            for (; created < totalBundles; created++) {
                bundles[created] = new Bundle(created + 1);
            }
        }
        catch (...) {
            while (created > 0)
                delete bundles[--created];

            delete[] bundles;
            throw;
        }

        
        for (int i = 0; i < totalSheets; i++) {
            bundles[i / CAPACITY]->addSheet(nextSheetID++);
        }

        cout << "\nAutomatically created "
             << totalBundles << " bundles.\n";
    }

    
    int findAvailableBundle() {
        for (int i = 0; i < totalBundles; i++) {
            if (!bundles[i]->isAssigned() &&
                bundles[i]->getCount() > 0)
                return i;
        }

        return -1;
    }

    void autoIssue(string name) {
        int index = findAvailableBundle();

        if (index == -1)
            throw runtime_error("No available bundle!");

        bundles[index]->issue(name);
    }

    void returnByEvaluator(string name) {
        for (int i = 0; i < totalBundles; i++) {
            if (bundles[i]->evaluator.name == name) {
                bundles[i]->returnBundle();
                return;
            }
        }

        throw runtime_error("Evaluator not found!");
    }

    void transfer(int from, int to, int number) {
        if (from < 1 || from > totalBundles ||
            to < 1 || to > totalBundles || from == to)
            throw out_of_range("Invalid bundle selection!");

        bundles[from - 1]->transfer(
            *bundles[to - 1], number);
    }
    void display() {
        cout << "\n===== CURRENT BUNDLE STATUS =====\n";

        for (int i = 0; i < totalBundles; i++)
            bundles[i]->display();
    }

    ~ExamCell() {
        for (int i = 0; i < totalBundles; i++)
            delete bundles[i];

        delete[] bundles;

        cout << "Exam Cell Memory Released\n";
    }
};