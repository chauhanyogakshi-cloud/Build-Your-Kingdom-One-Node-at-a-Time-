
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// =====================================
// STRUCTURES
// =====================================

struct Citizen {
    string name;
    int age;
    string role;
};

struct Node {
    Citizen data;
    Node* next;
};

struct HistoryNode {
    string Event;
    HistoryNode* prev;
    HistoryNode* next;
};
HistoryNode* historyHead = NULL;

struct DutyNode {
    string Name;
    DutyNode* next;
};
DutyNode* dutyHead = NULL;


// =====================================
// GLOBAL VARIABLES
// =====================================

vector<int> resources;
vector<string> resourceNames;
vector<Citizen> citizen;

Node* head = NULL;
bool listCreated = false;


// =====================================
// SINGLY LINKED LIST FUNCTIONS
// =====================================

void insertCitizen(Node*& head) {
    Citizen c;
    int pos;

    cout << "Enter insertion position : ";
    cin >> pos;

    if (pos < 1) {
        cout << "Invalid";
        return;
    }

    cout << "Enter name :" << endl;
    getline(cin >> ws, c.name);

    cout << "Enter age :" << endl;
    cin >> c.age;

    cout << "Enter role :" << endl;
    getline(cin >> ws, c.role);

    Node* newNode = new Node;
    newNode->data = c;

    if (pos == 1) {
        newNode->next = head;
        head = newNode;
        return;
    }
    else {
        Node* temp = head;

        for (int i = 1; i < pos - 1 && temp != NULL; i++) {
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "Invalid" << endl;
            return;
        }

        newNode->next = temp->next;
        temp->next = newNode;
    }
}

void deleteCitizen(Node*& head) {
    int pos;

    cout << "Enter deletion position : ";
    cin >> pos;

    if (head == NULL) return;

    if (pos < 1) {
        cout << "Invalid";
        return;
    }

    if (pos == 1) {
        Node* temp = head;
        head = head->next;
        delete temp;
        cout << "Citizen deleted successfully!\n";
        return;
    }
    else {
        Node* temp = head;

        for (int i = 1; i < pos - 1 && temp != NULL; i++) {
            temp = temp->next;
        }

        if (temp == NULL || temp->next == NULL) return;

        else {
            Node* del = temp->next;
            temp->next = del->next;
            delete del;
            cout << "Citizen deleted successfully!\n";
        }
    }
}

void displayLinkedList(Node* head) {
    if (head == NULL) {
        cout << "Citizen linked list is empty!\n";
        return;
    }

    Node* temp2 = head;

    cout << "\n========== CITIZEN LINKED LIST ==========\n";

    while (temp2 != NULL) {
        cout << "\nName: " << temp2->data.name << endl;
        cout << "Age: " << temp2->data.age << endl;
        cout << "Role: " << temp2->data.role << endl;

        temp2 = temp2->next;
    }
}


// =====================================
// DOUBLY LINKED LIST FUNCTIONS
// =====================================

void addHistory() {
    HistoryNode* newNode = new HistoryNode;

    cout << "Enter event name : ";
    cin >> newNode->Event;

    newNode->prev = NULL;
    newNode->next = NULL;

    if (historyHead == NULL) {
        historyHead = newNode;
    }
    else {
        HistoryNode* temp = historyHead;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newNode;
        newNode->prev = temp;
    }

    cout << "Event added successfully!" << endl;
}

void displayForward() {
    if (historyHead == NULL) return;

    HistoryNode* temp = historyHead;

    cout << "Royal History (Forward):" << endl;

    while (temp != NULL) {
        cout << temp->Event << " ";
        temp = temp->next;
    }
}

void displayBackward() {
    if (historyHead == NULL) return;

    HistoryNode* temp = historyHead;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    cout << "\nRoyal History (Backward):\n";

    while (temp->next != NULL) {
        cout << temp->Event << " ";
        temp = temp->prev;
    }
}


// =====================================
// CIRCULAR LINKED LIST FUNCTIONS
// =====================================

void addDuty() {
    DutyNode* newNode = new DutyNode;

    cout << "Enter duty Name : ";
    cin >> newNode->Name;

    if (dutyHead == NULL) {
        dutyHead = newNode;
        newNode->next = dutyHead;
        cout << "Duty added successfully!\n";
        return;
    }

    DutyNode* temp = dutyHead;

    while (temp->next != dutyHead) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->next = dutyHead;

    cout << "Duty added successfully!\n";
}

void displayDuties() {
    if (dutyHead == NULL) return;

    DutyNode* temp = dutyHead;

    cout << "Duties : " << endl;

    do {
        cout << temp->Name << " ";
        temp = temp->next;
    }
    while (temp != dutyHead);
}


// =====================================
// TASK 1 - RESOURCE MANAGEMENT
// =====================================

void resourceManagement() {

    cout << "========== INITIAL KINGDOM RESOURCES ==========\n";

    for (int i = 0; i < resources.size(); i++) {
        cout << resourceNames[i] << " : "
             << resources[i] << endl;
    }

    string newResource;
    int newQuantity;

    cout << "\nEnter new resource name: ";
    getline(cin >> ws, newResource);

    cout << "Enter its quantity: ";
    cin >> newQuantity;

    resourceNames.push_back(newResource);
    resources.push_back(newQuantity);

    cout << "\nResources after addition:\n";

    for (int i = 0; i < resources.size(); i++) {
        cout << resourceNames[i] << " : "
             << resources[i] << endl;
    }

    int removeIndex;

    cout << "\nEnter position of resource to delete: ";
    cin >> removeIndex;

    if (removeIndex >= 1 && removeIndex <= resources.size()) {

        resourceNames.erase(resourceNames.begin() + removeIndex - 1);
        resources.erase(resources.begin() + removeIndex - 1);

        cout << "Resource deleted successfully!\n";
    }
    else {
        cout << "Invalid position!\n";
    }
}


