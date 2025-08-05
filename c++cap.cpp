#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
using namespace std;

#define MAX_MENU 100
#define USER_FILE "users.txt"
#define MENU_FILE "menu.txt"

struct FoodItem {
    int id;
    char name[50];
    float price;
};

// ------------------ Mobile Number and Password --------------------
bool isValidMobileNumber(const string& num) {
    if (num.length() != 10) return false;
    for (int i = 0; i < 10; i++) {
        if (!isdigit(num[i])) return false;
    }
    return true;
}

bool userExists(const string& mobile) {
    ifstream file(USER_FILE);
    string line;
    while (getline(file, line)) {
        if (line.find(mobile) == 0) return true;
    }
    return false;
}

bool authenticate(const string& mobile, const string& pass) {
    ifstream file(USER_FILE);
    string line;
    while (getline(file, line)) {
        size_t sep = line.find(',');
        if (sep != string::npos) {
            string fileMobile = line.substr(0, sep);
            string filePass = line.substr(sep + 1);
            if (fileMobile == mobile && filePass == pass) return true;
        }
    }
    return false;
}

void signUp() {
    string mobile, pass;
    cout << "Signup - Enter 10-digit Mobile Number: ";
    cin >> mobile;
    if (!isValidMobileNumber(mobile)) {
        cout << "Invalid number!\n";
        return;
    }
    if (userExists(mobile)) {
        cout << "User already exists!\n";
        return;
    }
    cout << "Set Password: ";
    cin >> pass;

    ofstream file(USER_FILE, ios::app);
    file << mobile << "," << pass << endl;
    cout << "Signup successful!\n";
}

bool login(string& loggedInMobile, bool& isAdmin) {
    string mobile, pass;
    cout << "Login - Enter Mobile Number: ";
    cin >> mobile;
    cout << "Enter Password: ";
    cin >> pass;

    if (mobile == "admin" && pass == "admin123") {
        isAdmin = true;
        return true;
    }

    if (authenticate(mobile, pass)) {
        loggedInMobile = mobile;
        return true;
    }
    return false;
}

// ------------------ Menu Handling --------------------
int loadMenu(FoodItem menu[]) {
    ifstream fin(MENU_FILE);
    int count = 0;
    while (fin >> menu[count].id >> menu[count].name >> menu[count].price) {
        count++;
    }
    return count;
}

void saveMenu(FoodItem menu[], int count) {
    ofstream fout(MENU_FILE);
    for (int i = 0; i < count; i++) {
        fout << menu[i].id << " " << menu[i].name << " " << menu[i].price << endl;
    }
}

void displayMenu(FoodItem menu[], int count) {
    cout << "\n---- Menu ----\n";
    for (int i = 0; i < count; i++) {
        cout << menu[i].id << ". " << menu[i].name << " - Rs." << menu[i].price << endl;
    }
}

// ------------------ Admin Controls --------------------
void adminPanel(FoodItem menu[], int& count) {
    int choice;
    while (true) {
        cout << "\n--- Admin Panel ---\n";
        cout << "1. Add Item\n2. Remove Item\n3. Update Price\n4. Reset User Password\n5. View Menu\n6. Exit Admin\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            if (count >= MAX_MENU) {
                cout << "Menu is full.\n";
                continue;
            }
            cout << "Enter Food Name: ";
            cin >> menu[count].name;
            cout << "Enter Price: ";
            cin >> menu[count].price;
            menu[count].id = count + 1;
            count++;
            saveMenu(menu, count);
            cout << "Item added!\n";
        }
        else if (choice == 2) {
            int id;
            cout << "Enter Item ID to remove: ";
            cin >> id;
            bool found = false;
            for (int i = 0; i < count; i++) {
                if (menu[i].id == id) {
                    for (int j = i; j < count - 1; j++) {
                        menu[j] = menu[j + 1];
                    }
                    count--;
                    found = true;
                    break;
                }
            }
            if (found) {
                saveMenu(menu, count);
                cout << "Item removed.\n";
            } else {
                cout << "Item ID not found.\n";
            }
        }
        else if (choice == 3) {
            int id;
            float newPrice;
            cout << "Enter Item ID to update price: ";
            cin >> id;
            for (int i = 0; i < count; i++) {
                if (menu[i].id == id) {
                    cout << "Enter new price: ";
                    cin >> newPrice;
                    menu[i].price = newPrice;
                    saveMenu(menu, count);
                    cout << "Price updated.\n";
                    break;
                }
            }
        }
        else if (choice == 4) {
            string mobile;
            cout << "Enter Mobile to reset password: ";
            cin >> mobile;
            ifstream in(USER_FILE);
            ofstream temp("temp.txt");
            string line;
            bool changed = false;
            while (getline(in, line)) {
                size_t sep = line.find(',');
                string m = line.substr(0, sep);
                if (m == mobile) {
                    temp << m << ",12345\n";
                    changed = true;
                } else {
                    temp << line << endl;
                }
            }
            in.close();
            temp.close();
            remove(USER_FILE);
            rename("temp.txt", USER_FILE);
            if (changed)
                cout << "Password reset to 12345.\n";
            else
                cout << "User not found.\n";
        }
        else if (choice == 5) {
            displayMenu(menu, count);
        }
        else if (choice == 6) break;
        else cout << "Invalid choice!\n";
    }
}

// ------------------ Order Process --------------------
void processOrder(FoodItem menu[], int count) {
    int choice, qty;
    float subtotal = 0;
    cout << "\n---- Place Order ----\n";
    while (true) {
        cout << "Enter Item ID to order (0 to finish): ";
        cin >> choice;
        if (choice == 0) break;
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (menu[i].id == choice) {
                cout << "Enter quantity: ";
                cin >> qty;
                float total = qty * menu[i].price;
                cout << menu[i].name << " x " << qty << " = Rs." << total << endl;
                subtotal += total;
                found = true;
                break;
            }
        }
        if (!found) cout << "Invalid item ID.\n";
    }
    float tax = subtotal * 0.05;
    float totalBill = subtotal + tax;
    cout << "\nSubtotal: Rs." << subtotal;
    cout << "\nTax (5%): Rs." << tax;
    cout << "\nTotal Bill: Rs." << totalBill << endl;
}

// ------------------ Main --------------------
int main() {
    FoodItem menu[MAX_MENU];
    int itemCount = loadMenu(menu);

    if (itemCount == 0) {
        // Add default menu on first run
        menu[0] = (FoodItem){1, "Pizza", 150};
        menu[1] = (FoodItem){2, "Burger", 80};
        menu[2] = (FoodItem){3, "Fries", 60};
        itemCount = 3;
        saveMenu(menu, itemCount);
    }

    int choice;
    while (true) {
        cout << "\n1. Login\n2. Signup\n3. Exit\nChoice: ";
        cin >> choice;
        string userMobile;
        bool isAdmin = false;

        if (choice == 1) {
            if (login(userMobile, isAdmin)) {
                cout << "\nLogin Successful!\n";
                if (isAdmin) {
                    adminPanel(menu, itemCount);
                } else {
                    displayMenu(menu, itemCount);
                    processOrder(menu, itemCount);
                }
            } else {
                cout << "Login Failed!\n";
            }
        }
        else if (choice == 2) {
            signUp();
        }
        else if (choice == 3) {
            cout << "Goodbye!\n";
            break;
        }
        else {
            cout << "Invalid choice!\n";
        }
    }
    return 0;
}

