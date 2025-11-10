#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>
#include <limits> // For numeric_limits

using namespace std;

// Constants
const string ORDER_FILE = "orders.txt";

// --- ORDER STRUCT (Required fields) ---
struct Order {
    string id;         // Order ID (string or int, using string as per starter code)
    string name;       // Customer Name
    string item;       // Menu Item
    int quantity;      // Quantity
    float price;       // Price per item
    string status;     // "Pending" or "Served"

    // Helper method to calculate total
    float getTotal() const {
        return quantity * price;
    }
};

// --- FUNCTION DECLARATIONS ---
void loadOrders(vector<Order>& orders);
void saveOrders(const vector<Order>& orders);
void placeOrder(vector<Order>& orders);
void displayOrders(const vector<Order>& orders);
void markServed(vector<Order>& orders);
void salesSummary(const vector<Order>& orders);

// --- MAIN FUNCTION (Provided structure) ---
int main() {
    vector<Order> orders;
    loadOrders(orders);
    int choice;

    do {
        cout << "\n****** Welcome to Restaurant Order Manager ******\n";
        cout << "1. Place New Order\n2. Display All Orders\n3. Mark Order as Served\n4. View Sales Summary\n5. Exit\n\x1B[33m\u2192\x1B[0m ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
        }

        switch (choice) {
        case 1: placeOrder(orders); break;
        case 2: displayOrders(orders); break;
        case 3: markServed(orders); break;
        case 4: salesSummary(orders); break;
        case 5:
            saveOrders(orders);
            cout << "Orders saved to orders.txt. Have a great day!" << endl;
            break;
        default: cout << "Invalid option. Try again.\n";
        }
    } while (choice != 5);

    return 0;
}

// --- FUNCTION DEFINITIONS ---

void loadOrders(vector<Order>& orders) {
    ifstream file(ORDER_FILE);
    string line;

    // Clear the vector before loading
    orders.clear();

    // Skip header line "ID, Name, Item, Qty, Price, Total, Status"
    if (file.is_open() && getline(file, line)) {}

    while (getline(file, line)) {
        stringstream ss(line);
        string segment;
        Order newOrder;
        int segment_index = 0;

        while (getline(ss, segment, ',')) {
            try {
                switch (segment_index) {
                case 0: newOrder.id = segment; break; // ID
                case 1: newOrder.name = segment; break; // Name
                case 2: newOrder.item = segment; break; // Item
                case 3: newOrder.quantity = stoi(segment); break; // Qty
                case 4: newOrder.price = stof(segment); break; // Price
                // case 5: Total (skip, it's calculated)
                case 6: newOrder.status = segment; break; // Status
                }
            }
            catch (const std::exception& e) {
                // Skip line if data is malformed
                break;
            }
            segment_index++;
        }
        // Only add if all required fields were read
        if (segment_index >= 7) {
            orders.push_back(newOrder);
        }
    }
    file.close();
}

void saveOrders(const vector<Order>& orders) {
    // Overwrite the file
    ofstream file(ORDER_FILE);

    if (file.is_open()) {
        // Write CSV header
        file << "ID,Name,Item,Qty,Price,Total,Status" << endl;

        // Write data for each order
        for (const auto& order : orders) {
            file << order.id << ","
                << order.name << ","
                << order.item << ","
                << order.quantity << ","
                << fixed << setprecision(2) << order.price << ","
                << fixed << setprecision(2) << order.getTotal() << ","
                << order.status << endl;
        }
        file.close();
    }
    else {
        cout << "Error: Unable to open file " << ORDER_FILE << " for saving.\n";
    }
}

void placeOrder(vector<Order>& orders) {
    Order newOrder;
    cout << "\n--- Place New Order ---\n";

    // Clear buffer for string inputs
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Order ID: ";
    getline(cin, newOrder.id);

    cout << "Enter customer name: ";
    getline(cin, newOrder.name);

    cout << "Enter menu item: ";
    getline(cin, newOrder.item);

    cout << "Enter quantity: ";
    while (!(cin >> newOrder.quantity) || newOrder.quantity <= 0) {
        cout << "Invalid input. Enter a positive integer quantity: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Enter price per item: ";
    while (!(cin >> newOrder.price) || newOrder.price < 0) {
        cout << "Invalid input. Enter a positive price: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // Initial status is Pending
    newOrder.status = "Pending";

    // Add to vector
    orders.push_back(newOrder);
    cout << "Order added!\n";
}

void displayOrders(const vector<Order>& orders) {
    cout << "\n=========== CURRENT ORDERS ===========\n";
    if (orders.empty()) {
        cout << "No orders currently in the system.\n";
        return;
    }

    // Output columns: ID, Name, Item, Qty, Price, Total, Status
    cout << left << setw(8) << "ID"
        << setw(15) << "Name"
        << setw(15) << "Item"
        << setw(5) << "Qty"
        << setw(8) << "Price"
        << setw(8) << "Total"
        << "Status\n";

    // Display all orders from the vector
    for (const auto& order : orders) {
        cout << left << setw(8) << order.id
            << setw(15) << order.name
            << setw(15) << order.item
            << setw(5) << order.quantity
            << fixed << setprecision(2) << order.price
            << " " << fixed << setprecision(2) << order.getTotal()
            << " " << order.status << "\n";
    }
    cout << "====================================\n";
}

void markServed(vector<Order>& orders) {
    if (orders.empty()) {
        cout << "No orders to mark as served.\n";
        return;
    }

    string targetId;
    cout << "Enter Order ID to mark as served: ";
    cin >> targetId;

    bool found = false;
    for (auto& order : orders) {
        if (order.id == targetId) { // Search the vector
            if (order.status == "Pending") {
                order.status = "Served"; // Change status
                cout << "Order " << order.id << " marked as Served.\n";
            }
            else {
                cout << "Order " << order.id << " is already Served.\n";
            }
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Error: Order with ID " << targetId << " not found.\n";
    }
}

void salesSummary(const vector<Order>& orders) {
    int servedCount = 0;
    double totalSales = 0.0;

    for (const auto& order : orders) {
        if (order.status == "Served") {
            servedCount++;
            // Calculate total sales from served orders
            totalSales += order.getTotal();
        }
    }

    cout << "\n========== SALES SUMMARY ===\n";
    cout << "Total Orders: " << orders.size() << endl;
    cout << "Served: " << servedCount << endl;
    cout << "Pending: " << (orders.size() - servedCount) << endl;
    cout << "Total Sales: $" << fixed << setprecision(2) << totalSales << endl;
    cout << "===========================\n";
}

// Reset main for the next problem
int main2() { return 0; } // Placeholder to end Problem 1 main