#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>

using namespace std;

// ==========================================
// DATA MODEL FOR EMERGENCY AMBULANCE SYSTEM
// ==========================================
struct DispatchRecord {
    string recordID;
    string patientName;
    string emergencyDetails;
    int priority; // 1 = Highest, 2 = Medium, 3 = Normal
};

// ==========================================
// MANDATORY PROGRAM IDENTIFICATION BANNER
// ==========================================
void displayBanner() {
    time_t now = time(0);
    tm* ltm = localtime(&now);

    char dateStr[20];
    char timeStr[20];
    strftime(dateStr, sizeof(dateStr), "%Y-%m-%d", ltm);
    strftime(timeStr, sizeof(timeStr), "%I:%M:%S %p", ltm);

    cout << "====================================================================\n";
    cout << "DATA STRUCTURES AND ALGORITHMS\n";
    cout << "ASSIGNMENT 3\n";
    cout << "Student Name: Rayyan Elahi\n";
    cout << "Roll Number: F24-0959\n";
    cout << "Date       : " << dateStr << "\n";
    cout << "Time       : " << timeStr << "\n";
    cout << "System     : Emergency Ambulance Dispatch System (U = 9)\n";
    cout << "====================================================================\n\n";
}

void printRecordInline(const DispatchRecord& r) {
    cout << "[" << r.recordID << " | " << r.patientName << " | P" << r.priority
         << " | " << r.emergencyDetails << "]";
}

// ==========================================
// PART 1: QUEUE USING SINGLY LINKED LIST
// ==========================================
struct QNode {
    DispatchRecord data;
    QNode* next;
    QNode(DispatchRecord rec) : data(rec), next(nullptr) {}
};

