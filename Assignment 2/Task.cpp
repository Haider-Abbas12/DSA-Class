#include <iostream>
using namespace std;

struct PrintJob
{
    int jobId;
    int pages;
    PrintJob* next;

    PrintJob(int id, int p);
};

PrintJob::PrintJob(int id, int p)
{
    jobId = id;
    pages = p;
    next  = nullptr;
}

class PrintQueue
{
private:
    PrintJob* front;
    PrintJob* rear;
    int       count;

public:
    PrintQueue();
    ~PrintQueue();

    void enqueue(int jobId, int pages);
    void dequeue();
    void peek();
    void display();
    void totalPages();
    bool isEmpty();
};

PrintQueue::PrintQueue()
{
    front = nullptr;
    rear  = nullptr;
    count = 0;
}

PrintQueue::~PrintQueue()
{
    while (front != nullptr)
    {
        PrintJob* temp = front;
        front = front->next;
        delete temp;
    }
}

bool PrintQueue::isEmpty()
{
    return front == nullptr;
}

void PrintQueue::enqueue(int jobId, int pages)
{
    if (pages <= 0)
    {
        cout << "[ERROR] Pages must be greater than 0. Job NOT added.\n";
        return;
    }

    if (jobId <= 0)
    {
        cout << "[ERROR] Job ID must be a positive number. Job NOT added.\n";
        return;
    }

    PrintJob* current = front;
    while (current != nullptr)
    {
        if (current->jobId == jobId)
        {
            cout << "[ERROR] Job ID " << jobId << " already exists in queue. Duplicate NOT allowed.\n";
            return;
        }
        current = current->next;
    }

    PrintJob* newJob = new PrintJob(jobId, pages);

    if (rear == nullptr)
    {
        front = newJob;
        rear  = newJob;
    }
    else
    {
        rear->next = newJob;
        rear       = newJob;
    }

    count++;
    cout << "[SUCCESS] Job " << jobId << " (" << pages << " pages) added to queue.\n";
}

void PrintQueue::dequeue()
{
    if (front == nullptr)
    {
        cout << "[ERROR] Queue is empty. No job to print.\n";
        return;
    }

    PrintJob* temp = front;
    cout << "[PRINTING] Job ID: " << temp->jobId
         << " | Pages: "          << temp->pages
         << " has been printed and removed.\n";

    front = front->next;

    if (front == nullptr)
        rear = nullptr;

    delete temp;
    count--;
}

void PrintQueue::peek()
{
    if (front == nullptr)
    {
        cout << "[ERROR] Queue is empty. Nothing to peek.\n";
        return;
    }

    cout << "[PEEK] Next job to print -> "
         << "Job ID: " << front->jobId
         << " | Pages: " << front->pages << "\n";
}

void PrintQueue::display()
{
    if (front == nullptr)
    {
        cout << "[INFO] Queue is empty. No pending jobs to display.\n";
        return;
    }

    cout << "\n+----------+---------+-------+\n";
    cout << "| Position | Job ID  | Pages |\n";
    cout << "+----------+---------+-------+\n";

    PrintJob* current = front;
    int position = 1;

    while (current != nullptr)
    {
        cout << "|    " << position
             << "     |   "  << current->jobId
             << "   |   "    << current->pages
             << "   |\n";
        current = current->next;
        position++;
    }

    cout << "+----------+---------+-------+\n";
    cout << "  Total jobs in queue: " << count << "\n";
}

void PrintQueue::totalPages()
{
    if (front == nullptr)
    {
        cout << "[INFO] Queue is empty. Total pending pages: 0\n";
        return;
    }

    int total = 0;
    PrintJob* current = front;

    while (current != nullptr)
    {
        total  += current->pages;
        current = current->next;
    }

    cout << "[INFO] Total pending pages in queue: " << total << "\n";
}

int getValidInt(const string& prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        cin  >> value;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "[ERROR] Invalid input. Please enter a whole number.\n";
        }
        else
        {
            cin.ignore(1000, '\n');
            return value;
        }
    }
}

void showMenu()
{
    cout << "     PRINT QUEUE MANAGEMENT       \n";
    cout << "  1. Add Print Job (Enqueue)      \n";
    cout << "  2. Print Next Job (Dequeue)     \n";
    cout << "  3. Peek Next Job                \n";
    cout << "  4. Display All Jobs             \n";
    cout << "  5. Total Pending Pages          \n";
    cout << "  0. Exit                         \n";
    cout << "Enter your choice: ";
}

int main()
{
    PrintQueue pq;
    int choice;

    cout << "  Computer Lab Printer System    \n";
    cout << "    FIFO Queue in C++           \n";
    do
    {
        showMenu();
        choice = getValidInt("");

        switch (choice)
        {
            case 1:
            {
                int id    = getValidInt("Enter Job ID   : ");
                int pages = getValidInt("Enter Pages    : ");
                pq.enqueue(id, pages);
                break;
            }

            case 2:
            {
                pq.dequeue();
                break;
            }

            case 3:
            {
                pq.peek();
                break;
            }

            case 4:
            {
                pq.display();
                break;
            }

            case 5:
            {
                pq.totalPages();
                break;
            }

            case 0:
            {
                cout << "\n[EXIT] Shutting down printer system. Goodbye!\n";
                break;
            }

            default:
            {
                cout << "[ERROR] Invalid choice. Please select 0 to 5.\n";
                break;
            }
        }

    } while (choice != 0);

    return 0;
}