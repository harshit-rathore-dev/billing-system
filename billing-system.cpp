// ===========================================================
//  BILLING MANAGEMENT SYSTEM  -  C++ OOP Mini Project
//  Classes : Customer, Product, Inventory, Bill
// ===========================================================
#include <iostream>   // cin, cout
#include <iomanip>    // setw, setprecision, left, right, fixed
#include <string>     // string, getline
#include <vector>     // vector (dynamic list)
#include <limits>     // numeric_limits (clear bad input)
#include <ctime>      // time, localtime, strftime (bill date)
using namespace std;

// ---------- Helper functions: safe input ----------
int readInt(const string &message, int minValue = 1) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value && value >= minValue) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "  Invalid input! Enter a number >= " << minValue << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string &message) {
    double value;
    while (true) {
        cout << message;
        if (cin >> value && value > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "  Invalid input! Enter a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// ===================== Customer Class =====================
class Customer {
private:
    string customerName;
    string mobileNumber;

    bool isValidMobile(const string &m) const {
        if (m.length() != 10) return false;
        for (char ch : m)
            if (ch < '0' || ch > '9') return false;
        return true;
    }

public:
    Customer() : customerName(""), mobileNumber("") {}

    void getCustomerDetails() {
        cout << "\nEnter Customer Name: ";
        getline(cin, customerName);

        do {
            cout << "Enter Mobile Number (10 digits): ";
            getline(cin, mobileNumber);
            if (!isValidMobile(mobileNumber))
                cout << "  Invalid mobile number!\n";
        } while (!isValidMobile(mobileNumber));
    }

    void displayCustomerDetails() const {
        cout << "\nCustomer Name : " << customerName;
        cout << "\nMobile Number : " << mobileNumber << endl;
    }
};

// ===================== Product Class ======================
class Product {
private:
    int productID;
    string productName;
    string unit;        // kg, pcs, ltr ...
    string category;    // Grocery, Personal Care ...
    double price;       // price per unit
    double quantity;    // double -> 2.5 kg allowed

public:
    Product() : productID(0), productName(""), unit(""), category(""), price(0), quantity(0) {}

    // Parameterized constructor (used by Inventory)
    Product(int id, const string &name, const string &u, double p, const string &cat = "")
        : productID(id), productName(name), unit(u), category(cat), price(p), quantity(0) {}

    // Manual entry for a product that is not in the catalog
    void inputProduct() {
        productID = 0;   // 0 = custom product

        cout << "Enter Product Name: ";
        getline(cin, productName);

        cout << "Enter Unit (kg / pcs / ltr / g): ";
        getline(cin, unit);

        price    = readDouble("Enter Price per unit: ");
        quantity = readDouble("Enter Quantity (e.g. 2.5): ");
    }

    void setQuantity(double q) { quantity = q; }
    int  getID() const         { return productID; }
    string getUnit() const     { return unit; }
    string getCategory() const { return category; }

    double calculateAmount() const {
        return price * quantity;
    }

    // One row of the catalog list
    void displayCatalogRow() const {
        cout << left  << setw(6)  << productID
             << setw(18) << productName
             << right << setw(8) << price
             << " / " << unit << endl;
    }

    // One row of the final bill
    void displayProduct() const {
        cout << left  << setw(8)  << (productID == 0 ? string("-") : to_string(productID))
             << setw(18) << productName
             << right << setw(10) << price
             << setw(8)  << quantity
             << "  " << left << setw(6) << unit << right
             << setw(12) << calculateAmount()
             << endl;
    }
};

// ==================== Inventory Class =====================
// Stores the ready-made list of shop products
class Inventory {
private:
    vector<Product> items;

public:
    Inventory() {
        // Product(ID, Name, Unit, Price per unit, Category)
        // Naya item add karna hai? Bas neeche ek line aur likh do.

        // ---- Grocery ----
        items.push_back(Product(1,  "Sugar",            "kg",    45, "Grocery"));
        items.push_back(Product(2,  "Toor Dal",         "kg",   120, "Grocery"));
        items.push_back(Product(3,  "Moong Dal",        "kg",   110, "Grocery"));
        items.push_back(Product(4,  "Chana Dal",        "kg",    95, "Grocery"));
        items.push_back(Product(5,  "Rice",             "kg",    60, "Grocery"));
        items.push_back(Product(6,  "Wheat Atta",       "kg",    40, "Grocery"));
        items.push_back(Product(7,  "Salt",             "kg",    22, "Grocery"));
        items.push_back(Product(8,  "Poha",             "kg",    55, "Grocery"));

        // ---- Oil, Spices & Tea ----
        items.push_back(Product(9,  "Cooking Oil",      "ltr",  140, "Oil, Spices & Tea"));
        items.push_back(Product(10, "Ghee",             "kg",   600, "Oil, Spices & Tea"));
        items.push_back(Product(11, "Tea Powder",       "kg",   400, "Oil, Spices & Tea"));
        items.push_back(Product(12, "Turmeric Powder",  "kg",   200, "Oil, Spices & Tea"));
        items.push_back(Product(13, "Red Chilli Powder","kg",   300, "Oil, Spices & Tea"));

        // ---- Dairy ----
        items.push_back(Product(14, "Milk",             "ltr",   56, "Dairy"));
        items.push_back(Product(15, "Butter",           "pcs",   58, "Dairy"));
        items.push_back(Product(16, "Paneer",           "kg",   360, "Dairy"));
        items.push_back(Product(17, "Eggs",             "dozen", 84, "Dairy"));

        // ---- Snacks & Bakery ----
        items.push_back(Product(18, "Bread",            "pcs",   40, "Snacks & Bakery"));
        items.push_back(Product(19, "Biscuits",         "pcs",   10, "Snacks & Bakery"));
        items.push_back(Product(20, "Maggi Noodles",    "pcs",   14, "Snacks & Bakery"));
        items.push_back(Product(21, "Namkeen",          "pcs",   20, "Snacks & Bakery"));

        // ---- Personal Care ----
        items.push_back(Product(22, "Bath Soap",        "pcs",   40, "Personal Care"));
        items.push_back(Product(23, "Body Lotion",      "pcs",  220, "Personal Care"));
        items.push_back(Product(24, "Shampoo",          "pcs",  180, "Personal Care"));
        items.push_back(Product(25, "Toothpaste",       "pcs",   95, "Personal Care"));
        items.push_back(Product(26, "Toothbrush",       "pcs",   40, "Personal Care"));
        items.push_back(Product(27, "Hair Oil",         "pcs",  110, "Personal Care"));
        items.push_back(Product(28, "Face Wash",        "pcs",  150, "Personal Care"));

        // ---- Household ----
        items.push_back(Product(29, "Detergent Powder", "kg",   110, "Household"));
        items.push_back(Product(30, "Dishwash Liquid",  "pcs",   99, "Household"));
        items.push_back(Product(31, "Floor Cleaner",    "pcs",  130, "Household"));
        items.push_back(Product(32, "Toilet Cleaner",   "pcs",   90, "Household"));
        items.push_back(Product(33, "Garbage Bags",     "pcs",   60, "Household"));

        // ---- Stationery ----
        items.push_back(Product(34, "Pen",              "pcs",   10, "Stationery"));
        items.push_back(Product(35, "Notebook",         "pcs",   50, "Stationery"));
    }

    void displayCatalog() const {
        cout << "\n------------------ PRODUCT LIST ------------------";
        string lastCategory = "";

        for (size_t i = 0; i < items.size(); i++) {
            // Naya category aaye to heading print karo
            if (items[i].getCategory() != lastCategory) {
                lastCategory = items[i].getCategory();
                cout << "\n[ " << lastCategory << " ]\n";
            }
            items[i].displayCatalogRow();
        }
        cout << "\n  0   -> Custom product (enter manually)\n";
        cout << "--------------------------------------------------\n";
    }

    // Finds a product by ID; returns true if found
    bool findProduct(int id, Product &result) const {
        for (size_t i = 0; i < items.size(); i++) {
            if (items[i].getID() == id) {
                result = items[i];
                return true;
            }
        }
        return false;
    }
};

// ======================= Bill Class =======================
class Bill {
private:
    int billNumber;
    double totalAmount;
    double discount;
    double gstAmount;
    double finalAmount;
    vector<Product> products;

    static const double DISCOUNT_LIMIT;   // Rs. 1000
    static const double DISCOUNT_RATE;    // 5%
    static const double GST_RATE;         // 18%

public:
    Bill(int number)
        : billNumber(number), totalAmount(0), discount(0),
          gstAmount(0), finalAmount(0) {}

    void addProduct(const Inventory &inv) {
        Product p;

        while (true) {
            int id = readInt("\nEnter Product ID (0 = custom): ", 0);

            if (id == 0) {                       // custom product
                p.inputProduct();
                break;
            }
            if (inv.findProduct(id, p)) {        // product from list
                cout << "Selected: ";
                p.displayCatalogRow();
                p.setQuantity(readDouble("Enter Quantity in " + p.getUnit() + " (e.g. 2.5): "));
                break;
            }
            cout << "  Product ID not found! Try again.\n";
        }
        products.push_back(p);
    }

    void calculateTotal() {
        totalAmount = 0;
        for (size_t i = 0; i < products.size(); i++)
            totalAmount += products[i].calculateAmount();

        discount = (totalAmount >= DISCOUNT_LIMIT) ? totalAmount * DISCOUNT_RATE : 0;

        double afterDiscount = totalAmount - discount;
        gstAmount   = afterDiscount * GST_RATE;
        finalAmount = afterDiscount + gstAmount;
    }

    void displayBill(const Customer &c) {
        calculateTotal();

        time_t now = time(nullptr);
        char dateStr[30];
        strftime(dateStr, sizeof(dateStr), "%d-%m-%Y %H:%M", localtime(&now));

        cout << "\n==========================================================";
        cout << "\n                       VISHAL MEGA GROCERY                ";
        cout << "\n                          Shopping Bill                   ";
        cout << "\n==========================================================";
        cout << "\nBill Number : " << billNumber;
        cout << "\nDate & Time : " << dateStr;

        c.displayCustomerDetails();

        cout << "\n----------------------------------------------------------";
        cout << "\n" << left << setw(8) << "ID"
             << setw(18) << "Product"
             << right << setw(10) << "Price"
             << setw(8)  << "Qty"
             << "  " << left << setw(6) << "Unit" << right
             << setw(12) << "Amount";
        cout << "\n----------------------------------------------------------\n";

        for (size_t i = 0; i < products.size(); i++)
            products[i].displayProduct();

        cout << "----------------------------------------------------------";
        cout << "\nTotal Amount        : Rs. " << totalAmount;
        cout << "\nDiscount (5%)       : Rs. " << discount;
        cout << "\nGST (18%)           : Rs. " << gstAmount;
        cout << "\nFinal Amount        : Rs. " << finalAmount;
        cout << "\n==========================================================";
        cout << "\n               THANK YOU! VISIT AGAIN";
        cout << "\n==========================================================\n";
    }
};

const double Bill::DISCOUNT_LIMIT = 1000.0;
const double Bill::DISCOUNT_RATE  = 0.05;
const double Bill::GST_RATE       = 0.18;

// ======================= main() ===========================
int main() {
    cout << "====================================";
    cout << "\n   BILLING MANAGEMENT SYSTEM";
    cout << "\n====================================\n";

    int billNumber = readInt("\nEnter Bill Number: ");

    Customer c;
    c.getCustomerDetails();

    Inventory inventory;
    Bill b(billNumber);

    inventory.displayCatalog();

    int n = readInt("\nEnter Number of Products: ");
    for (int i = 0; i < n; i++) {
        cout << "\n--- Product " << i + 1 << " of " << n << " ---";
        b.addProduct(inventory);
    }

    cout << "\nGenerating Bill...\n";
    cout << fixed << setprecision(2);
    b.displayBill(c);

    return 0;
}