class LinkedQueue {
private:
    QNode* frontNode;
    QNode* rearNode;
    int count;

public:
    LinkedQueue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    ~LinkedQueue() {
        while (!isEmpty()) {
            dequeue(false);
        }
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    int size() const {
        return count;
    }

    void enqueue(DispatchRecord rec) {
        QNode* newNode = new QNode(rec);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        count++;
    }

    bool dequeue(bool verbose = true) {
        if (isEmpty()) {
            if (verbose) {
                cout << "  [Underflow Error] Queue is empty! Cannot dequeue any dispatch record.\n";
            }
            return false;
        }
        QNode* temp = frontNode;
        if (verbose) {
            cout << "  -> Dequeued Record: ";
            printRecordInline(temp->data);
            cout << "\n";
        }
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    void displayFrontRearSize() const {
        cout << "     Current Size: " << count << "\n";
        if (isEmpty()) {
            cout << "     Front Record: NULL (Empty)\n";
            cout << "     Rear Record : NULL (Empty)\n";
        } else {
            cout << "     Front Record: ";
            printRecordInline(frontNode->data);
            cout << "\n     Rear Record : ";
            printRecordInline(rearNode->data);
            cout << "\n";
        }
    }

    void display() const {
        if (isEmpty()) {
            cout << "  Queue is currently EMPTY.\n";
            return;
        }
        QNode* curr = frontNode;
        int pos = 1;
        while (curr != nullptr) {
            cout << "  " << setw(2) << pos++ << ". ";
            printRecordInline(curr->data);
            cout << "\n";
            curr = curr->next;
        }
    }
};

// ==========================================
// PART 2: PRIORITY QUEUE (SORTED LINKED LIST)
// ==========================================
class PriorityQueue {
private:
    QNode* head;
    int count;

public:
    PriorityQueue() : head(nullptr), count(0) {}

    ~PriorityQueue() {
        while (!isEmpty()) {
            serveNext(false);
        }
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    // Strict '<' ensures FIFO stability for equal priorities:
    // New node is inserted AFTER all existing nodes with priority <= rec.priority.
    void insert(DispatchRecord rec) {
        QNode* newNode = new QNode(rec);
        if (head == nullptr || rec.priority < head->data.priority) {
            newNode->next = head;
            head = newNode;
        } else {
            QNode* curr = head;
            while (curr->next != nullptr && curr->next->data.priority <= rec.priority) {
                curr = curr->next;
            }
            newNode->next = curr->next;
            curr->next = newNode;
        }
        count++;
    }

    bool serveNext(bool verbose = true) {
        if (isEmpty()) {
            if (verbose) cout << "  Priority Queue is empty.\n";
            return false;
        }
        QNode* temp = head;
        if (verbose) {
            cout << "  Serving -> ";
            printRecordInline(temp->data);
            cout << "\n";
        }
        head = head->next;
        delete temp;
        count--;
        return true;
    }

    void displayCompact() const {
        if (isEmpty()) {
            cout << "  [EMPTY]\n";
            return;
        }
        QNode* curr = head;
        cout << "  HEAD -> ";
        while (curr != nullptr) {
            cout << "[" << curr->data.recordID << "(P" << curr->data.priority << ")]";
            if (curr->next != nullptr) cout << " -> ";
            curr = curr->next;
        }
        cout << " -> NULL\n";
    }
};

// ==========================================
// PART 3: DEQUE USING DOUBLY LINKED LIST
// ==========================================
struct DNode {
    DispatchRecord data;
    DNode* prev;
    DNode* next;
    DNode(DispatchRecord rec) : data(rec), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedDeque {
private:
    DNode* frontNode;
    DNode* rearNode;
    int count;

public:
    DoublyLinkedDeque() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    ~DoublyLinkedDeque() {
        while (!isEmpty()) {
            deleteFront(false);
        }
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    void insertFront(DispatchRecord rec) {
        DNode* newNode = new DNode(rec);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            newNode->next = frontNode;
            frontNode->prev = newNode;
            frontNode = newNode;
        }
        count++;
    }

    void insertRear(DispatchRecord rec) {
        DNode* newNode = new DNode(rec);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            newNode->prev = rearNode;
            rearNode->next = newNode;
            rearNode = newNode;
        }
        count++;
    }

    bool deleteFront(bool verbose = true) {
        if (isEmpty()) {
            if (verbose) cout << "  [Underflow] Deque is empty!\n";
            return false;
        }
        DNode* temp = frontNode;
        if (verbose) {
            cout << "  Deleted from FRONT: ";
            printRecordInline(temp->data);
            cout << "\n";
        }
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        } else {
            frontNode->prev = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    bool deleteRear(bool verbose = true) {
        if (isEmpty()) {
            if (verbose) cout << "  [Underflow] Deque is empty!\n";
            return false;
        }
        DNode* temp = rearNode;
        if (verbose) {
            cout << "  Deleted from REAR: ";
            printRecordInline(temp->data);
            cout << "\n";
        }
        rearNode = rearNode->prev;
        if (rearNode == nullptr) {
            frontNode = nullptr;
        } else {
            rearNode->next = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "  Deque is EMPTY.\n";
            return;
        }
        DNode* curr = frontNode;
        cout << "  FRONT <-> ";
        while (curr != nullptr) {
            cout << "[" << curr->data.recordID << ":" << curr->data.patientName << "(P" << curr->data.priority << ")]";
            if (curr->next != nullptr) cout << " <-> ";
            curr = curr->next;
        }
        cout << " <-> REAR (Size: " << count << ")\n";
    }
};

// ==========================================
// PART 4: SEARCHING & SORTING ON ARRAYS
// ==========================================
void linearSearch(DispatchRecord arr[], int n, const string& targetID) {
    int comparisons = 0;
    int foundIndex = -1;
    for (int i = 0; i < n; i++) {
        comparisons++;
        if (arr[i].recordID == targetID) {
            foundIndex = i;
            break;
        }
    }
    cout << "  Linear Search for ID [" << targetID << "]: ";
    if (foundIndex != -1) {
        cout << "FOUND at index " << foundIndex << " -> ";
        printRecordInline(arr[foundIndex]);
        cout << "\n";
    } else {
        cout << "NOT FOUND.\n";
    }
    cout << "  Total Comparisons Performed: " << comparisons << "\n\n";
}

void selectionSortByID(DispatchRecord arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j].recordID < arr[minIdx].recordID) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            DispatchRecord temp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = temp;
        }
    }
}

