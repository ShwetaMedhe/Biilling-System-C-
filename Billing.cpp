#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Class for an Item
class Item {
public:
    string itemID;
    string itemName;
    double price;
    int stockQuantity;

    // Constructor to initialize an item
    Item(string id = "0", string name = "N/A", double pr = 0.0, int stock = 0) {
        if (pr < 0 || stock < 0) {
            throw "Error: Price and stock quantity cannot be negative.";
        }
        itemID = id;
        itemName = name;
        price = pr;
        stockQuantity = stock;
    }
};

// Class for a Bill
class Bill {
public:
    string billID;
    string customerName;
    Item purchasedItems[10]; // Fixed-size array for simplicity
    int itemCount;
    double totalAmount;

    // Constructor to initialize a bill
    Bill(string id, string name) {
        billID = id;
        customerName = name;
        itemCount = 0;
        totalAmount = 0.0;
    }

    // Overload + to add an item to the bill
    void operator+(Item& item) {
        if (itemCount >= 10) {
            throw "Error: Bill has reached its maximum item capacity.";
        }
        if (item.stockQuantity <= 0) {
            throw "Error: Attempt to purchase more than available stock.";
        }
        item.stockQuantity--;
        purchasedItems[itemCount] = item;
        itemCount++;
        totalAmount += item.price;
    }

    // Overload << to display the bill details
    friend ostream& operator<<(ostream& os, const Bill& bill);
};

ostream& operator<<(ostream& os, const Bill& bill) {
    if (bill.itemCount == 0) {
        throw "Error: Empty bill cannot be generated.";
    }

    os << "------------------------------------------" << endl;
    os << "Bill ID: " << bill.billID << endl;
    os << "Customer: " << bill.customerName << endl;
    os << "------------------------------------------" << endl;
    os << "Item ID | Item Name | Price" << endl;
    os << "------------------------------------------" << endl;

    for (int i = 0; i < bill.itemCount; i++) {
        os << bill.purchasedItems[i].itemID << " | "
           << bill.purchasedItems[i].itemName << " | $"
           << bill.purchasedItems[i].price << endl;
    }

    os << "------------------------------------------" << endl;
    os << "Total Amount: $" << bill.totalAmount << endl;
    os << "------------------------------------------" << endl;
    return os;
}

// Function to save a bill to a file
void saveBill(const Bill& bill) {
    ofstream outFile("bills.txt", ios::app);
    if (!outFile.is_open()) {
        cout << "Error opening file for writing." << endl;
        return;
    }

    outFile << "Bill ID: " << bill.billID << endl;
    outFile << "Customer Name: " << bill.customerName << endl;
    outFile << "Purchased Items:" << endl;
    for (int i = 0; i < bill.itemCount; i++) {
        outFile << "  - " << bill.purchasedItems[i].itemName << " (ID: "
                << bill.purchasedItems[i].itemID << ", Price: $"
                << bill.purchasedItems[i].price << ")" << endl;
    }
    outFile << "Total Amount: $" << bill.totalAmount << endl;
    outFile << "---" << endl; // Separator
    outFile.close();
    cout << "Bill saved to bills.txt" << endl;
}

// Function to load and display previous bills
void loadBills() {
    ifstream inFile("bills.txt");
    if (!inFile.is_open()) {
        cout << "No previous bills found." << endl;
        return;
    }

    cout << "--- Previous Bills ---" << endl;
    string line;
    while (getline(inFile, line)) {
        cout << line << endl;
    }
    cout << "----------------------" << endl;
    inFile.close();
}

int main() {
    loadBills();

    // A few sample items
    Item laptop("L001", "Laptop", 1200.0, 5);
    Item keyboard("K002", "Keyboard", 75.0, 10);
    Item mouse("M003", "Mouse", 25.0, 20);

    try {
        // Create a new bill
        Bill customerBill("B001", "Jane Smith");

        // Add items to the bill
        customerBill + laptop;
        customerBill + keyboard;

        // Attempt to add an item that is out of stock (for demonstration)
        // Item outOfStock("S001", "Sold Out Item", 10.0, 0);
        // customerBill + outOfStock;

        // Display the bill
        cout << customerBill;

        // Save the bill
        saveBill(customerBill);

    } catch (const char* msg) {
        cerr << msg << endl;
    }

    return 0;
}
