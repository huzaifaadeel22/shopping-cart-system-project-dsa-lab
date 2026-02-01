// shopping_cart_system.cpp

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// ----------------- Product Node (Doubly Linked List) ------------------
struct Product {
    int id;
    string name;
    float price;
    Product* next;
    Product* prev;
};

Product* head = nullptr; // Shopping cart head

// ----------------- Stack Node for Undo ------------------
struct StackNode {
    Product data;
    StackNode* next;
};

StackNode* undoTop = nullptr;

// ----------------- Queue Node for Customers ------------------
struct Customer {
    string name;
    Customer* next;
};

Customer* front = nullptr;
Customer* rear = nullptr;

// ----------------- File Handling ------------------
void saveCartToFile() {
    ofstream file("cart.txt");
    Product* temp = head;
    while (temp) {
        file << temp->id << "," << temp->name << "," << temp->price << endl;
        temp = temp->next;
    }
    file.close();
}

void loadCartFromFile() {
    ifstream file("cart.txt");
    int id;
    float price;
    string name;
    char comma;
    while (file >> id >> comma && getline(file, name, ',') && file >> price) {
        Product* newProduct = new Product{id, name, price, nullptr, nullptr};
        if (!head) head = newProduct;
        else {
            Product* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newProduct;
            newProduct->prev = temp;
        }
    }
    file.close();
}

// ----------------- Shopping Cart Operations ------------------
void addProduct(int id, string name, float price) {
    Product* newProduct = new Product{id, name, price, nullptr, nullptr};
    if (!head) head = newProduct;
    else {
        Product* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = newProduct;
        newProduct->prev = temp;
    }
    cout << "Product added.\n";
}

void displayCart() {
    if (!head) { cout << "Cart is empty.\n"; return; }
    Product* temp = head;
    cout << "\n-- Shopping Cart --\n";
    while (temp) {
        cout << "ID: " << temp->id << ", Name: " << temp->name << ", Price: " << temp->price << endl;
        temp = temp->next;
    }
}

void pushUndo(Product* product) {
    StackNode* newNode = new StackNode;
    newNode->data = *product;
    newNode->next = undoTop;
    undoTop = newNode;
}

void deleteProduct(int id) {
    if (!head) return;
    Product* temp = head;
    while (temp && temp->id != id) temp = temp->next;
    if (!temp) { cout << "Product not found.\n"; return; }
    pushUndo(temp);
    if (temp->prev) temp->prev->next = temp->next;
    else head = temp->next;
    if (temp->next) temp->next->prev = temp->prev;
    delete temp;
    cout << "Product deleted and saved for undo.\n";
}

void undoDelete() {
    if (!undoTop) { cout << "Nothing to undo.\n"; return; }
    Product prod = undoTop->data;
    addProduct(prod.id, prod.name, prod.price);
    StackNode* temp = undoTop;
    undoTop = undoTop->next;
    delete temp;
    cout << "Undo successful.\n";
}

void sortCartByPrice() {
    if (!head || !head->next) return;
    bool swapped;
    do {
        swapped = false;
        Product* temp = head;
        while (temp->next) {
            if (temp->price > temp->next->price) {
                swap(temp->id, temp->next->id);
                swap(temp->name, temp->next->name);
                swap(temp->price, temp->next->price);
                swapped = true;
            }
            temp = temp->next;
        }
    } while (swapped);
    cout << "Cart sorted by price.\n";
}

// ----------------- Customer Queue ------------------
void addCustomer(string name) {
    Customer* newCust = new Customer{name, nullptr};
    if (!front) front = rear = newCust;
    else {
        rear->next = newCust;
        rear = newCust;
    }
    cout << "Customer added to checkout queue.\n";
}

void displayCustomerQueue() {
    if (!front) { cout << "No customers in queue.\n"; return; }
    cout << "\n-- Customer Queue --\n";
    Customer* temp = front;
    while (temp) {
        cout << temp->name << endl;
        temp = temp->next;
    }
}

// ----------------- Main Menu ------------------
int main() {
    loadCartFromFile();
    int choice;
    do {
        cout << "\n===== Shopping Cart Menu =====\n";
        cout << "1. Add Product\n2. Delete Product\n3. Undo Delete\n4. Display Cart\n5. Sort by Price\n6. Add Customer\n7. Display Customer Queue\n8. Save & Exit\nChoice: ";
        cin >> choice;
        if (cin.fail()) break;

        int id;
        string name;
        float price;

        switch (choice) {
            case 1:
                cout << "Enter ID: "; cin >> id;
                cout << "Enter Name: "; cin.ignore(); getline(cin, name);
                cout << "Enter Price: "; cin >> price;
                addProduct(id, name, price);
                break;
            case 2:
                cout << "Enter Product ID to delete: "; cin >> id;
                deleteProduct(id);
                break;
            case 3:
                undoDelete();
                break;
            case 4:
                displayCart();
                break;
            case 5:
                sortCartByPrice();
                break;
            case 6:
                cout << "Enter Customer Name: "; cin.ignore(); getline(cin, name);
                addCustomer(name);
                break;
            case 7:
                displayCustomerQueue();
                break;
            case 8:
                saveCartToFile();
                cout << "Exiting and saving data.\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 8);
    return 0;
}
