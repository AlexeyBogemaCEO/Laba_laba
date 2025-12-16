#include <iostream>
#include <vector>
#include <string>
#include <map>

using namespace std;

class Shoe {
public:
    string name;
    double price;
    map<int, int> sizes;

    Shoe(string n = "", double p = 0.0) {
        name = n;
        price = p; // price + nazvanie
    }

    void addSize(int size, int quantity) {
        sizes[size] += quantity; // size kol-vo

    }

    int getTotalQuantity() {
        int total = 0;
        for (auto& pair : sizes) {
            total += pair.second; //ko vtoromy obrawenie 
        }
        return total;
    }

    void show() {
        cout << "Shoe: " << name << ", Price: " << price << " euro" << endl;
        if (!sizes.empty()) {
            cout << "  Sizes available: ";
            for (auto& pair : sizes) {
                cout << "EU " << pair.first << " (" << pair.second << " pairs) ";
            }
            cout << endl;
        } else {
            cout << "  No sizes available" << endl;
        }
    }

    bool hasSize(int size) { 
        return sizes.find(size) != sizes.end();
    }

    void removeSize(int size, int quantity) {
        if (sizes.find(size) != sizes.end()) {
            sizes[size] -= quantity;
            if (sizes[size] <= 0) {
                sizes.erase(size);
            }
        }
    }
};

class Store {
private:
    vector<Shoe> shoes;

public:
    Store() {
        cout << "Bogema shoe store warehouse created!" << endl;
    }

    ~Store() {
        cout << "Bogema warehouse is closed!" << endl;
    }

    void addShoe(string name, double price, map<int, int> initialSizes) {
        for (int i = 0; i < shoes.size(); i++) {
            if (shoes[i].name == name) {
                cout << " Shoe model '" << name << "' already exists in Bogema warehouse!" << endl;
                return;
            }
        }
        Shoe newShoe(name, price);
        for (auto& pair : initialSizes) {
            newShoe.addSize(pair.first, pair.second);
        }
        shoes.push_back(newShoe);
        cout << " Added new shoe model to Bogema: " << name << endl;
        cout << " Initial stock: ";
        for (auto& pair : initialSizes) {
            cout << "EU " << pair.first << " (" << pair.second << " pairs) ";
        }
        cout << endl;
    }

    Shoe* findShoe(string name) {
        for (int i = 0; i < shoes.size(); i++) {
            if (shoes[i].name == name) {
                return &shoes[i];
            }
        }
        return nullptr;
    }

    void showAllShoes() {
        if (shoes.empty()) {
            cout << " No shoes in Bogema warehouse" << endl;
            return;
        }
        cout << "\n=== BOGEMA WAREHOUSE - ALL SHOE MODELS ===" << endl;
        for (int i = 0; i < shoes.size(); i++) {
            cout << i + 1 << ". ";
            shoes[i].show();
        }
        cout << "Total models in Bogema: " << shoes.size() << endl;
    }

    void findShoeMenu() {
        string name;
        cout << "\n=== BOGEMA - FIND SHOE ===" << endl;
        cout << "Enter shoe model name: ";
        cin.ignore();
        getline(cin, name);
        
        Shoe* shoe = findShoe(name);
        if (shoe != nullptr) {
            cout << " Found in Bogema warehouse: ";
            shoe->show();
        } else {
            cout << " Shoe model '" << name << "' not found in Bogema warehouse" << endl;
        }
    }

    void removeShoe(string name) {
        for (int i = 0; i < shoes.size(); i++) {
            if (shoes[i].name == name) {
                cout << " Deleted from Bogema: ";
                shoes[i].show();
                shoes.erase(shoes.begin() + i);
                return;
            }
        }
        cout << " Shoe model '" << name << "' not found in Bogema warehouse" << endl;
    }

