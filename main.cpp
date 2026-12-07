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
int main() {
    try {
        int totalSheets;

        cout << "=================================\n";
        cout << " SMART ANSWER SHEET TRACKER\n";
        cout << "=================================\n";

        cout << "Enter total answer sheets: ";
        cin >> totalSheets;

        ExamCell exam(totalSheets);

        int choice;

        do {
            cout << "\n========== MENU ==========\n";
            cout << "1. Auto Issue Bundle\n";
            cout << "2. Return Bundle\n";
            cout << "3. Transfer Sheets\n";
            cout << "4. Display All Bundles\n";
            cout << "5. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            try {
                if (choice == 1) {
                    string name;
                    cout << "Enter evaluator name: ";
                    cin >> name;

                    exam.autoIssue(name);
                }

                else if (choice == 2) {
                    string name;
                    cout << "Enter evaluator name: ";
                    cin >> name;

                    exam.returnByEvaluator(name);
                }

                else if (choice == 3) {
                    int from, to, number;

                    cout << "Source Bundle ID: ";
                    cin >> from;

                    cout << "Target Bundle ID: ";
                    cin >> to;

                    cout << "Number of sheets: ";
                    cin >> number;

                    exam.transfer(from, to, number);
                }

                else if (choice == 4) {
                    exam.display();
                }

                else if (choice == 5) {
                    cout << "Exiting System...\n";
                }

                else {
                    cout << "Invalid menu choice!\n";
                }
            }
            catch (const exception& e) {
                cout << "Error: " << e.what() << endl;
            }

        } while (choice != 5);

    }
    catch (const exception& e) {
        cout << "System Error: " << e.what() << endl;
    }

    return 0;
}