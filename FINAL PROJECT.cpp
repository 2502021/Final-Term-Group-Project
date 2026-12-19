
#include <iostream>
#include <string>
#include <climits>
#include <cmath>
#include <algorithm>
#include <cctype>
using namespace std;

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

void printLine(char c = '-', int n = 60) {
    for (int i = 0; i < n; i++) cout << c;
    cout << endl;
}
void printHeader(const string& title) {
    cout << endl;
    printLine('=');
    cout << BOLD << CYAN << "  " << title << RESET << endl;
    printLine('=');
}
void pressEnter() {
    cout << YELLOW << "\n  Press Enter to continue..." << RESET;
    cin.ignore(); cin.get();
}

//MODULE 1: ARRAY-BASED SCHEDULE (Array List)
struct TrainSchedule {
    int trainID;
    string source;
    string destination;
    string departureTime;
    int seats;
    float fare;
};

class ScheduleArray {
    TrainSchedule arr[50];
    int size;
public:
    ScheduleArray() : size(0) {}

    void addTrain(int id, string src, string dst,
                  string dep, int seats, float fare) {
        if (size >= 50) { cout << RED << "Array full!\n" << RESET; return; }
        arr[size++] = {id, src, dst, dep, seats, fare};
        cout << GREEN << "  Train added successfully.\n" << RESET;
    }

    void displayAll() {
        if (!size) { cout << RED << "  No trains.\n" << RESET; return; }
        cout << BOLD << CYAN;
        cout << "  ID    Source         Dest           Dep     Seats   Fare\n";
        printLine('-');
        cout << RESET;
        for (int i = 0; i < size; i++) {
            cout << "  " << arr[i].trainID
                 << "    " << arr[i].source
                 << "       " << arr[i].destination
                 << "       " << arr[i].departureTime
                 << "  " << arr[i].seats
                 << "      Rs." << arr[i].fare << endl;
        }
    }

    // Linear Search
    int linearSearch(int id) {
        for (int i = 0; i < size; i++)
            if (arr[i].trainID == id) return i;
        return -1;
    }

    // Bubble Sort by trainID
    void bubbleSort() {
        for (int i = 0; i < size - 1; i++)
            for (int j = 0; j < size - i - 1; j++)
                if (arr[j].trainID > arr[j+1].trainID)
                    swap(arr[j], arr[j+1]);
        cout << GREEN << "  Sorted by Train ID.\n" << RESET;
    }

    // Binary Search (after sorting)
    int binarySearch(int id) {
        int lo = 0, hi = size - 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (arr[mid].trainID == id) return mid;
            else if (arr[mid].trainID < id) lo = mid + 1;
            else hi = mid - 1;
        }
        return -1;
    }

    // Insertion Sort by fare
    void insertionSort() {
        for (int i = 1; i < size; i++) {
            TrainSchedule key = arr[i];
            int j = i - 1;
            while (j >= 0 && arr[j].fare > key.fare) {
                arr[j+1] = arr[j]; j--;
            }
            arr[j+1] = key;
        }
        cout << GREEN << "  Sorted by Fare (Insertion Sort).\n" << RESET;
    }

    // Selection Sort by seats
    void selectionSort() {
        for (int i = 0; i < size - 1; i++) {
            int minIdx = i;
            for (int j = i+1; j < size; j++)
                if (arr[j].seats < arr[minIdx].seats) minIdx = j;
            swap(arr[i], arr[minIdx]);
        }
        cout << GREEN << "  Sorted by Seats (Selection Sort).\n" << RESET;
    }

    void searchMenu() {
        int ch, id;
        cout << "\n  1. Linear Search\n  2. Binary Search (sorts first)\n  Choice: ";
        cin >> ch;
        cout << "  Enter Train ID: "; cin >> id;
        int idx = -1;
        if (ch == 1) idx = linearSearch(id);
        else { bubbleSort(); idx = binarySearch(id); }
        if (idx != -1) {
            cout << GREEN << "  Found: Train " << arr[idx].trainID
                 << " | " << arr[idx].source << " -> " << arr[idx].destination << RESET << endl;
        } else cout << RED << "  Train not found.\n" << RESET;
    }

    void menu() {
        int ch;
        do {
            printHeader("MODULE 1: TRAIN SCHEDULE (Array)");
            cout << "  1. Add Train\n  2. Display All\n  3. Search Train\n"
                 << "  4. Bubble Sort (by ID)\n  5. Insertion Sort (by Fare)\n"
                 << "  6. Selection Sort (by Seats)\n  0. Back\n  Choice: ";
            cin >> ch;
            if (ch == 1) {
                int id, seats; string src, dst, dep; float fare;
                cout << "  ID: "; cin >> id;
                cout << "  Source: "; cin >> src;
                cout << "  Destination: "; cin >> dst;
                cout << "  Departure (e.g. 08:30): "; cin >> dep;
                cout << "  Seats: "; cin >> seats;
                cout << "  Fare: "; cin >> fare;
                addTrain(id, src, dst, dep, seats, fare);
            }
            else if (ch == 2) displayAll();
            else if (ch == 3) searchMenu();
            else if (ch == 4) bubbleSort();
            else if (ch == 5) insertionSort();
            else if (ch == 6) selectionSort();
        } while (ch != 0);
    }
};

