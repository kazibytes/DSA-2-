// BSE DSA Assignment #2 - CLO 3
// Printer Queue System using Simple Queue in C++
// Group Members: [ Tajweez janjua 87] | [M Saad 065]

#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct PrintJob {
    int jobId;
    int pages;
    PrintJob* next;

    PrintJob(int id, int p) {
        jobId = id;
        pages = p;
        next = nullptr;
    }
};

class PrinterQueue {
private:
    PrintJob* front;
    PrintJob* rear;
    int count;

    bool jobExists(int id) {
        PrintJob* temp = front;

        while (temp != nullptr) {
            if (temp->jobId == id) {
                return true;
            }
            temp = temp->next;
        }

        return false;
    }

public:
    PrinterQueue() {
        front = nullptr;
        rear = nullptr;
        count = 0;
    }

    ~PrinterQueue() {
        while (front != nullptr) {
            PrintJob* temp = front;
            front = front->next;
            delete temp;
        }
    }

    bool isEmpty() {
        return front == nullptr;
    }

    void addJob(int id, int pages) {
        if (id <= 0) {
            cout << "Job ID must be positive.\n";
            return;
        }

        if (pages <= 0) {
            cout << "Pages must be greater than 0.\n";
            return;
        }

        if (jobExists(id)) {
            cout << "This job ID already exists.\n";
            return;
        }

        PrintJob* newJob = new PrintJob(id, pages);

        if (isEmpty()) {
            front = newJob;
            rear = newJob;
        }
        else {
            rear->next = newJob;
            rear = newJob;
        }

        count++;
        cout << "Job " << id << " added successfully.\n";
    }

    void printJob() {
        if (isEmpty()) {
            cout << "No jobs in the queue.\n";
            return;
        }

        PrintJob* temp = front;

        cout << "Printing job " << temp->jobId
            << " with " << temp->pages << " pages.\n";

        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;
        count--;
    }

    void peekJob() {
        if (isEmpty()) {
            cout << "No job to show.\n";
            return;
        }

        cout << "Next job: " << front->jobId
            << " (" << front->pages << " pages)\n";
    }

    void showJobs() {
        if (isEmpty()) {
            cout << "No pending print jobs.\n";
            return;
        }

        PrintJob* temp = front;

        cout << "\nPending Jobs:\n";
        while (temp != nullptr) {
            cout << "Job ID: " << temp->jobId
                << ", Pages: " << temp->pages << endl;

            temp = temp->next;
        }

        cout << "Total jobs: " << count << endl;
    }

    void showTotalPages() {
        int total = 0;
        PrintJob* temp = front;

        while (temp != nullptr) {
            total += temp->pages;
            temp = temp->next;
        }

        cout << "Total pending pages: " << total << endl;
    }
};

int readNumber(string message) {
    int number;

    while (true) {
        cout << message;
        cin >> number;

        if (!cin.fail()) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return number;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a valid number.\n";
    }
}

void showMenu() {
    cout << "\n--- Printer Queue Menu ---\n";
    cout << "1. Add print job\n";
    cout << "2. Print next job\n";
    cout << "3. Show next job\n";
    cout << "4. Show all jobs\n";
    cout << "5. Show total pages\n";
    cout << "0. Exit\n";
    cout << "Enter choice: ";
}

int main() {
    PrinterQueue queue;

    queue.addJob(101, 5);
    queue.addJob(102, 12);
    queue.addJob(103, 3);
    queue.addJob(104, 8);
    queue.addJob(105, 6);

    cout << "\nInitial jobs:\n";
    queue.showJobs();

    cout << "\nPrinting two jobs:\n";
    queue.printJob();
    queue.printJob();

    cout << "\nNext job after printing two jobs:\n";
    queue.peekJob();

    cout << "\nRemaining jobs:\n";
    queue.showJobs();

    queue.showTotalPages();

    int choice;

    do {
        showMenu();
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Try again.\n";
            continue;
        }

        if (choice == 1) {
            int id = readNumber("Enter job ID: ");
            int pages = readNumber("Enter number of pages: ");
            queue.addJob(id, pages);
        }
        else if (choice == 2) {
            queue.printJob();
        }
        else if (choice == 3) {
            queue.peekJob();
        }
        else if (choice == 4) {
            queue.showJobs();
        }
        else if (choice == 5) {
            queue.showTotalPages();
        }
        else if (choice == 0) {
            cout << "Program ended.\n";
        }
        else {
            cout << "Please choose between 0 and 5.\n";
        }

    } while (choice != 0);

    return 0;
}