#include <iostream>
#include <string>
using namespace std;

struct Item {
    int id;
    string name;
    float price;
    int quantity;
    Item *left, *right;
};

class InventoryBST {
private:
    Item* root;

    Item* createNode(int id, string name, float price, int qty) {
        Item* n = new Item();
        n->id = id;
        n->name = name;
        n->price = price;
        n->quantity = qty;
        n->left = n->right = NULL;
        return n;
    }

    Item* insert(Item* node, int id, string name, float price, int qty) {
        if (node == NULL)
            return createNode(id, name, price, qty);

        if (id < node->id)
            node->left = insert(node->left, id, name, price, qty);
        else if (id > node->id)
            node->right = insert(node->right, id, name, price, qty);

        return node;
    }

    Item* findMin(Item* node) {
        while (node && node->left != NULL)
            node = node->left;
        return node;
    }

    Item* deleteNode(Item* node, int id) {
        if (node == NULL)
            return node;

        if (id < node->id)
            node->left = deleteNode(node->left, id);
        else if (id > node->id)
            node->right = deleteNode(node->right, id);
        else {
            if (node->left == NULL) {
                Item* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == NULL) {
                Item* temp = node->left;
                delete node;
                return temp;
            }
            Item* temp = findMin(node->right);
            node->id = temp->id;
            node->name = temp->name;
            node->price = temp->price;
            node->quantity = temp->quantity;
            node->right = deleteNode(node->right, temp->id);
        }
        return node;
    }

    void inorder(Item* node) {
        if (node == NULL) return;
        inorder(node->left);
        cout << node->id << " | " << node->name << " | "
             << node->price << " | Qty: " << node->quantity << endl;
        inorder(node->right);
    }

    void findExtreme(Item* node, bool max) {
        if (node == NULL) return;
        Item* curr = node;
        while ((max && curr->right) || (!max && curr->left))
            curr = max ? curr->right : curr->left;

        cout << curr->name << " (Rs." << curr->price << ")\n";
    }

public:
    InventoryBST() {
        root = NULL;
    }

    void addItem(int id, string name, float price, int qty) {
        root = insert(root, id, name, price, qty);
        cout << "Item added.\n";
    }

    void removeItem(int id) {
        root = deleteNode(root, id);
        cout << "Item removed if existed.\n";
    }

    void updateStock(int id, int qty) {
        Item* curr = root;
        while (curr) {
            if (id == curr->id) {
                curr->quantity = qty;
                cout << "Stock updated.\n";
                return;
            }
            curr = (id < curr->id) ? curr->left : curr->right;
        }
        cout << "Item not found.\n";
    }

    void display() {
        cout << "\nInventory (In-order):\n";
        inorder(root);
    }

    void mostExpensive() {
        cout << "Most Expensive Item: ";
        findExtreme(root, true);
    }

    void leastExpensive() {
        cout << "Least Expensive Item: ";
        findExtreme(root, false);
    }
};

int main() {
    InventoryBST inv;
    int choice;

    do {
        cout << "\n1.Add Item\n2.Delete Item\n3.Update Stock\n4.Display\n5.Most Expensive\n6.Least Expensive\n0.Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            int id, qty;
            string name;
            float price;
            cout << "ID Name Price Qty: ";
            cin >> id >> name >> price >> qty;
            inv.addItem(id, name, price, qty);
        }
        else if (choice == 2) {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            inv.removeItem(id);
        }
        else if (choice == 3) {
            int id, qty;
            cout << "ID NewQty: ";
            cin >> id >> qty;
            inv.updateStock(id, qty);
        }
        else if (choice == 4) {
            inv.display();
        }
        else if (choice == 5) {
            inv.mostExpensive();
        }
        else if (choice == 6) {
            inv.leastExpensive();
        }

    } while (choice != 0);

    return 0;
}