// MODULE 2: PASSENGER LIST (Singly Linked List)
struct PassengerNode {
    int passengerID;
    string name;
    string cnic;
    int seatNo;
    PassengerNode* next;
};

class PassengerList {
    PassengerNode* head;
public:
  PassengerList() : head(nullptr) {}

    PassengerNode* createNode(int id, string name, string cnic, int seat) {
        PassengerNode* n = new PassengerNode();
        n->passengerID = id; n->name = name;
        n->cnic = cnic; n->seatNo = seat; n->next = nullptr;
        return n;
    }

    void insertEnd(int id, string name, string cnic, int seat) {
        PassengerNode* n = createNode(id, name, cnic, seat);
        if (!head) { head = n; }
        else {
            PassengerNode* t = head;
            while (t->next) t = t->next;
            t->next = n;
        }
        cout << GREEN << "  Passenger added at end.\n" << RESET;
    }

    void insertStart(int id, string name, string cnic, int seat) {
        PassengerNode* n = createNode(id, name, cnic, seat);
        n->next = head; head = n;
        cout << GREEN << "  Passenger added at start.\n" << RESET;
    }

    void insertAfterID(int afterID, int id, string name, string cnic, int seat) {
        PassengerNode* t = head;
        while (t && t->passengerID != afterID) t = t->next;
        if (!t) { cout << RED << "  ID not found.\n" << RESET; return; }
        PassengerNode* n = createNode(id, name, cnic, seat);
        n->next = t->next; t->next = n;
        cout << GREEN << "  Inserted after " << afterID << ".\n" << RESET;
    }

    void insertBeforeID(int beforeID, int id, string name, string cnic, int seat) {
        if (!head) { cout << RED << "  Empty list.\n" << RESET; return; }
        if (head->passengerID == beforeID) { insertStart(id, name, cnic, seat); return; }
        PassengerNode* t = head;
        while (t->next && t->next->passengerID != beforeID) t = t->next;
        if (!t->next) { cout << RED << "  ID not found.\n" << RESET; return; }
        PassengerNode* n = createNode(id, name, cnic, seat);
        n->next = t->next; t->next = n;
        cout << GREEN << "  Inserted before " << beforeID << ".\n" << RESET;
    }

    void deleteStart() {
        if (!head) { cout << RED << "  Empty.\n" << RESET; return; }
        PassengerNode* t = head; head = head->next; delete t;
        cout << GREEN << "  First passenger removed.\n" << RESET;
    }

    void deleteEnd() {
        if (!head) { cout << RED << "  Empty.\n" << RESET; return; }
        if (!head->next) { delete head; head = nullptr; return; }
        PassengerNode* t = head;
        while (t->next->next) t = t->next;
        delete t->next; t->next = nullptr;
        cout << GREEN << "  Last passenger removed.\n" << RESET;
    }

    void deleteAfterID(int id) {
        PassengerNode* t = head;
        while (t && t->passengerID != id) t = t->next;
        if (!t || !t->next) { cout << RED << "  Node not found or no next.\n" << RESET; return; }
        PassengerNode* del = t->next; t->next = del->next; delete del;
        cout << GREEN << "  Passenger after " << id << " removed.\n" << RESET;
    }