    void calculateTotal() {
        if (shoes.empty()) {
            cout << " No shoes in Bogema warehouse" << endl;
            return;
        }
        double total = 0;
        int totalPairs = 0;
        cout << "\n=== BOGEMA WAREHOUSE - TOTAL INVENTORY VALUE ===" << endl;
        for (int i = 0; i < shoes.size(); i++) {
            int modelQuantity = shoes[i].getTotalQuantity();
            double modelTotal = shoes[i].price * modelQuantity;
            cout << shoes[i].name << ": " << modelTotal << " euro (" << modelQuantity << " pairs)" << endl;
            total += modelTotal;
            totalPairs += modelQuantity;
        }
        cout << " BOGEMA TOTAL VALUE: " << total << " euro" << endl;
        cout << " BOGEMA TOTAL PAIRS: " << totalPairs << " pairs" << endl;
    }

    void getCount() {
        if (shoes.empty()) {
            cout << " No shoes in Bogema warehouse" << endl;
            return;
        }
        int totalPairs = 0;
        for (int i = 0; i < shoes.size(); i++) {
            totalPairs += shoes[i].getTotalQuantity();
        }
        cout << "\n=== BOGEMA WAREHOUSE INVENTORY ===" << endl;
        cout << "Total pairs: " << totalPairs << " pairs" << endl;
        cout << "Total models: " << shoes.size() << " models" << endl;
    }

    void updateQuantity(string name, int size, int newQuantity) {
        Shoe* shoe = findShoe(name);
        if (shoe != nullptr) {
            if (newQuantity < 0) {
                cout << " Quantity cannot be negative!" << endl;
                return;
            }
            shoe->addSize(size, newQuantity);
            cout << " Bogema: Added " << newQuantity << " pairs of EU " << size << " to " << name << endl;
        } else {
            cout << " Shoe model '" << name << "' not found in Bogema warehouse" << endl;
        }
    }

    void updatePrice(string name, double newPrice) {
        Shoe* shoe = findShoe(name);
        if (shoe != nullptr) {
            double oldPrice = shoe->price;
            shoe->price = newPrice;
            cout << " Bogema: Price updated from " << oldPrice << " to " << newPrice << " euro" << endl;
        } else {
            cout << " Shoe model '" << name << "' not found in Bogema warehouse" << endl;
        }
    }

    void sellShoes(string name, int size, int quantity) {
        Shoe* shoe = findShoe(name);
        if (shoe != nullptr) {
            if (!shoe->hasSize(size)) {
                cout << " EU " << size << " not available for " << name << " in Bogema" << endl;
                return;
            }
            
            
            int available = 0;
            for (auto& pair : shoe->sizes) {
                if (pair.first == size) {
                    available = pair.second;
                    break;
                }
            }
            
            if (available < quantity) {
                cout << " Bogema: Not enough inventory! Only " << available << " pairs available in EU " << size << endl;
                return;
            }
            
            shoe->removeSize(size, quantity);
            double totalSale = shoe->price * quantity;
            cout << " Bogema: Sold " << quantity << " pairs of " << name << " EU " << size << endl;
            cout << " Total sale: " << totalSale << " euro" << endl;
        } else {
            cout << " Shoe model '" << name << "' not found in Bogema warehouse" << endl;
        }
    }
};

void showMainMenu() {
    cout << "\n=== BOGEMA SHOE STORE WAREHOUSE MANAGER ===" << endl;
    cout << "1. VIEW ALL SHOE MODELS" << endl;
    cout << "2. ADD NEW SHOE MODEL" << endl;
    cout << "3. ADD STOCK TO EXISTING MODEL" << endl;
    cout << "4. FIND SHOE MODEL" << endl;
    cout << "5. DELETE SHOE MODEL" << endl;
    cout << "6. UPDATE PRICE" << endl;
    cout << "7. SELL SHOES" << endl;
    cout << "8. CALCULATE TOTAL INVENTORY VALUE" << endl;
    cout << "9. TOTAL INVENTORY COUNT" << endl;
    cout << "0. EXIT" << endl;                        
    cout << "Choose option: ";
}

