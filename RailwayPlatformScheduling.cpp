#include <iostream>
#include <queue>
#include <string>
#include <vector>
#include <limits>
using namespace std;

struct Train {
    int trainNo;
    string trainName;
    int priority;       // 1 = Emergency, 2 = Express, 3 = Normal
    unsigned long long arrivalOrder;
};

// Higher priority means a smaller priority number.
// For equal priorities, the train that arrived first is scheduled first.
struct CompareTrain {
    bool operator()(const Train& a, const Train& b) const {
        if (a.priority != b.priority)
            return a.priority > b.priority;
        return a.arrivalOrder > b.arrivalOrder;
    }
};

queue<Train> normalQueue;
priority_queue<Train, vector<Train>, CompareTrain> priorityQueue;
unsigned long long nextArrivalOrder = 0;

void addNormalTrain() {
    Train train;

    cout << "Enter Train Number: ";
    if (!(cin >> train.trainNo)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\\n');
        cout << "Invalid train number.\\n";
        return;
    }

    cout << "Enter Train Name: ";
    getline(cin >> ws, train.trainName);

    train.priority = 3;
    train.arrivalOrder = nextArrivalOrder++;
    normalQueue.push(train);

    cout << "\\nNormal train added successfully!\\n";
}

void addPriorityTrain() {
    Train train;

    cout << "Enter Train Number: ";
    if (!(cin >> train.trainNo)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\\n');
        cout << "Invalid train number.\\n";
        return;
    }

    cout << "Enter Train Name: ";
    getline(cin >> ws, train.trainName);

    cout << "\\nSelect Train Priority:\\n";
    cout << "1. Emergency Train\\n";
    cout << "2. Express Train\\n";
    cout << "Enter Priority: ";

    if (!(cin >> train.priority) ||
        (train.priority != 1 && train.priority != 2)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\\n');
        cout << "Invalid priority. Please select 1 or 2.\\n";
        return;
    }

    train.arrivalOrder = nextArrivalOrder++;
    priorityQueue.push(train);

    cout << "\\nPriority train added successfully!\\n";
}

void scheduleNextTrain() {
    Train train;

    // Priority trains are scheduled before normal trains.
    if (!priorityQueue.empty()) {
        train = priorityQueue.top();
        priorityQueue.pop();
        cout << "\\nPriority train scheduled!\\n";
    } else if (!normalQueue.empty()) {
        train = normalQueue.front();
        normalQueue.pop();
        cout << "\\nNormal train scheduled!\\n";
    } else {
        cout << "\\nNo train available for scheduling.\\n";
        return;
    }

    cout << "----------------------------------\\n";
    cout << "Train Number : " << train.trainNo << '\\n';
    cout << "Train Name   : " << train.trainName << '\\n';

    if (train.priority == 1)
        cout << "Priority     : Emergency\\n";
    else if (train.priority == 2)
        cout << "Priority     : Express\\n";
    else
        cout << "Priority     : Normal\\n";

    cout << "Train scheduled successfully!\\n";
}

void displayNormalQueue() {
    if (normalQueue.empty()) {
        cout << "\\nNormal queue is empty.\\n";
        return;
    }

    // Display a copy so the original queue remains unchanged.
    queue<Train> temp = normalQueue;

    cout << "\\n--- Normal Train Queue (FIFO) ---\\n";
    while (!temp.empty()) {
        const Train& train = temp.front();
        cout << "Train No: " << train.trainNo
             << " | Name: " << train.trainName << '\\n';
        temp.pop();
    }
}

void displayPriorityQueue() {
    if (priorityQueue.empty()) {
        cout << "\\nPriority queue is empty.\\n";
        return;
    }

    // Display a copy so the original priority queue remains unchanged.
    auto temp = priorityQueue;

    cout << "\\n--- Priority Train Queue ---\\n";
    while (!temp.empty()) {
        const Train& train = temp.top();
        cout << "Train No: " << train.trainNo
             << " | Name: " << train.trainName
             << " | Priority: ";

        if (train.priority == 1)
            cout << "Emergency";
        else
            cout << "Express";

        cout << '\\n';
        temp.pop();
    }
}

int main() {
    int choice;

    do {
        cout << "\\n======================================\\n";
        cout << " RAILWAY PLATFORM SCHEDULING SYSTEM\\n";
        cout << "======================================\\n";
        cout << "1. Add Normal Train\\n";
        cout << "2. Add Priority Train\\n";
        cout << "3. Schedule Next Train\\n";
        cout << "4. Display Normal Queue\\n";
        cout << "5. Display Priority Queue\\n";
        cout << "6. Exit\\n";
        cout << "\\nEnter Your Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\\n');
            cout << "\\nInvalid input. Please enter a number.\\n";
            continue;
        }

        switch (choice) {
            case 1:
                addNormalTrain();
                break;
            case 2:
                addPriorityTrain();
                break;
            case 3:
                scheduleNextTrain();
                break;
            case 4:
                displayNormalQueue();
                break;
            case 5:
                displayPriorityQueue();
                break;
            case 6:
                cout << "\\nThank you! Railway Scheduling System closed.\\n";
                break;
            default:
                cout << "\\nInvalid choice. Please try again.\\n";
        }
    } while (choice != 6);

    return 0;
}