    void deleteBeforeID(int id) {
        if (!head || !head->next) { cout << RED << "  Not enough nodes.\n" << RESET; return; }
        if (head->next->passengerID == id) { deleteStart(); return; }
        PassengerNode* t = head;
        while (t->next->next && t->next->next->passengerID != id) t = t->next;
        if (!t->next->next) { cout << RED << "  ID not found.\n" << RESET; return; }
        PassengerNode* del = t->next; t->next = del->next; delete del;
        cout << GREEN << "  Passenger before " << id << " removed.\n" << RESET;
    }

    void display() {
        if (!head) { cout << RED << "  No passengers.\n" << RESET; return; }
        cout << BOLD << CYAN << "  ID    Name            CNIC           Seat\n" << RESET;
        printLine('-');
        PassengerNode* t = head;
        while (t) {
            cout << "  " << t->passengerID << "    " << t->name
                 << "     " << t->cnic << "   " << t->seatNo << endl;
            t = t->next;
        }
    }

    void menu() {
        int ch;
        do {
            printHeader("MODULE 2: PASSENGER LIST (Singly Linked List)");
            cout << "  1. Insert at End\n  2. Insert at Start\n"
                 << "  3. Insert After ID\n  4. Insert Before ID\n"
                 << "  5. Delete from Start\n  6. Delete from End\n"
                 << "  7. Delete After ID\n  8. Delete Before ID\n"
                 << "  9. Display\n  0. Back\n  Choice: ";
            cin >> ch;
            if (ch >= 1 && ch <= 4) {
                int id, seat, after;
                string name, cnic;
                cout << "  ID: "; cin >> id;
                cout << "  Name: "; cin >> name;
                cout << "  CNIC: "; cin >> cnic;
                cout << "  Seat No: "; cin >> seat;
                if (ch == 1) insertEnd(id, name, cnic, seat);
                else if (ch == 2) insertStart(id, name, cnic, seat);
                else if (ch == 3) { cout << "  After ID: "; cin >> after; insertAfterID(after, id, name, cnic, seat); }
                else if (ch == 4) { cout << "  Before ID: "; cin >> after; insertBeforeID(after, id, name, cnic, seat); }
            }
            else if (ch == 5) deleteStart();
            else if (ch == 6) deleteEnd();
            else if (ch == 7) { int id; cout << "  After ID: "; cin >> id; deleteAfterID(id); }
            else if (ch == 8) { int id; cout << "  Before ID: "; cin >> id; deleteBeforeID(id); }
            else if (ch == 9) display();
        } while (ch != 0);
    }
};


// MODULE 3: TRAIN ROUTE HISTORY (Doubly Linked List)
struct RouteNode {
    string station;
    int distanceKm;
    RouteNode* prev;
    RouteNode* next;
};

class RouteDoublyList {
    RouteNode* head;
    RouteNode* tail;
public:
    RouteDoublyList() : head(nullptr), tail(nullptr) {}

    void insertEnd(string station, int dist) {
        RouteNode* n = new RouteNode{station, dist, nullptr, nullptr};
        if (!tail) { head = tail = n; }
        else { n->prev = tail; tail->next = n; tail = n; }
        cout << GREEN << "  Station added.\n" << RESET;
    }

    void insertStart(string station, int dist) {
        RouteNode* n = new RouteNode{station, dist, nullptr, head};
        if (!head) { head = tail = n; }
        else { head->prev = n; head = n; }
        cout << GREEN << "  Station added at start.\n" << RESET;
    }

    void deleteStart() {
        if (!head) return;
        RouteNode* t = head;
        head = head->next;
        if (head) head->prev = nullptr; else tail = nullptr;
        delete t;
        cout << GREEN << "  First station removed.\n" << RESET;
    }

    void deleteEnd() {
        if (!tail) return;
        RouteNode* t = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr; else head = nullptr;
        delete t;
        cout << GREEN << "  Last station removed.\n" << RESET;
    }

    void displayForward() {
        RouteNode* t = head;
        cout << CYAN << "  Forward: ";
        while (t) { cout << t->station << "(" << t->distanceKm << "km)"; if (t->next) cout << " -> "; t = t->next; }
        cout << RESET << endl;
    }