void binarySearch(DispatchRecord arr[], int n, const string& targetID) {
    int low = 0;
    int high = n - 1;
    int comparisons = 0;
    int foundIndex = -1;
    int iteration = 1;

    cout << "  Binary Search for ID [" << targetID << "]:\n";
    while (low <= high) {
        int mid = low + (high - low) / 2;
        comparisons++;
        cout << "    Iteration " << iteration++ << ": low = " << low
             << ", mid = " << mid << " (ID=" << arr[mid].recordID << "), high = " << high << "\n";

        if (arr[mid].recordID == targetID) {
            foundIndex = mid;
            break;
        } else if (arr[mid].recordID < targetID) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    if (foundIndex != -1) {
        cout << "  Result: FOUND at index " << foundIndex << " -> ";
        printRecordInline(arr[foundIndex]);
        cout << "\n";
    } else {
        cout << "  Result: NOT FOUND.\n";
    }
    cout << "  Total Comparisons Performed: " << comparisons << "\n\n";
}

// ==========================================
// INITIALIZE PERSONALIZED RECORDS (RR = 59)
// ==========================================
void loadPersonalizedData(DispatchRecord records[], int& n, DispatchRecord& vipRecord) {
    // RR = 59, T = 5, U = 9 -> N = 8 + (59 % 5) = 12
    n = 12;
    string names[12] = {
        "Rayyan Elahi", "Hamza Tariq", "Ayesha Siddiqui", "Bilal Ahmed",
        "Zainab Bibi", "Usman Ghani", "Fatima Noor", "Kamran Khan",
        "Sanaullah Shah", "Maryam Javed", "Tariq Mehmood", "Hina Pervaiz"
    };
    string details[12] = {
        "Cardiac Arrest - Tarbela Ghazi Hospital",
        "Road Traffic Accident - Ghazi Barotha Road",
        "Severe Respiratory Distress - Khalabat Sector 2",
        "Acute Appendicitis Transfer - DHQ Haripur",
        "Obstetric Emergency - Qaziabad Ghazi",
        "Fracture & Trauma - Topi Road Interchange",
        "High Fever & Seizures - Sobra City Colony",
        "Industrial Burn Injury - Hattar Industrial Estate",
        "Diabetic Coma - Pind Hashim Khan",
        "Allergic Anaphylaxis - Main Bazar Ghazi",
        "Stroke Symptoms - Sirikot Village",
        "Heatstroke & Dehydration - Tarbela Dam Colony"
    };

    for (int i = 0; i < n; i++) {
        int k = i + 1;
        string seq = (k < 10) ? ("0" + to_string(k)) : to_string(k);
        records[i].recordID = "59" + seq;
        records[i].patientName = names[i];
        records[i].emergencyDetails = details[i];
        records[i].priority = ((k * (9 + 2) + 5) % 3) + 1;
    }

    vipRecord.recordID = "5999";
    vipRecord.patientName = "VIP Governor Escort";
    vipRecord.emergencyDetails = "Critical Air-Ambulance Transfer - Helipad";
    vipRecord.priority = 1;
}

// ==========================================
// EXECUTION MODULES FOR EACH PART
// ==========================================
void runPart1(DispatchRecord records[], int n) {
    cout << "\n--- PART 1: QUEUE USING SINGLY LINKED LIST ---\n";
    LinkedQueue q;
    cout << "1. Enqueueing all " << n << " generated records in original order...\n";
    for (int i = 0; i < n; i++) {
        q.enqueue(records[i]);
    }
    cout << "\n2. Complete Queue Contents:\n";
    q.display();

    cout << "\n3. Dequeueing first 3 records one by one:\n";
    for (int i = 1; i <= 3; i++) {
        cout << "  [Dequeue Operation #" << i << "]\n";
        q.dequeue();
        q.displayFrontRearSize();
    }

    cout << "\n4. Demonstrating emptying the queue & underflow on empty queue:\n";
    while (!q.isEmpty()) {
        q.dequeue(false);
    }
    cout << "  All remaining records dequeued.\n";
    q.displayFrontRearSize();
    cout << "  Attempting dequeue on empty queue:\n";
    q.dequeue(true);
}

void runPart2(DispatchRecord records[], int n) {
    cout << "\n--- PART 2: PRIORITY QUEUE USING SORTED LINKED LIST ---\n";
    PriorityQueue pq;
    cout << "1. Inserting all " << n << " records individually (displaying after each insertion):\n";
    for (int i = 0; i < n; i++) {
        cout << "  Insert #" << (i + 1) << " [" << records[i].recordID << ", P" << records[i].priority << "]:\n";
        pq.insert(records[i]);
        pq.displayCompact();
    }

    cout << "\n2. Serving and removing all records in priority order:\n";
    int step = 1;
    while (!pq.isEmpty()) {
        cout << "  " << setw(2) << step++ << ". ";
        pq.serveNext(true);
    }
}

void runPart3(DispatchRecord records[], int n, DispatchRecord vipRecord) {
    cout << "\n--- PART 3: DEQUE IMPLEMENTATION (DOUBLY LINKED LIST) ---\n";
    DoublyLinkedDeque dq;
    cout << "1. Inserting all " << n << " original records at the REAR:\n";
    for (int i = 0; i < n; i++) {
        dq.insertRear(records[i]);
        cout << "  After insertRear(" << records[i].recordID << "):\n";
        dq.display();
    }

    cout << "\n2. Inserting VIP record (" << vipRecord.recordID << ") at the FRONT:\n";
    dq.insertFront(vipRecord);
    dq.display();

    cout << "\n3. Removing most recently arrived original record (" << records[n - 1].recordID << ") from REAR:\n";
    dq.deleteRear();
    dq.display();

    cout << "\n4. Demonstrating additional insertion & deletion from both ends:\n";
    DispatchRecord extraFront = {"5988", "Emergency Trauma Unit", "Heli-Pad Transfer", 1};
    cout << "  -> insertFront(5988):\n";
    dq.insertFront(extraFront);
    dq.display();

    cout << "  -> deleteFront():\n";
    dq.deleteFront();
    dq.display();

    cout << "  -> insertRear(5912 - Re-queued):\n";
    dq.insertRear(records[n - 1]);
    dq.display();

    cout << "  -> deleteRear():\n";
    dq.deleteRear();
    dq.display();
}

void runPart4(DispatchRecord records[], int n) {
    cout << "\n--- PART 4: LINEAR & BINARY SEARCH ON ARRAYS ---\n";
    DispatchRecord arr[20];
    for (int i = 0; i < n; i++) arr[i] = records[i];

    string existingID = "5912"; // 59 followed by ((59 % 12) + 1) = 12
    string missingID = "5900";  // 59 followed by 00

    cout << "A. LINEAR SEARCH (Unsorted Array):\n";
    linearSearch(arr, n, existingID);
    linearSearch(arr, n, missingID);

    cout << "B. BINARY SEARCH (Sorted Array by Record ID):\n";
    selectionSortByID(arr, n);
    cout << "  Sorted Array IDs: ";
    for (int i = 0; i < n; i++) cout << arr[i].recordID << (i < n - 1 ? ", " : "\n\n");

    binarySearch(arr, n, existingID);
    binarySearch(arr, n, missingID);
}

int main() {
    DispatchRecord records[20];
    DispatchRecord vipRecord;
    int n = 0;
    loadPersonalizedData(records, n, vipRecord);

    int choice;
    do {
        displayBanner();
        cout << "MENU - SELECT PRACTICAL TASK:\n";
        cout << "  1. Part 1: Queue Using a Singly Linked List\n";
        cout << "  2. Part 2: Priority Queue Using a Sorted Linked List\n";
        cout << "  3. Part 3: Deque Implementation (Doubly Linked List)\n";
        cout << "  4. Part 4: Searching in Unsorted and Sorted Arrays\n";
        cout << "  5. Run All Parts Sequentially\n";
        cout << "  0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: runPart1(records, n); break;
            case 2: runPart2(records, n); break;
            case 3: runPart3(records, n, vipRecord); break;
            case 4: runPart4(records, n); break;
            case 5:
                runPart1(records, n);
                runPart2(records, n);
                runPart3(records, n, vipRecord);
                runPart4(records, n);
                break;
            case 0:
                cout << "Exiting Emergency Ambulance Dispatch System.\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
        if (choice != 0) {
            cout << "\nPress Enter to return to menu...";
            cin.ignore();
            cin.get();
            cout << "\n";
        }
    } while (choice != 0);

    return 0;
}