// =====================================
// TASK 2 - RESOURCE SEARCH
// =====================================

void searchResource() {

    string searchResource;

    cout << "\nEnter resource name to search: ";
    getline(cin >> ws, searchResource);

    bool found = false;

    for (int i = 0; i < resourceNames.size(); i++) {

        if (resourceNames[i] == searchResource) {

            cout << "Resource found!\n";
            cout << "Quantity: " << resources[i] << endl;

            found = true;
            break;
        }
    }

    if (found == false) {
        cout << "Resource not found!\n";
    }
}


// =====================================
// TASK 2 - CITIZEN REGISTRATION
// =====================================

void citizenRegistration() {

    Citizen c;

    cout << "\n========== CITIZEN REGISTRATION ==========\n";

    for (int i = 0; i < 3; i++) {

        cout << "\nEnter citizen " << i + 1 << " details:\n";

        cout << "Name: ";
        getline(cin >> ws, c.name);

        cout << "Age: ";
        cin >> c.age;

        cout << "Role: ";
        getline(cin >> ws, c.role);

        citizen.push_back(c);
    }
}


// =====================================
// DISPLAY REGISTERED CITIZENS
// =====================================

void displayCitizens() {

    cout << "\n========== REGISTERED CITIZENS ==========\n";

    for (int i = 0; i < citizen.size(); i++) {

        cout << "\nName: " << citizen[i].name << endl;
        cout << "Age: " << citizen[i].age << endl;
        cout << "Role: " << citizen[i].role << endl;
    }
}


// =====================================
// CITIZEN SEARCH
// =====================================

void searchCitizen() {

    string searchName;

    cout << "\nEnter citizen name to search: ";
    getline(cin >> ws, searchName);

    bool found = false;

    for (int i = 0; i < citizen.size(); i++) {

        if (citizen[i].name == searchName) {

            cout << "\nCitizen found!\n";

            cout << "Name: " << citizen[i].name << endl;
            cout << "Age: " << citizen[i].age << endl;
            cout << "Role: " << citizen[i].role << endl;

            found = true;
            break;
        }
    }

    if (found == false) {
        cout << "Citizen not found!\n";
    }
}


// =====================================
// TASK 3 - LINKED LIST CREATION
// =====================================

void createLinkedList() {

    if (listCreated == true) return;

    for (int i = 0; i < citizen.size(); i++) {

        Node* newNode = new Node;

        newNode->data = citizen[i];
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
        }
        else {
            Node* temp = head;

            while (temp->next != NULL) {
                temp = temp->next;
            }

            temp->next = newNode;
        }
    }

    listCreated = true;
}


// =====================================
// TASK 3 - LINKED LIST MENU
// =====================================

void linkedListMenu() {

    int choice;

    createLinkedList();

    do {
        cout << "\n========== CITIZEN LINKED LIST ==========\n";
        cout << "1. Display Linked List\n";
        cout << "2. Insert Citizen\n";
        cout << "3. Delete Citizen\n";
        cout << "0. Back to Main Menu\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                displayLinkedList(head);
                break;

            case 2:
                insertCitizen(head);
                break;

            case 3:
                deleteCitizen(head);
                break;

            case 0:
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}


// =====================================
// ROYAL HISTORY MENU
// =====================================

void historyMenu() {

    int choice;

    do {
        cout << "\n========== ROYAL HISTORY ==========\n";
        cout << "1. Add History Event\n";
        cout << "2. Display Forward\n";
        cout << "3. Display Backward\n";
        cout << "0. Back to Main Menu\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                addHistory();
                break;

            case 2:
                displayForward();
                break;

            case 3:
                displayBackward();
                break;

            case 0:
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}


// =====================================
// ROTATING DUTIES MENU
// =====================================

void dutyMenu() {

    int choice;

    do {
        cout << "\n========== ROTATING DUTIES ==========\n";
        cout << "1. Add Duty\n";
        cout << "2. Display Duties\n";
        cout << "0. Back to Main Menu\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                addDuty();
                break;

            case 2:
                displayDuties();
                break;

            case 0:
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}


// =====================================
// MAIN FUNCTION
// =====================================

int main() {

    resources.push_back(500);
    resources.push_back(200);
    resources.push_back(100);
    resources.push_back(50);

    resourceNames.push_back("Gold");
    resourceNames.push_back("Food");
    resourceNames.push_back("Wood");
    resourceNames.push_back("Stone");

    int choice;

    do {
        cout << "\n====================================\n";
        cout << "       KINGDOM MANAGEMENT SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Resource Management\n";
        cout << "2. Resource Search\n";
        cout << "3. Citizen Registration\n";
        cout << "4. Display Registered Citizens\n";
        cout << "5. Citizen Search\n";
        cout << "6. Citizen Linked List\n";
        cout << "7. Royal History\n";
        cout << "8. Rotating Duties\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                resourceManagement();
                break;

            case 2:
                searchResource();
                break;

            case 3:
                citizenRegistration();
                break;

            case 4:
                displayCitizens();
                break;

            case 5:
                searchCitizen();
                break;

            case 6:
                linkedListMenu();
                break;

            case 7:
                historyMenu();
                break;

            case 8:
                dutyMenu();
                break;

            case 0:
                cout << "Exiting Kingdom Management System...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