    void displayBackward() {
        RouteNode* t = tail;
        cout << MAGENTA << "  Backward: ";
        while (t) { cout << t->station; if (t->prev) cout << " <- "; t = t->prev; }
        cout << RESET << endl;
    }

    void menu() {
        int ch;
        do {
            printHeader("MODULE 3: TRAIN ROUTE (Doubly Linked List)");
            cout << "  1. Add Station (End)\n  2. Add Station (Start)\n"
                 << "  3. Remove First Station\n  4. Remove Last Station\n"
                 << "  5. Display Forward\n  6. Display Backward\n  0. Back\n  Choice: ";
            cin >> ch;
            if (ch == 1 || ch == 2) {
                string s; int d;
                cout << "  Station name: "; cin >> s;
                cout << "  Distance (km): "; cin >> d;
                if (ch == 1) insertEnd(s, d);
                else insertStart(s, d);
            }
            else if (ch == 3) deleteStart();
            else if (ch == 4) deleteEnd();
            else if (ch == 5) displayForward();
            else if (ch == 6) displayBackward();
        } while (ch != 0);
    }
};

// MODULE 4: CIRCULAR TRAIN LOOP (Circular Linked List)
struct CircNode {
    string station;
    CircNode* next;
};

class CircularTrainLoop {
    CircNode* head;
    int count;
public:
    CircularTrainLoop() : head(nullptr), count(0) {}

    void insert(string station) {
        CircNode* n = new CircNode{station, nullptr};
        if (!head) { head = n; n->next = head; }
        else {
            CircNode* t = head;
            while (t->next != head) t = t->next;
            t->next = n; n->next = head;
        }
        count++;
        cout << GREEN << "  Station added to loop.\n" << RESET;
    }

    void display() {
        if (!head) { cout << RED << "  Empty loop.\n" << RESET; return; }
        CircNode* t = head;
        cout << CYAN << "  Loop: ";
        do { cout << t->station << " -> "; t = t->next; } while (t != head);
        cout << "(back to " << head->station << ")" << RESET << endl;
    }

    void simulateRound() {
        if (!head) return;
        CircNode* t = head;
        cout << YELLOW << "  Train running circular loop:\n  ";
        int steps = count * 2; // go around twice
        for (int i = 0; i < steps; i++) {
            cout << t->station;
            t = t->next;
            if (i < steps-1) cout << " -> ";
        }
        cout << RESET << endl;
    }

    void menu() {
        int ch;
        do {
            printHeader("MODULE 4: CIRCULAR LOOP (Circular Linked List)");
            cout << "  1. Add Station\n  2. Display Loop\n  3. Simulate Train Run\n  0. Back\n  Choice: ";
            cin >> ch;
            if (ch == 1) { string s; cout << "  Station: "; cin >> s; insert(s); }
            else if (ch == 2) display();
            else if (ch == 3) simulateRound();
        } while (ch != 0);
    }
};


// MODULE 5: BOOKING UNDO SYSTEM (Stack)

struct BookingRecord {
    int bookingID;
    string passengerName;
    int trainID;
    int seatNo;
};

// Dynamic Stack using Linked List
struct StackNode {
    BookingRecord data;
    StackNode* next;
};

class BookingStack {
    StackNode* top;
    int count;
public:
    BookingStack() : top(nullptr), count(0) {}

    bool isEmpty() { return top == nullptr; }

    void push(BookingRecord rec) {
        StackNode* n = new StackNode{rec, top};
        top = n; count++;
        cout << GREEN << "  Booking pushed to stack. Stack size: " << count << "\n" << RESET;
    }

    BookingRecord pop() {
        if (isEmpty()) { cout << RED << "  Stack underflow!\n" << RESET; return {-1,"",0,0}; }
        StackNode* t = top;
        BookingRecord rec = t->data;
        top = top->next;
        delete t; count--;
        return rec;
    }

    BookingRecord peek() {
        if (isEmpty()) { cout << RED << "  Stack empty!\n" << RESET; return {-1,"",0,0}; }
        return top->data;
    }

