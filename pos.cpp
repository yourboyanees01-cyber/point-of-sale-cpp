#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

const int MAX_PRODUCTS = 10;
const int MAX_CART = 20;
const double TAX_RATE = 0.08;

struct Product {
    int id;
    string name;
    string category;
    double price;
};

struct CartItem {
    Product product;
    int quantity;
};

Product catalog[MAX_PRODUCTS];
CartItem cart[MAX_CART];
int cartSize = 0;
int catalogSize = 0;

void setProduct(Product &p, int id, string name, string category, double price) {
    p.id       = id;
    p.name     = name;
    p.category = category;
    p.price    = price;
}

void initCatalog() {
    setProduct(catalog[0],  1, "Cola",         "Drinks", 1.50);
    setProduct(catalog[1],  2, "Water",        "Drinks", 0.99);
    setProduct(catalog[2],  3, "Orange Juice", "Drinks", 2.49);
    setProduct(catalog[3],  4, "Sandwich",     "Food",   4.99);
    setProduct(catalog[4],  5, "Burger",       "Food",   6.99);
    setProduct(catalog[5],  6, "Pizza Slice",  "Food",   3.49);
    setProduct(catalog[6],  7, "Chips",        "Snacks", 1.29);
    setProduct(catalog[7],  8, "Chocolate",    "Snacks", 1.99);
    setProduct(catalog[8],  9, "Gum",          "Snacks", 0.79);
    setProduct(catalog[9], 10, "Coffee",       "Drinks", 2.99);
    catalogSize = 10;
}

void printLine(char ch = '-', int len = 50) {
    for (int i = 0; i < len; i++) cout << ch;
    cout << "\n";
}

void viewProducts() {
    printLine('=');
    cout << setw(4) << "ID"
         << setw(18) << "Name"
         << setw(12) << "Category"
         << setw(10) << "Price" << "\n";
    printLine();
    for (int i = 0; i < catalogSize; i++) {
        cout << setw(4) << catalog[i].id
             << setw(18) << catalog[i].name
             << setw(12) << catalog[i].category
             << setw(9) << "$" << fixed << setprecision(2) << catalog[i].price << "\n";
    }
    printLine('=');
}

int findInCart(int productId) {
    for (int i = 0; i < cartSize; i++) {
        if (cart[i].product.id == productId) return i;
    }
    return -1;
}

Product* findProduct(int productId) {
    for (int i = 0; i < catalogSize; i++) {
        if (catalog[i].id == productId) return &catalog[i];
    }
    return NULL;
}

void addToCart() {
    int id, qty;
    cout << "Enter Product ID: ";
    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input.\n";
        return;
    }

    Product* p = findProduct(id);
    if (p == NULL) {
        cout << "Product not found.\n";
        return;
    }

    cout << "Enter quantity: ";
    if (!(cin >> qty) || qty <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid quantity.\n";
        return;
    }

    int idx = findInCart(id);
    if (idx != -1) {
        cart[idx].quantity += qty;
        cout << "Updated quantity for " << p->name << " to " << cart[idx].quantity << ".\n";
    } else {
        if (cartSize >= MAX_CART) {
            cout << "Cart is full.\n";
            return;
        }
        cart[cartSize].product = *p;
        cart[cartSize].quantity = qty;
        cartSize++;
        cout << "Added " << qty << "x " << p->name << " to cart.\n";
    }
}

void removeFromCart() {
    if (cartSize == 0) {
        cout << "Cart is empty.\n";
        return;
    }

    int id;
    cout << "Enter Product ID to remove: ";
    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input.\n";
        return;
    }

    int idx = findInCart(id);
    if (idx == -1) {
        cout << "Item not found in cart.\n";
        return;
    }

    cout << "Remove how many (current: " << cart[idx].quantity << ", 0 = remove all): ";
    int qty;
    if (!(cin >> qty) || qty < 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid quantity.\n";
        return;
    }

    if (qty == 0 || qty >= cart[idx].quantity) {
        string name = cart[idx].product.name;
        for (int i = idx; i < cartSize - 1; i++) cart[i] = cart[i + 1];
        cartSize--;
        cout << name << " removed from cart.\n";
    } else {
        cart[idx].quantity -= qty;
        cout << "Removed " << qty << " unit(s). Remaining: " << cart[idx].quantity << ".\n";
    }
}