void addShoeMenu(Store& store) {
    string name;
    double price;
    map<int, int> sizes;
    
    cout << "\n=== BOGEMA - ADD NEW SHOE MODEL ===" << endl;
    cout << "Enter shoe model name: ";
    cin.ignore();
    getline(cin, name);
    
    cout << "Price (euro): ";
    cin >> price;
    if (price < 0) {
        cout << " Invalid price!" << endl;
        return;
    }
    
    char addMore;
    do {
        int size, quantity;
        
        cout << "Enter size (EU): ";
        cin >> size;
        if (size <= 0) {
            cout << " Invalid size!" << endl;
            continue;
        }
        
        cout << "Enter quantity for EU " << size << ": ";
        cin >> quantity;
        if (quantity < 0) {
            cout << " Invalid quantity!" << endl;
            continue;
        }
        
        sizes[size] += quantity;
        cout << " Added EU " << size << " (" << quantity << " pairs)" << endl;
        
        cout << "Add another size? (y/n): ";
        cin >> addMore;
        
    } while (addMore == 'y' || addMore == 'Y');
    
    if (sizes.empty()) {
        cout << " No sizes added. Model creation cancelled." << endl;
        return;
    }
    
    store.addShoe(name, price, sizes);
}

void addStockMenu(Store& store) {
    string name;
    int size, quantity;
    cout << "\n=== BOGEMA - ADD STOCK TO EXISTING MODEL ===" << endl;
    cout << "Enter shoe model name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter size (EU): ";
    cin >> size;
    if (size <= 0) {
        cout << " Invalid size!" << endl;
        return;
    }
    cout << "Enter quantity to add: ";
    cin >> quantity;
    if (quantity < 0) {
        cout << " Invalid quantity!" << endl;
        return;
    }
    store.updateQuantity(name, size, quantity);
}

void findShoeMenu(Store& store) {
    store.findShoeMenu();
}

void removeShoeMenu(Store& store) {
    string name;
    cout << "\n=== BOGEMA - DELETE SHOE MODEL ===" << endl;
    cout << "Enter shoe model name to delete: ";
    cin.ignore();
    getline(cin, name);
    store.removeShoe(name);
}

void updatePriceMenu(Store& store) {
    string name;
    double newPrice;
    cout << "\n=== BOGEMA - UPDATE PRICE ===" << endl;
    cout << "Enter shoe model name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter new price (euro): ";
    cin >> newPrice;
    if (newPrice < 0) {
        cout << " Price cannot be negative!" << endl;
        return;
    }
    store.updatePrice(name, newPrice);
}

void sellShoesMenu(Store& store) {
    string name;
    int size, quantity;
    cout << "\n=== BOGEMA - SELL SHOES ===" << endl;
    cout << "Enter shoe model name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter size (EU): ";
    cin >> size;
    if (size <= 0) {
        cout << " Invalid size!" << endl;
        return;
    }
    cout << "Enter quantity to sell: ";
    cin >> quantity;
    if (quantity <= 0) {
        cout << " Invalid quantity!" << endl;
        return;
    }
    store.sellShoes(name, size, quantity);
}

void pauseProgram() {
    cout << "\nPress ENTER to continue...";
    cin.ignore();
    cin.get();
}

void startStoreProgram() {
    Store myStore;
    int choice;
    
    cout << "==========================================" << endl;
    cout << "   WELCOME TO BOGEMA WAREHOUSE MANAGER   " << endl;
    cout << "==========================================" << endl;

    while (true) {
        showMainMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            myStore.showAllShoes();
            pauseProgram();
            break;
        case 2:
            addShoeMenu(myStore);
            pauseProgram();
            break;
        case 3:
            addStockMenu(myStore);
            pauseProgram();
            break;
        case 4:
            findShoeMenu(myStore);
            pauseProgram();
            break;
        case 5:
            removeShoeMenu(myStore);
            pauseProgram();
            break;
        case 6:
            updatePriceMenu(myStore);
            pauseProgram();
            break;
        case 7:
            sellShoesMenu(myStore);
            pauseProgram();
            break;
        case 8:
            myStore.calculateTotal();
            pauseProgram();
            break;
        case 9:
            myStore.getCount();
            pauseProgram();
            break;
        case 0:
            cout << "Thank you for using Bogema Warehouse Manager!" << endl;
            cout << "==========================================" << endl;
            return;
        default:
            cout << "Invalid choice! Try again." << endl;
            pauseProgram();
            break;
        }
    }
}

int main() {
    setlocale(LC_ALL, "RU");
    startStoreProgram();
    return 0;
}