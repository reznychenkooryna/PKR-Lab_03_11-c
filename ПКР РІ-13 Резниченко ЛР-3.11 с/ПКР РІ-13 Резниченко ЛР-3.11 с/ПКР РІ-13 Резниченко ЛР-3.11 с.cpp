#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// Структура для зберігання даних про абонента
struct Abonent {
    string phoneNumber;
    string fullName;
};

// Вузол динамічного однозв'язного списку
struct Node {
    Abonent data;
    Node* next;
};

// --- Підпрограми для роботи зі списком ---

// Створення нового вузла в динамічній пам'яті
Node* createNode(string phone, string name) {
    Node* newNode = new Node; // Виділення пам'яті в "купі"
    newNode->data.phoneNumber = phone;
    newNode->data.fullName = name;
    newNode->next = nullptr;
    return newNode;
}

// Додавання абонента в кінець списку (передача вказівника за посиланням)
void addAbonent(Node*& head, string phone, string name) {
    Node* newNode = createNode(phone, name);
    if (head == nullptr) {
        head = newNode;
    }
    else {
        Node* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

// Пошук абонента за номером телефону
Node* findByPhone(Node* head, string phone) {
    Node* temp = head;
    while (temp != nullptr) {
        if (temp->data.phoneNumber == phone) return temp;
        temp = temp->next;
    }
    return nullptr;
}

// Видалення вузла за номером телефону
bool removeAbonent(Node*& head, string phone) {
    if (head == nullptr) return false;

    if (head->data.phoneNumber == phone) {
        Node* toDelete = head;
        head = head->next;
        delete toDelete; // Звільнення пам'яті
        return true;
    }

    Node* temp = head;
    while (temp->next != nullptr && temp->next->data.phoneNumber != phone) {
        temp = temp->next;
    }

    if (temp->next != nullptr) {
        Node* toDelete = temp->next;
        temp->next = temp->next->next;
        delete toDelete;
        return true;
    }
    return false;
}

// Виведення списку на екран
void displayAll(Node* head) {
    if (head == nullptr) {
        cout << "\n[!] The database is empty." << endl;
        return;
    }
    cout << "\n--- SUBSCRIBER CARD INDEX ---" << endl;
    cout << left << setw(15) << "Phone Number" << " | " << "Owner Name" << endl;
    cout << "------------------------------------------" << endl;
    Node* temp = head;
    while (temp != nullptr) {
        cout << left << setw(15) << temp->data.phoneNumber << " | " << temp->data.fullName << endl;
        temp = temp->next;
    }
}

// --- Робота з файлами (I/O) ---

// Збереження списку у текстовий файл
void saveToFile(Node* head, string filename) {
    ofstream outFile(filename);
    if (!outFile) {
        cout << "Error opening file for writing!" << endl;
        return;
    }
    Node* temp = head;
    while (temp != nullptr) {
        outFile << temp->data.phoneNumber << endl;
        outFile << temp->data.fullName << endl;
        temp = temp->next;
    }
    outFile.close();
    cout << "Data successfully saved to: " << filename << endl;
}

// Завантаження даних з файлу у список
void loadFromFile(Node*& head, string filename) {
    ifstream inFile(filename);
    if (!inFile) {
        cout << "File not found or access denied." << endl;
        return;
    }

    // Очищення поточного списку перед завантаженням нових даних
    while (head != nullptr) {
        Node* toDelete = head;
        head = head->next;
        delete toDelete;
    }

    string phone, name;
    while (getline(inFile, phone) && getline(inFile, name)) {
        addAbonent(head, phone, name);
    }
    inFile.close();
    cout << "Data successfully loaded from file." << endl;
}

// --- Обчислення вартості розмови ---

void calculatePayment(Node* head) {
    string phone;
    double minutes, tariff = 4.25; // Умовний тариф за хвилину
    cout << "Enter phone number: "; cin >> phone;

    Node* target = findByPhone(head, phone);
    if (target) {
        cout << "Enter call duration (minutes): ";
        // Валідація вводу числа
        while (!(cin >> minutes) || minutes < 0) {
            cout << "Invalid input! Enter a positive number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        double total = minutes * tariff;
        cout << "\n--- PAYMENT INVOICE ---" << endl;
        cout << "Subscriber: " << target->data.fullName << endl;
        cout << "Phone:      " << target->data.phoneNumber << endl;
        cout << "Total Due:  " << fixed << setprecision(2) << total << " UAH" << endl;
    }
    else {
        cout << "[!] Subscriber not found." << endl;
    }
}

// --- Інтерфейс користувача ---

void showMenu() {
    cout << "\n========== MAIN MENU ==========" << endl;
    cout << "1. Add new subscriber" << endl;
    cout << "2. Delete subscriber" << endl;
    cout << "3. View all records" << endl;
    cout << "4. Calculate call payment" << endl;
    cout << "5. Save to file" << endl;
    cout << "6. Load from file" << endl;
    cout << "0. Exit" << endl;
    cout << "Select an option: ";
}

int main() {
    Node* head = nullptr; // Голова списку
    int choice;
    string filename;

    do {
        showMenu();
        // Перевірка на коректність вибору пункту меню
        if (!(cin >> choice)) {
            cout << "Invalid choice! Please enter a number (0-6)." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
        case 1: {
            string p, n;
            cout << "Enter phone number: "; cin >> p;
            cin.ignore(); // Очищення буфера перед getline
            cout << "Enter full name: "; getline(cin, n);
            addAbonent(head, p, n);
            break;
        }
        case 2: {
            string p;
            cout << "Enter number to delete: "; cin >> p;
            if (removeAbonent(head, p)) cout << "Successfully deleted." << endl;
            else cout << "Subscriber not found." << endl;
            break;
        }
        case 3:
            displayAll(head);
            break;
        case 4:
            calculatePayment(head);
            break;
        case 5:
            cout << "Enter filename to save (e.g., data.txt): "; cin >> filename;
            saveToFile(head, filename);
            break;
        case 6:
            cout << "Enter filename to load: "; cin >> filename;
            loadFromFile(head, filename);
            break;
        case 0:
            cout << "Exiting program..." << endl;
            break;
        default:
            cout << "Wrong option! Try again." << endl;
        }
    } while (choice != 0);

    // Очищення пам'яті (Heap) перед виходом з програми
    while (head != nullptr) {
        Node* toDelete = head;
        head = head->next;
        delete toDelete;
    }

    return 0;
}