void viewCart() {
    if (cartSize == 0) {
        cout << "Cart is empty.\n";
        return;
    }

    printLine('=');
    cout << setw(4)  << "ID"
         << setw(18) << "Name"
         << setw(6)  << "Qty"
         << setw(10) << "Unit $"
         << setw(10) << "Total" << "\n";
    printLine();

    double subtotal = 0;
    for (int i = 0; i < cartSize; i++) {
        double lineTotal = cart[i].product.price * cart[i].quantity;
        subtotal += lineTotal;
        cout << setw(4)  << cart[i].product.id
             << setw(18) << cart[i].product.name
             << setw(6)  << cart[i].quantity
             << setw(9)  << "$" << fixed << setprecision(2) << cart[i].product.price
             << setw(9)  << "$" << fixed << setprecision(2) << lineTotal << "\n";
    }

    double tax   = subtotal * TAX_RATE;
    double total = subtotal + tax;

    printLine();
    cout << setw(44) << "Subtotal: $" << fixed << setprecision(2) << subtotal << "\n";
    cout << setw(44) << "Tax (8%): $" << fixed << setprecision(2) << tax      << "\n";
    cout << setw(44) << "   Total: $" << fixed << setprecision(2) << total    << "\n";
    printLine('=');
}

void printReceipt() {
    if (cartSize == 0) {
        cout << "Cart is empty. Nothing to print.\n";
        return;
    }

    printLine('*');
    cout << setw(30) << "POINT OF SALE - RECEIPT\n";
    printLine('*');

    double subtotal = 0;
    for (int i = 0; i < cartSize; i++) {
        double lineTotal = cart[i].product.price * cart[i].quantity;
        subtotal += lineTotal;
        cout << left  << setw(20) << cart[i].product.name
             << right << setw(3)  << cart[i].quantity << " x "
             << "$" << fixed << setprecision(2) << cart[i].product.price
             << "  =  $" << fixed << setprecision(2) << lineTotal << "\n";
    }

    double tax   = subtotal * TAX_RATE;
    double total = subtotal + tax;

    printLine();
    cout << right << setw(38) << "Subtotal: $" << fixed << setprecision(2) << subtotal << "\n";
    cout << right << setw(38) << "Tax (8%): $" << fixed << setprecision(2) << tax      << "\n";
    printLine();
    cout << right << setw(38) << "TOTAL:    $" << fixed << setprecision(2) << total    << "\n";
    printLine('*');
    cout << setw(30) << "Thank you for your purchase!\n";
    printLine('*');

    for (int i = cartSize - 1; i >= 0; i--) {
        for (int j = 0; j < i; j++) cart[j] = cart[j];
    }
    cartSize = 0;
    cout << "Cart cleared after checkout.\n";
}

void showMenu() {
    printLine('=');
    cout << "         POINT OF SALE SYSTEM\n";
    printLine('=');
    cout << "  1. View Products\n";
    cout << "  2. Add Item to Cart\n";
    cout << "  3. Remove Item from Cart\n";
    cout << "  4. View Cart\n";
    cout << "  5. Checkout & Print Receipt\n";
    cout << "  6. Exit\n";
    printLine('=');
    cout << "  Choice: ";
}

int main() {
    initCatalog();

    int choice;
    while (true) {
        showMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a number.\n";
            continue;
        }

        cout << "\n";

        switch (choice) {
            case 1: viewProducts();  break;
            case 2: addToCart();     break;
            case 3: removeFromCart();break;
            case 4: viewCart();      break;
            case 5: printReceipt();  break;
            case 6:
                cout << "Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice. Enter 1-6.\n";
        }

        cout << "\n";
    }

    return 0;
}