    void display() {
        if (isEmpty()) { cout << RED << "  Stack empty.\n" << RESET; return; }
        StackNode* t = top;
        cout << CYAN << "  [TOP]\n" << RESET;
        while (t) {
            cout << "  -> BookingID:" << t->data.bookingID
                 << " | " << t->data.passengerName
                 << " | Train:" << t->data.trainID
                 << " | Seat:" << t->data.seatNo << endl;
            t = t->next;
        }
        cout << CYAN << "  [BOTTOM]\n" << RESET;
    }

    // Infix to Postfix (Stack application)
    int precedence(char c) {
        if (c == '+' || c == '-') return 1;
        if (c == '*' || c == '/') return 2;
        if (c == '^') return 3;
        return 0;
    }

    string infixToPostfix(string expr) {
        string result = "";
        char stk[100]; int top2 = -1;
        for (char c : expr) {
            if (isalnum(c)) result += c;
            else if (c == '(') stk[++top2] = c;
            else if (c == ')') {
                while (top2 != -1 && stk[top2] != '(')
                    result += stk[top2--];
                top2--;
            }
            else {
                while (top2 != -1 && precedence(stk[top2]) >= precedence(c))
                    result += stk[top2--];
                stk[++top2] = c;
            }
        }
        while (top2 != -1) result += stk[top2--];
        return result;
    }

    void menu() {
        int ch;
        do {
            printHeader("MODULE 5: BOOKING UNDO (Stack)");
            cout << "  1. Make Booking (Push)\n  2. Undo Last Booking (Pop)\n"
                 << "  3. View Last Booking (Peek)\n  4. Display All Bookings\n"
                 << "  5. Infix to Postfix (Stack Demo)\n  0. Back\n  Choice: ";
            cin >> ch;
            if (ch == 1) {
                BookingRecord r;
                cout << "  Booking ID: "; cin >> r.bookingID;
                cout << "  Passenger Name: "; cin >> r.passengerName;
                cout << "  Train ID: "; cin >> r.trainID;
                cout << "  Seat No: "; cin >> r.seatNo;
                push(r);
            }
            else if (ch == 2) {
                BookingRecord r = pop();
                if (r.bookingID != -1)
                    cout << YELLOW << "  Undone: " << r.passengerName << " booking cancelled.\n" << RESET;
            }
            else if (ch == 3) {
                BookingRecord r = peek();
                if (r.bookingID != -1)
                    cout << CYAN << "  Last: " << r.passengerName << " Train:" << r.trainID << "\n" << RESET;
            }
            else if (ch == 4) display();
            else if (ch == 5) {
                string expr;
                cout << "  Enter infix expression (e.g. A+B*C): "; cin >> expr;
                cout << GREEN << "  Postfix: " << infixToPostfix(expr) << RESET << endl;
            }
        } while (ch != 0);
    }
};


// MODULE 6: TICKET QUEUE (Queue + Circular Queue + Priority Queue + Deque)

struct TicketRequest {
    int requestID;
    string passengerName;
    int priority; // 1=VIP, 2=Senior, 3=Normal
};

// Linear Queue (Dynamic)
struct QNode {
    TicketRequest data;
    QNode* next;
};

class TicketQueue {
    QNode* frontPtr;
    QNode* rearPtr;
    int size;
public:
    TicketQueue() : frontPtr(nullptr), rearPtr(nullptr), size(0) {}

    bool isEmpty() { return frontPtr == nullptr; }

    void enqueue(TicketRequest r) {
        QNode* n = new QNode{r, nullptr};
        if (!rearPtr) { frontPtr = rearPtr = n; }
        else { rearPtr->next = n; rearPtr = n; }
        size++;
        cout << GREEN << "  Ticket request added. Queue size: " << size << "\n" << RESET;
    }

    TicketRequest dequeue() {
        if (isEmpty()) { cout << RED << "  Queue empty!\n" << RESET; return {-1,"",0}; }
        QNode* t = frontPtr;
        TicketRequest r = t->data;
        frontPtr = frontPtr->next;
        if (!frontPtr) rearPtr = nullptr;
        delete t; size--;
        return r;
    }

