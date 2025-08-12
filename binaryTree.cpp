#include <iostream>
#include <cstring>
using namespace std;

void callMenuTree();
void insertNodeTree(int number);

struct BTREE {
    int number;
    struct BTREE* l;
    struct BTREE* r;
};

//puntero raiz del arbol
struct BTREE* tree = NULL;

void addNodeTree() {
    int number;
    cout << "Type a number: ";
    cin >> number;
    insertNodeTree(number);
    callMenuTree();
}

void insertNodeTree(int number) {
    struct BTREE* node = new BTREE[1];
    node->number = number;
    node->l = NULL;
    node->r = NULL;

    if (tree == NULL) {
        tree = node;
    }
    else {
        struct BTREE* aux = tree;
        struct BTREE* prev;
        prev = aux;
        while (aux) {
            prev = aux;
            if (number < aux->number) {
                aux = aux->l;
            }
            else {
                aux = aux->r;
            }
        }
        if (number < prev->number) {
            prev->l = node;
        }
        else {
            prev->r = node;
        }
    }
}

void createDefaultTree() {
    insertNodeTree(5);
    insertNodeTree(4);
    insertNodeTree(9);
    insertNodeTree(-2);
    insertNodeTree(8);
    insertNodeTree(0);
    insertNodeTree(3);
    insertNodeTree(6);

    callMenuTree();
}

void showInorden(struct BTREE* aux) {
    if (aux) {
        showInorden(aux->l);
        cout << aux->number << " ";
        showInorden(aux->r);
    }
}

void showPreorden(struct BTREE* aux) {
    if (aux) {
        cout << aux->number << " ";
        showPreorden(aux->l);
        showPreorden(aux->r);
    }
}

void showPostorden(struct BTREE* aux) {
    if (aux) {
        showPostorden(aux->l);
        showPostorden(aux->r);
        cout << aux->number << " ";
    }
}

void showTree() {
    int option;
    do {
        cout << "Select an option: " << endl;
        cout << "1. Inorden " << endl;
        cout << "2. Preorden " << endl;
        cout << "3. Postorden " << endl;
        cout << "Select an option" << endl;
        cin >> option;
    } while (option < 1 || option > 3);
    switch (option) {
    case 1:
        cout << endl << "Tree showed Inorden" << endl;
        showInorden(tree);
        break;
    case 2:
        cout << endl << "Tree showed Preorden" << endl;
        showPreorden(tree);
        break;
    case 3:
        cout << endl << "Tree showed Postorden" << endl;
        showPostorden(tree);
        break;
    }
    callMenuTree();
}

void removeNodeTree(struct BTREE* aux, struct BTREE* prev) {
    if (aux) {
        removeNodeTree(aux->l, aux);
        removeNodeTree(aux->r, aux);

        cout << endl << "Node deleted: " << aux->number << endl;
        if (prev) {
            if (aux->number < prev->number) {
                prev->l = NULL;
            }
            else {
                prev->r = NULL;
            }
        }
        if (aux == tree) tree = NULL;

        delete aux;
    }
}

void searchNodeTree(int number, bool remove) {
    int rounds;
    struct BTREE* searching = tree;
    struct BTREE* prev = NULL;
    for (rounds = 0; searching; rounds++) {
        if (number == searching->number) break;
        else prev = searching;
        if (number < searching->number) {
            searching = searching->l;
        }
        else {
            searching = searching->r;
        }
    }

    if (searching == NULL) {
        cout << endl << "Node " << number << "not found " << endl;
    }
    else {
        if (remove == false) {
            cout << endl << "Node " << number << "found after " << rounds + 1 << "rounds ";
        }
        else {
            removeNodeTree(searching, prev);
        }
    }
    callMenuTree();
}

void searchNode() {
    int number;
    cout << "Type the number you want to find: ";
    cin >> number;
    searchNodeTree(number, false);
}

void removeNode() {
    int number;
    cout << "Type the number you want to delete: ";
    cin >> number;
    searchNodeTree(number, true);
}


void leafNodes(struct BTREE* aux) {
    if (aux) {
        if (aux->l == NULL && aux->r == NULL) {
            cout << "Leaf: " << aux->number << endl;
        }

        leafNodes(aux->l);
        leafNodes(aux->r);
    }
}

void callMenuTree() {
    int option;
    do {
        cout << endl << "Manager tree" << endl;
        cout << "1. Show tree" << endl;
        cout << "2. Add node" << endl;
        cout << "3. Search node" << endl;
        cout << "4. Create default tree" << endl;
        cout << "5. Remove node" << endl;
        cout << "6. Show leaf nodes of the tree" << endl;
        cout << "7. Exit" << endl;
        cout << "Type the option: " << endl;
        cin >> option;
    } while (option < 1 || option > 7);
    switch (option) {
    case 1: showTree(); 
        break;
    case 2: addNodeTree();
        break;
    case 3: searchNode();
        break;
    case 4: createDefaultTree();
        break;
    case 5: removeNode(); 
        break;
    case 6: leafNodes(tree);
        break;
    case 7: break;
    }
}

int main()
{
    callMenuTree();
    return 0;
}
