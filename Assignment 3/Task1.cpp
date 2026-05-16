#include <iostream>
#include <string>
using namespace std;

struct Node {
    int rollNo;
    string name;
    Node* next;

    Node(int r, string n) : rollNo(r), name(n), next(nullptr) {}
};

class WaitingList {
private:
    Node* head;

public:
    WaitingList() : head(nullptr) {}
    void insertAtEnd(int rollNo, string name) {
        Node* newNode = new Node(rollNo, name);
        if (head == nullptr) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next != nullptr)
                temp = temp->next;
            temp->next = newNode;
        }
        cout << "Student " << name << " (Roll No: " << rollNo << ") added to waiting list.\n";
    }

    void deleteByRollNo(int rollNo) {
        if (head == nullptr) {
            cout << "Waiting list is empty.\n";
            return;
        }
        if (head->rollNo == rollNo) {
            Node* temp = head;
            head = head->next;
            cout << "Student " << temp->name << " (Roll No: " << temp->rollNo << ") removed from waiting list.\n";
            delete temp;
            return;
        }
        Node* prev = head;
        Node* curr = head->next;
        while (curr != nullptr) {
            if (curr->rollNo == rollNo) {
                prev->next = curr->next;
                cout << "Student " << curr->name << " (Roll No: " << curr->rollNo << ") removed from waiting list.\n";
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
        cout << "Student with Roll No " << rollNo << " not found.\n";
    }

    void searchStudent(int rollNo) {
        Node* temp = head;
        while (temp != nullptr) {
            if (temp->rollNo == rollNo) {
                cout << "Student Found!\n";
                cout << "  Roll No : " << temp->rollNo << "\n";
                cout << "  Name    : " << temp->name << "\n";
                return;
            }
            temp = temp->next;
        }
        cout << "Student with Roll No " << rollNo << " not found.\n";
    }

    void displayList() {
        if (head == nullptr) {
            cout << "Waiting list is empty.\n";
            return;
        }
        cout << "\n========= Waiting List =========\n";
        cout << "  No.  Roll No   Name\n";
        cout << "  ---  -------   ----\n";
        Node* temp = head;
        int i = 1;
        while (temp != nullptr) {
            cout << "  " << i++ << ".   " << temp->rollNo << "       " << temp->name << "\n";
            temp = temp->next;
        }
        cout << "================================\n";
    }
    void countStudents() {
        int count = 0;
        Node* temp = head;
        while (temp != nullptr) {
            count++;
            temp = temp->next;
        }
        cout << "Total students in waiting list: " << count << "\n";
    }
};

int main() {
    WaitingList wl;

    cout << "======================================\n";
    cout << "   University Lab Waiting List System \n";
    cout << "======================================\n\n";

    cout << "--- Adding Students ---\n";
    wl.insertAtEnd(101, "Ali Hassan");
    wl.insertAtEnd(102, "Sara Ahmed");
    wl.insertAtEnd(103, "Usman Khan");
    wl.insertAtEnd(104, "Fatima Noor");
    wl.insertAtEnd(105, "Bilal Raza");

    cout << "\n--- Complete Waiting List ---";
    wl.displayList();

    cout << "\n--- Searching for Roll No 103 ---\n";
    wl.searchStudent(103);

    cout << "\n--- Deleting Roll No 102 ---\n";
    wl.deleteByRollNo(102);

    cout << "\n--- Updated Waiting List ---";
    wl.displayList();

    cout << "\n--- Student Count ---\n";
    wl.countStudents();

    return 0;
}