    void display() {
        if (isEmpty()) { cout << RED << "  Queue empty.\n" << RESET; return; }
        QNode* t = frontPtr;
        cout << CYAN << "  [FRONT] ";
        while (t) {
            cout << "[" << t->data.requestID << ":" << t->data.passengerName
                 << "(P" << t->data.priority << ")] ";
            t = t->next;
        }
        cout << "[REAR]" << RESET << endl;
    }

    void menu() {
        int ch;
        do {
            printHeader("MODULE 6: TICKET QUEUE");
            cout << "  1. Add Ticket Request (Enqueue)\n  2. Process Request (Dequeue)\n"
                 << "  3. Display Queue\n  0. Back\n  Choice: ";
            cin >> ch;
            if (ch == 1) {
                TicketRequest r;
                cout << "  Request ID: "; cin >> r.requestID;
                cout << "  Passenger: "; cin >> r.passengerName;
                cout << "  Priority (1=VIP 2=Senior 3=Normal): "; cin >> r.priority;
                enqueue(r);
            }
            else if (ch == 2) {
                TicketRequest r = dequeue();
                if (r.requestID != -1)
                    cout << YELLOW << "  Processing: " << r.passengerName << "\n" << RESET;
            }
            else if (ch == 3) display();
        } while (ch != 0);
    }
};


// MODULE 7: TRAIN STATION BST (Binary Search Tree)
struct BSTNode {
    int stationCode;
    string stationName;
    BSTNode* left;
    BSTNode* right;
};

class StationBST {
    BSTNode* root;

    BSTNode* insert(BSTNode* node, int code, string name) {
        if (!node) return new BSTNode{code, name, nullptr, nullptr};
        if (code < node->stationCode) node->left = insert(node->left, code, name);
        else if (code > node->stationCode) node->right = insert(node->right, code, name);
        else cout << YELLOW << "  Station code already exists.\n" << RESET;
        return node;
    }

    BSTNode* search(BSTNode* node, int code) {
        if (!node || node->stationCode == code) return node;
        if (code < node->stationCode) return search(node->left, code);
        return search(node->right, code);
    }

    void inorder(BSTNode* node) {
        if (!node) return;
        inorder(node->left);
        cout << "  [" << node->stationCode << "] " << node->stationName << endl;
        inorder(node->right);
    }

    void preorder(BSTNode* node) {
        if (!node) return;
        cout << "  [" << node->stationCode << "] " << node->stationName << endl;
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(BSTNode* node) {
        if (!node) return;
        postorder(node->left);
        postorder(node->right);
        cout << "  [" << node->stationCode << "] " << node->stationName << endl;
    }

    BSTNode* findMin(BSTNode* node) {
        while (node->left) node = node->left;
        return node;
    }

    BSTNode* deleteNode(BSTNode* node, int code) {
        if (!node) return nullptr;
        if (code < node->stationCode) node->left = deleteNode(node->left, code);
        else if (code > node->stationCode) node->right = deleteNode(node->right, code);
        else {
            if (!node->left) { BSTNode* t = node->right; delete node; return t; }
            if (!node->right) { BSTNode* t = node->left; delete node; return t; }
            BSTNode* succ = findMin(node->right);
            node->stationCode = succ->stationCode;
            node->stationName = succ->stationName;
            node->right = deleteNode(node->right, succ->stationCode);
        }
        return node;
    }

public:
    StationBST() : root(nullptr) {}

    void menu() {
        int ch;
        do {
            printHeader("MODULE 7: STATION DATABASE (BST)");
            cout << "  1. Insert Station\n  2. Search Station\n  3. Inorder Traversal\n"
                 << "  4. Preorder Traversal\n  5. Postorder Traversal\n"
                 << "  6. Delete Station\n  0. Back\n  Choice: ";
            cin >> ch;
            if (ch == 1) {
                int code; string name;
                cout << "  Station Code: "; cin >> code;
                cout << "  Station Name: "; cin >> name;
                root = insert(root, code, name);
                cout << GREEN << "  Inserted.\n" << RESET;
            }
            else if (ch == 2) {
                int code; cout << "  Search Code: "; cin >> code;
                BSTNode* r = search(root, code);
                if (r) cout << GREEN << "  Found: [" << r->stationCode << "] " << r->stationName << "\n" << RESET;
                else cout << RED << "  Not found.\n" << RESET;
            }
            else if (ch == 3) { cout << CYAN << "  Inorder:\n" << RESET; inorder(root); }
            else if (ch == 4) { cout << CYAN << "  Preorder:\n" << RESET; preorder(root); }
            else if (ch == 5) { cout << CYAN << "  Postorder:\n" << RESET; postorder(root); }
            else if (ch == 6) {
                int code; cout << "  Delete Code: "; cin >> code;
                root = deleteNode(root, code);
                cout << GREEN << "  Deleted (if existed).\n" << RESET;
            }
        } while (ch != 0);
    }
};

// MODULE 8: ROUTE NETWORK GRAPH (Graph - BFS & DFS & Dijkstra)
#define MAX_CITIES 20

class RouteGraph {
    string cities[MAX_CITIES];
    int dist[MAX_CITIES][MAX_CITIES];
    int cityCount;

