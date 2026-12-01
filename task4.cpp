#include <iostream>
#include <string>
using namespace std;

// MODEL
class Item {
private:
    string name;
    double price;
    int qty;

public:
    Item() {
        name = "";
        price = 0;
        qty = 0;
    }

    Item(string n, double p, int q) {
        name = n;
        price = p;
        qty = q;
    }

    double subtotal() const { return price * qty; }
    int getQty() const { return qty; }
    void addQty(int q) { qty += q; }

    bool operator==(const Item& other) const {
        return name == other.name;
    }

    friend ostream& operator<<(ostream& out, const Item& item) {
        out << item.name << " x" << item.qty << " = Rs. " << item.subtotal();
        return out;
    }
};

// MODEL
class Catalog {
private:
    string names[4] = { "Milk", "Bread", "Eggs", "Rice" };
    double prices[4] = { 220, 150, 30, 350 };

public:
    bool isValid(int number) const {
        return number >= 1 && number <= 4;
    }

    Item makeItem(int number, int qty) const {
        return Item(names[number - 1], prices[number - 1], qty);
    }

    const string* getNames() const { return names; }
    int size() const { return 4; }
};

// MODEL
class Bill {
private:
    Item items[20];
    int count;

public:
    Bill() { count = 0; }

    Bill& operator+=(const Item& newItem) {
        for (int i = 0; i < count; i++) {
            if (items[i] == newItem) {
                items[i].addQty(newItem.getQty());
                return *this;
            }
        }
        if (count < 20) {
            items[count] = newItem;
            count++;
        }
        return *this;
    }

    double total() const {
        double sum = 0;
        for (int i = 0; i < count; i++) {
            sum += items[i].subtotal();
        }
        return sum;
    }

    const Item* getItems() const { return items; }
    int size() const { return count; }
};

// VIEW
class BillView {
public:
    template <typename T>
    void showList(string heading, const T list[], int n) {
        cout << heading << endl;
        for (int i = 0; i < n; i++) {
            cout << (i + 1) << ". " << list[i] << endl;
        }
    }

    int askProduct() {
        int num;
        cout << "Product number (0 = finish): ";
        cin >> num;
        return num;
    }

    int askQty() {
        int q;
        cout << "Quantity: ";
        cin >> q;
        return q;
    }

    void showTotal(double total) {
        cout << "TOTAL: Rs. " << total << endl;
    }

    void showMessage(string msg) {
        cout << msg << endl;
    }
};

// CONTROLLER
class BillController {
private:
    Catalog& catalog;
    Bill& bill;
    BillView& view;

public:
    BillController(Catalog& c, Bill& b, BillView& v) : catalog(c), bill(b), view(v) {}

    void run() {
        view.showList("Products:", catalog.getNames(), catalog.size());

        while (true) {
            int choice = view.askProduct();
            if (choice == 0) {
                break;
            }
            if (!catalog.isValid(choice)) {
                view.showMessage("No such product");
                continue;
            }
            int qty = view.askQty();
            if (qty <= 0) {
                view.showMessage("Invalid quantity");
                continue;
            }
            bill += catalog.makeItem(choice, qty);
        }

        cout << endl;
        view.showList("Your bill:", bill.getItems(), bill.size());
        view.showTotal(bill.total());
    }
};

int main() {
    Catalog catalog;
    Bill bill;
    BillView view;
    BillController controller(catalog, bill, view);
    controller.run();
    return 0;
}

