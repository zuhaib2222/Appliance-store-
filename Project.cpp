#include <iostream>
#include <string>
using namespace std;
struct Appliance {
    string name;
    string brand;
    int price;
};
// Categories
Appliance kitchen[20]; int kitchenCount = 0;
Appliance cleaning[20]; int cleaningCount = 0;
Appliance entertainment[20]; int entertainmentCount = 0;
// Cart
Appliance cart[50]; int cartCount = 0;
// Function declarations
void mainMenu();
void adminLogin();
void adminMenu();
void userMenu();
void addAppliance();
void viewAppliances();
void viewCart();
void checkout();
int main() {
    mainMenu();
    return 0;
}
void mainMenu() {
    int choice;
    do {
        cout << "\n----- MAIN MENU -----\n";
        cout << "1. Admin Panel\n";
        cout << "2. User Panel\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch(choice) {
            case 1: adminLogin(); break;
            case 2: userMenu(); break;
            case 3: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice\n";
        }
    } while(choice != 3);
}
void adminLogin() {
    string password;
    cout << "Enter admin password: ";
    cin >> password;
    if(password == "1234") {
        cout << "Login Successful!\n";
        adminMenu();
    } else {
        cout << "Wrong password!\n";
    }
}
void adminMenu() {
    int choice;
    do {
        cout << "\n--- ADMIN MENU ---\n";
        cout << "1. Add Appliance\n";
        cout << "2. View Appliances\n";
        cout << "3. Return to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch(choice) {
            case 1: addAppliance(); break;
            case 2: viewAppliances(); break;
            case 3: cout << "Returning...\n"; break;
            default: cout << "Invalid option\n";
        }
    } while(choice != 3);
}
void addAppliance() {
    int cat;
    cout << "Select Category:\n1. Kitchen\n2. Cleaning\n3. Entertainment\nChoice: ";
    cin >> cat;
    cin.ignore(); // clear newline
    Appliance a;
    cout << "Enter Appliance Name: ";
    getline(cin, a.name);
    cout << "Enter Brand: ";
    getline(cin, a.brand);
    cout << "Enter Price: ";
    cin >> a.price;
    if(cat == 1 && kitchenCount < 20) kitchen[kitchenCount++] = a;
    else if(cat == 2 && cleaningCount < 20) cleaning[cleaningCount++] = a;
    else if(cat == 3 && entertainmentCount < 20) entertainment[entertainmentCount++] = a;
    else cout << "Invalid category or full!\n";
}
void viewAppliances() {
    int cat;
    cout << "Select Category to View:\n1. Kitchen\n2. Cleaning\n3. Entertainment\nChoice: ";
    cin >> cat;
    Appliance *arr = NULL;
    int count = 0;
    if(cat == 1) { arr = kitchen; count = kitchenCount; }
    else if(cat == 2) { arr = cleaning; count = cleaningCount; }
    else if(cat == 3) { arr = entertainment; count = entertainmentCount; }
    else { cout << "Invalid category\n"; return; }
    cout << "\n--- Appliances ---\n";
    for(int i=0; i<count; i++) {
        cout << i+1 << ". " << arr[i].name << " | " << arr[i].brand << " | Rs." << arr[i].price << "\n";
    }
    if(count > 0) {
        int choice;
        cout << "Enter item number to add to cart (0 to cancel): ";
        cin >> choice;
        if(choice > 0 && choice <= count) {
            cart[cartCount++] = arr[choice-1];
            cout << arr[choice-1].name << " added to cart!\n";
        }
    }
}
void viewCart() {
    cout << "\n--- CART ---\n";
    if(cartCount == 0) {
        cout << "Cart is empty.\n";
        return;
    }
    int total = 0;
    for(int i=0; i<cartCount; i++) {
        cout << i+1 << ". " << cart[i].name << " | " << cart[i].brand << " | Rs." << cart[i].price << "\n";
        total += cart[i].price;
    }
    cout << "Total Price: Rs." << total << "\n";
}
void checkout() {
    cout << "\n--- CHECKOUT ---\n";
    if(cartCount == 0) {
        cout << "Cart is empty.\n";
        return;
    }
    int total = 0;
    for(int i=0; i<cartCount; i++) {
        cout << i+1 << ". " << cart[i].name << " | " << cart[i].brand << " | Rs." << cart[i].price << "\n";
        total += cart[i].price;
    }
    cout << "Final Bill: Rs." << total << "\n";
    cout << "Thank you for your purchase!\n";
    cartCount = 0; // clear cart
}
void userMenu() {
    int choice;
    do {
        cout << "\n--- USER PANEL ---\n";
        cout << "1. View Appliances\n";
        cout << "2. View Cart\n";
        cout << "3. Checkout\n";
        cout << "4. Return to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch(choice) {
            case 1: viewAppliances(); break;
            case 2: viewCart(); break;
            case 3: checkout(); break;
            case 4: cout << "Returning...\n"; break;
            default: cout << "Invalid choice\n";
        }
    } while(choice != 4);
}