    int cityIndex(string name) {
        for (int i = 0; i < cityCount; i++)
            if (cities[i] == name) return i;
        return -1;
    }

public:
    RouteGraph() : cityCount(0) {
        for (int i = 0; i < MAX_CITIES; i++)
            for (int j = 0; j < MAX_CITIES; j++)
                dist[i][j] = (i == j) ? 0 : INT_MAX;
    }

    void addCity(string name) {
        if (cityIndex(name) != -1) { cout << YELLOW << "  Already exists.\n" << RESET; return; }
        if (cityCount >= MAX_CITIES) { cout << RED << "  City limit reached.\n" << RESET; return; }
        cities[cityCount++] = name;
        cout << GREEN << "  City added: " << name << "\n" << RESET;
    }

    void addRoute(string a, string b, int weight) {
        int i = cityIndex(a), j = cityIndex(b);
        if (i == -1 || j == -1) { cout << RED << "  City not found.\n" << RESET; return; }
        if (weight <= 0) { cout << RED << "  Distance must be a positive number.\n" << RESET; return; }
        dist[i][j] = dist[j][i] = weight;
        cout << GREEN << "  Route added: " << a << " <-> " << b << " (" << weight << "km)\n" << RESET;
    }

    void displayMatrix() {
        cout << CYAN << "\n  Adjacency Matrix:\n  ";
        for (int i = 0; i < cityCount; i++) cout << cities[i].substr(0,6) << "\t";
        cout << RESET << endl;
        for (int i = 0; i < cityCount; i++) {
            cout << "  " << cities[i].substr(0,6) << "\t";
            for (int j = 0; j < cityCount; j++) {
                if (dist[i][j] == INT_MAX) cout << "INF\t";
                else cout << dist[i][j] << "\t";
            }
            cout << endl;
        }
    }

    void bfs(string start) {
        int s = cityIndex(start);
        if (s == -1) { cout << RED << "  City not found.\n" << RESET; return; }
        bool visited[MAX_CITIES] = {};
        int queue[MAX_CITIES], front = 0, rear = 0;
        queue[rear++] = s; visited[s] = true;
        cout << CYAN << "  BFS from " << start << ": " << RESET;
        while (front < rear) {
            int v = queue[front++];
            cout << cities[v] << " ";
            for (int i = 0; i < cityCount; i++)
                if (!visited[i] && dist[v][i] != INT_MAX && dist[v][i] != 0) {
                    visited[i] = true; queue[rear++] = i;
                }
        }
        cout << endl;
    }

    void dfsHelper(int v, bool visited[]) {
        visited[v] = true;
        cout << cities[v] << " ";
        for (int i = 0; i < cityCount; i++)
            if (!visited[i] && dist[v][i] != INT_MAX && dist[v][i] != 0)
                dfsHelper(i, visited);
    }

    void dfs(string start) {
        int s = cityIndex(start);
        if (s == -1) { cout << RED << "  City not found.\n" << RESET; return; }
        bool visited[MAX_CITIES] = {};
        cout << CYAN << "  DFS from " << start << ": " << RESET;
        dfsHelper(s, visited);
        cout << endl;
    }

    void dijkstra(string start) {
        int s = cityIndex(start);
        if (s == -1) { cout << RED << "  City not found.\n" << RESET; return; }
        int d[MAX_CITIES]; bool visited[MAX_CITIES] = {};
        for (int i = 0; i < cityCount; i++) d[i] = INT_MAX;
        d[s] = 0;
        for (int iter = 0; iter < cityCount; iter++) {
            int u = -1;
            for (int i = 0; i < cityCount; i++)
                if (!visited[i] && (u == -1 || d[i] < d[u])) u = i;
            if (u == -1 || d[u] == INT_MAX) break;
            visited[u] = true;
            for (int v = 0; v < cityCount; v++)
                if (!visited[v] && dist[u][v] != INT_MAX &&
                    d[u] <= INT_MAX - dist[u][v] && d[u] + dist[u][v] < d[v])
                    d[v] = d[u] + dist[u][v];
        }
        cout << CYAN << "\n  Shortest paths from " << start << ":\n" << RESET;
        for (int i = 0; i < cityCount; i++) {
            cout << "  " << start << " -> " << cities[i] << ": ";
            if (d[i] == INT_MAX) cout << "Unreachable";
            else cout << d[i] << " km";
            cout << endl;
        }
    }

    void menu() {
        int ch;
        do {
            printHeader("MODULE 8: ROUTE NETWORK (Graph)");
            cout << "  1. Add City\n  2. Add Route (Edge)\n  3. Display Matrix\n"
                 << "  4. BFS Traversal\n  5. DFS Traversal\n"
                 << "  6. Dijkstra's Shortest Path\n"
                 << "  0. Back\n  Choice: ";
            cin >> ch;
            if (ch == 1) { string c; cout << "  City: "; cin >> c; addCity(c); }
            else if (ch == 2) {
                string a, b; int w;
                cout << "  City A: "; cin >> a;
                cout << "  City B: "; cin >> b;
                cout << "  Distance (km): "; cin >> w;
                addRoute(a, b, w);
            }
            else if (ch == 3) displayMatrix();
            else if (ch == 4) { string s; cout << "  Start city: "; cin >> s; bfs(s); }
            else if (ch == 5) { string s; cout << "  Start city: "; cin >> s; dfs(s); }
            else if (ch == 6) { string s; cout << "  Source city: "; cin >> s; dijkstra(s); }
        } while (ch != 0);
    }
};




// MAIN MENU
void mainMenu() {
    ScheduleArray scheduleModule;
    PassengerList passengerModule;
    RouteDoublyList routeModule;
    CircularTrainLoop circularModule;
    BookingStack stackModule;
    TicketQueue queueModule;
    StationBST bstModule;
    RouteGraph graphModule;

    int ch;
    do {
        cout << "\n\033[2J\033[H"; // clear screen
        cout << BOLD << GREEN;
        printLine('=');
        cout << "       PAKISTAN RAILWAYS - TRAIN MANAGEMENT SYSTEM\n";
        printLine('=');
        cout << RESET;
        cout << CYAN << "\n  MAIN MENU:\n" << RESET;
        cout << "  1.  Train Schedule Manager   \n";
        cout << "  2.  Passenger List Manager    \n";
        cout << "  3.  Train Route Manager       \n";
        cout << "  4.  Circular Loop Simulation    \n";
        cout << "  5.  Booking Undo System      \n";
        cout << "  6.  Ticket Queue System      \n";
        cout << "  7.  Station Database          \n";
        cout << "  8.  Route Network            \n";
        cout << "  0.  Exit\n";
        printLine('-');
        cout << "  Your choice: ";
        cin >> ch;

        switch(ch) {
            case 1: scheduleModule.menu(); break;
            case 2: passengerModule.menu(); break;
            case 3: routeModule.menu(); break;
            case 4: circularModule.menu(); break;
            case 5: stackModule.menu(); break;
            case 6: queueModule.menu(); break;
            case 7: bstModule.menu(); break;
            case 8: graphModule.menu(); break;
            case 0:
                cout << GREEN << "\n  Thank you for using Pakistan Railways TMS!\n" << RESET;
                break;
            default:
                cout << RED << "  Invalid choice!\n" << RESET;
        }
    } while (ch != 0);
}

int main() {
    mainMenu();
    return 0;
}
