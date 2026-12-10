#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>
using namespace std;

const int STACK_CAPACITY = 100;
const int QUEUE_CAPACITY = 100;

struct Animal {
    int id;
    string name;
    string species;
    int age;
    string status;
};

struct AdoptionRequest {
    string adopterName;
    int animalId;
};

struct AdoptionDecision {
    string adopterName;
    Animal animal;
};

class AnimalList {
private:
    struct Node {
        Animal data;
        Node* next;
        Node(const Animal& a) : data(a), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int count;

public:
    AnimalList() : head(nullptr), tail(nullptr), count(0) {}
    ~AnimalList() { clear(); }

    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }

    bool insert(const Animal& animal) {
        Node* newNode = new Node(animal);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        ++count;
        return true;
    }

    bool deleteById(int id, Animal& removed) {
        Node* current = head;
        Node* previous = nullptr;

        while (current != nullptr) {
            if (current->data.id == id) {
                removed = current->data;

                if (previous == nullptr) {
                    head = current->next;
                } else {
                    previous->next = current->next;
                }

                if (current == tail) {
                    tail = previous;
                }

                delete current;
                --count;
                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    Animal* searchById(int id) {
        Node* current = head;
        while (current != nullptr) {
            if (current->data.id == id) {
                return &current->data;
            }
            current = current->next;
        }
        return nullptr;
    }

    const Animal* searchById(int id) const {
        Node* current = head;
        while (current != nullptr) {
            if (current->data.id == id) {
                return &current->data;
            }
            current = current->next;
        }
        return nullptr;
    }

    void display() const {
        if (isEmpty()) {
            cout << "No animals are currently registered.\n";
            return;
        }

        cout << "\nActive Animal Records\n";
        cout << "---------------------------------------------------------------\n";
        cout << "ID\tName\t\tSpecies\tAge\tStatus\n";
        cout << "---------------------------------------------------------------\n";

        Node* current = head;
        while (current != nullptr) {
            cout << current->data.id << '\t'
                 << current->data.name << "\t\t"
                 << current->data.species << '\t'
                 << current->data.age << '\t'
                 << current->data.status << '\n';
            current = current->next;
        }
        cout << "---------------------------------------------------------------\n";
        cout << "Count: " << count << "\n";
    }

    void traverse() const {
        if (isEmpty()) {
            cout << "Linked List is empty.\n";
            return;
        }

        cout << "Linked List traversal: ";
        Node* current = head;
        while (current != nullptr) {
            cout << current->data.id;
            if (current->next != nullptr) cout << " -> ";
            current = current->next;
        }
        cout << " -> NULL\n";
    }

    void linearSearch(const string& keyword) const {
        bool found = false;
        Node* current = head;

        while (current != nullptr) {
            if (current->data.name == keyword || current->data.species == keyword) {
                if (!found) {
                    cout << "\nLinear Search Results\n";
                    cout << "---------------------\n";
                }
                printAnimal(current->data);
                found = true;
            }
            current = current->next;
        }

        if (!found) {
            cout << "No active animal matched the name/species exactly.\n";
        }
    }

    void bubbleSortByAge() {
        if (count < 2) return;

        bool swapped;
        do {
            swapped = false;
            Node* current = head;
            while (current != nullptr && current->next != nullptr) {
                if (current->data.age > current->next->data.age) {
                    Animal temp = current->data;
                    current->data = current->next->data;
                    current->next->data = temp;
                    swapped = true;
                }
                current = current->next;
            }
        } while (swapped);
    }

    void clear() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = tail = nullptr;
        count = 0;
    }

private:
    static void printAnimal(const Animal& animal) {
        cout << "ID: " << animal.id << " | Name: " << animal.name
             << " | Species: " << animal.species
             << " | Age: " << animal.age
             << " | Status: " << animal.status << '\n';
    }
};

class AdoptionStack {
private:
    AdoptionDecision items[STACK_CAPACITY];
    int topIndex;

public:
    AdoptionStack() : topIndex(-1) {}

    bool isEmpty() const { return topIndex == -1; }
    bool isFull() const { return topIndex == STACK_CAPACITY - 1; }
    int size() const { return topIndex + 1; }

    bool push(const AdoptionDecision& decision) {
        if (isFull()) return false;
        items[++topIndex] = decision;
        return true;
    }

    bool pop(AdoptionDecision& decision) {
        if (isEmpty()) return false;
        decision = items[topIndex--];
        return true;
    }

    bool peek(AdoptionDecision& decision) const {
        if (isEmpty()) return false;
        decision = items[topIndex];
        return true;
    }

    bool containsAnimalId(int id) const {
        for (int i = topIndex; i >= 0; --i) {
            if (items[i].animal.id == id) return true;
        }
        return false;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Adoption history stack is empty.\n";
            return;
        }

        cout << "\nRecent Adoption Decisions (top to bottom)\n";
        cout << "-----------------------------------------\n";
        for (int i = topIndex; i >= 0; --i) {
            cout << "Animal ID: " << items[i].animal.id
                 << " | Animal: " << items[i].animal.name
                 << " | Adopter: " << items[i].adopterName << '\n';
        }
        cout << "Stack size: " << size() << '\n';
    }
};

class AdoptionQueue {
private:
    AdoptionRequest items[QUEUE_CAPACITY];
    int frontIndex;
    int rearIndex;
    int count;

public:
    AdoptionQueue() : frontIndex(0), rearIndex(-1), count(0) {}

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == QUEUE_CAPACITY; }
    int size() const { return count; }

    bool enqueue(const AdoptionRequest& request) {
        if (isFull()) return false;
        rearIndex = (rearIndex + 1) % QUEUE_CAPACITY;
        items[rearIndex] = request;
        ++count;
        return true;
    }

    bool dequeue(AdoptionRequest& request) {
        if (isEmpty()) return false;
        request = items[frontIndex];
        frontIndex = (frontIndex + 1) % QUEUE_CAPACITY;
        --count;
        return true;
    }

    bool front(AdoptionRequest& request) const {
        if (isEmpty()) return false;
        request = items[frontIndex];
        return true;
    }

    bool getRear(AdoptionRequest& request) const {
        if (isEmpty()) return false;
        request = items[rearIndex];
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Adoption request queue is empty.\n";
            return;
        }

        cout << "\nAdoption Requests (front to rear)\n";
        cout << "--------------------------------\n";
        for (int i = 0; i < count; ++i) {
            int index = (frontIndex + i) % QUEUE_CAPACITY;
            cout << (i + 1) << ". Adopter: " << items[index].adopterName
                 << " | Animal ID: " << items[index].animalId << '\n';
        }
        cout << "Queue size: " << count << '\n';
    }
};

class AnimalBST {
private:
    struct Node {
        Animal data;
        Node* left;
        Node* right;
        Node(const Animal& a) : data(a), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int count;

    Node* insertNode(Node* node, const Animal& animal, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new Node(animal);
        }

        if (animal.id < node->data.id) {
            node->left = insertNode(node->left, animal, inserted);
        } else if (animal.id > node->data.id) {
            node->right = insertNode(node->right, animal, inserted);
        } else {
            inserted = false;
        }

        return node;
    }

    Node* searchNode(Node* node, int id) const {
        if (node == nullptr || node->data.id == id) return node;
        if (id < node->data.id) return searchNode(node->left, id);
        return searchNode(node->right, id);
    }

    Node* minNode(Node* node) const {
        Node* current = node;
        while (current != nullptr && current->left != nullptr) {
            current = current->left;
        }
        return current;
    }

    Node* deleteNode(Node* node, int id, bool& deleted) {
        if (node == nullptr) return nullptr;

        if (id < node->data.id) {
            node->left = deleteNode(node->left, id, deleted);
        } else if (id > node->data.id) {
            node->right = deleteNode(node->right, id, deleted);
        } else {
            deleted = true;

            if (node->left == nullptr) {
                Node* rightChild = node->right;
                delete node;
                return rightChild;
            }

            if (node->right == nullptr) {
                Node* leftChild = node->left;
                delete node;
                return leftChild;
            }

            Node* successor = minNode(node->right);
            node->data = successor->data;
            node->right = deleteNode(node->right, successor->data.id, deleted);
        }

        return node;
    }

    void inorder(Node* node) const {
        if (node == nullptr) return;
        inorder(node->left);
        cout << node->data.id << ' ';
        inorder(node->right);
    }

    void preorder(Node* node) const {
        if (node == nullptr) return;
        cout << node->data.id << ' ';
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(Node* node) const {
        if (node == nullptr) return;
        postorder(node->left);
        postorder(node->right);
        cout << node->data.id << ' ';
    }

    void clearNode(Node* node) {
        if (node == nullptr) return;
        clearNode(node->left);
        clearNode(node->right);
        delete node;
    }

public:
    AnimalBST() : root(nullptr), count(0) {}
    ~AnimalBST() { clear(); }

    bool isEmpty() const { return root == nullptr; }
    int size() const { return count; }

    bool insert(const Animal& animal) {
        bool inserted = false;
        root = insertNode(root, animal, inserted);
        if (inserted) ++count;
        return inserted;
    }

    Animal* search(int id) {
        Node* node = searchNode(root, id);
        return node == nullptr ? nullptr : &node->data;
    }

    const Animal* search(int id) const {
        Node* node = searchNode(root, id);
        return node == nullptr ? nullptr : &node->data;
    }

    bool update(int id, const string& name, const string& species, int age) {
        Node* node = searchNode(root, id);
        if (node == nullptr) return false;
        node->data.name = name;
        node->data.species = species;
        node->data.age = age;
        return true;
    }

    bool deleteById(int id) {
        bool deleted = false;
        root = deleteNode(root, id, deleted);
        if (deleted) --count;
        return deleted;
    }

    void displayInorder() const {
        if (isEmpty()) {
            cout << "BST is empty.\n";
            return;
        }
        cout << "BST Inorder Traversal: ";
        inorder(root);
        cout << "\n";
    }

    void displayPreorder() const {
        if (isEmpty()) {
            cout << "BST is empty.\n";
            return;
        }
        cout << "BST Preorder Traversal: ";
        preorder(root);
        cout << "\n";
    }

    void displayPostorder() const {
        if (isEmpty()) {
            cout << "BST is empty.\n";
            return;
        }
        cout << "BST Postorder Traversal: ";
        postorder(root);
        cout << "\n";
    }

    void clear() {
        clearNode(root);
        root = nullptr;
        count = 0;
    }
};

int readInt(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            cout << "\nInput stream closed. Exiting program.\n";
            exit(0);
        }

        stringstream ss(line);
        int value;
        char extra;
        if ((ss >> value) && !(ss >> extra)) {
            return value;
        }

        cout << "Invalid input. Please enter an integer only.\n";
    }
}

string readText(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        if (!getline(cin, value)) {
            cout << "\nInput stream closed. Exiting program.\n";
            exit(0);
        }
        if (!value.empty()) return value;
        cout << "Input cannot be empty.\n";
    }
}

int readNonNegativeInt(const string& prompt) {
    while (true) {
        int value = readInt(prompt);
        if (value >= 0) return value;
        cout << "Value cannot be negative.\n";
    }
}

void printAnimal(const Animal& animal) {
    cout << "ID: " << animal.id << '\n';
    cout << "Name: " << animal.name << '\n';
    cout << "Species: " << animal.species << '\n';
    cout << "Age: " << animal.age << '\n';
    cout << "Status: " << animal.status << '\n';
}

void addAnimal(AnimalList& list, AnimalBST& bst, const AdoptionStack& history) {
    Animal animal;
    animal.id = readInt("Enter Animal ID: ");

    if (list.searchById(animal.id) != nullptr || bst.search(animal.id) != nullptr) {
        cout << "Duplicate Animal ID. Record was not added.\n";
        return;
    }

    if (history.containsAnimalId(animal.id)) {
        cout << "Animal ID exists in adoption history and cannot be reused until that adoption is undone.\n";
        return;
    }

    animal.name = readText("Enter Animal Name: ");
    animal.species = readText("Enter Species: ");
    animal.age = readNonNegativeInt("Enter Age: ");
    animal.status = "Available";

    list.insert(animal);
    if (!bst.insert(animal)) {
        Animal rollback;
        list.deleteById(animal.id, rollback);
        cout << "Animal could not be indexed in the BST. Record was not added.\n";
        return;
    }

    cout << "Animal added successfully.\n";
}

void deleteAnimal(AnimalList& list, AnimalBST& bst) {
    int id = readInt("Enter Animal ID to delete: ");
    Animal* animal = list.searchById(id);

    if (animal == nullptr) {
        cout << "Animal ID not found.\n";
        return;
    }

    if (animal->status != "Available") {
        cout << "Only animals with Available status can be deleted.\n";
        return;
    }

    Animal removed;
    if (list.deleteById(id, removed)) {
        bst.deleteById(id);
        cout << "Animal deleted successfully from the Linked List and BST.\n";
    } else {
        cout << "Animal could not be deleted.\n";
    }
}

void updateAnimal(AnimalList& list, AnimalBST& bst) {
    int id = readInt("Enter Animal ID to update: ");
    Animal* listAnimal = list.searchById(id);
    Animal* treeAnimal = bst.search(id);

    if (listAnimal == nullptr || treeAnimal == nullptr) {
        cout << "Animal ID not found.\n";
        return;
    }

    string name = readText("Enter new name: ");
    string species = readText("Enter new species: ");
    int age = readNonNegativeInt("Enter new age: ");

    listAnimal->name = name;
    listAnimal->species = species;
    listAnimal->age = age;
    bst.update(id, name, species, age);

    cout << "Animal record updated in both Linked List and BST.\n";
}

void searchById(const AnimalBST& bst) {
    int id = readInt("Enter Animal ID to search: ");
    const Animal* animal = bst.search(id);

    if (animal == nullptr) {
        cout << "Animal ID not found in BST.\n";
        return;
    }

    cout << "\nAnimal found using BST search:\n";
    printAnimal(*animal);
}

void requestAdoption(AnimalList& list, AnimalBST& bst, AdoptionQueue& queue) {
    if (list.isEmpty()) {
        cout << "No animals are registered in the shelter.\n";
        return;
    }

    int animalId = readInt("Enter Animal ID for adoption request: ");
    Animal* listAnimal = list.searchById(animalId);
    Animal* treeAnimal = bst.search(animalId);

    if (listAnimal == nullptr || treeAnimal == nullptr) {
        cout << "Animal ID not found.\n";
        return;
    }

    if (listAnimal->status != "Available") {
        cout << "This animal is not currently available for a new adoption request.\n";
        return;
    }

    AdoptionRequest request;
    request.adopterName = readText("Enter adopter name: ");
    request.animalId = animalId;

    if (!queue.enqueue(request)) {
        cout << "Queue is full. Request was not added.\n";
        return;
    }

    listAnimal->status = "Pending Adoption";
    treeAnimal->status = "Pending Adoption";
    cout << "Adoption request added to the Queue using FIFO order.\n";
}

void processNextAdoption(
    AnimalList& list,
    AnimalBST& bst,
    AdoptionQueue& queue,
    AdoptionStack& history
) {
    AdoptionRequest request;

    if (!queue.front(request)) {
        cout << "No adoption requests are waiting.\n";
        return;
    }

    if (history.isFull()) {
        cout << "Adoption history stack is full. Processed adoption cannot be recorded.\n";
        return;
    }

    Animal* animal = list.searchById(request.animalId);
    Animal* treeAnimal = bst.search(request.animalId);

    queue.dequeue(request);

    if (animal == nullptr || treeAnimal == nullptr) {
        cout << "Request removed, but the animal record no longer exists.\n";
        return;
    }

    if (animal->status != "Pending Adoption") {
        cout << "Request removed because the animal is not pending adoption.\n";
        return;
    }

    AdoptionDecision decision;
    decision.adopterName = request.adopterName;
    decision.animal = *animal;
    decision.animal.status = "Adopted";

    if (!history.push(decision)) {
        animal->status = "Pending Adoption";
        treeAnimal->status = "Pending Adoption";
        cout << "Adoption history stack is full. Adoption was not completed.\n";
        return;
    }

    Animal removed;
    if (!list.deleteById(request.animalId, removed)) {
        AdoptionDecision rollback;
        history.pop(rollback);
        cout << "Adoption could not be completed.\n";
        return;
    }

    if (!bst.deleteById(request.animalId)) {
        list.insert(removed);
        AdoptionDecision rollback;
        history.pop(rollback);
        cout << "Adoption could not be completed because the BST index could not be updated.\n";
        return;
    }

    cout << "Adoption processed successfully for " << request.adopterName << ".\n";
    cout << "Animal " << request.animalId << " was removed from active records and added to adoption history.\n";
}

void undoLastAdoption(AnimalList& list, AnimalBST& bst, AdoptionStack& history) {
    AdoptionDecision decision;

    if (!history.peek(decision)) {
        cout << "Adoption history stack is empty. Nothing to undo.\n";
        return;
    }

    if (list.searchById(decision.animal.id) != nullptr || bst.search(decision.animal.id) != nullptr) {
        cout << "Cannot undo because the Animal ID already exists in the active records.\n";
        return;
    }

    history.pop(decision);

    Animal restored = decision.animal;
    restored.status = "Available";

    if (!list.insert(restored) || !bst.insert(restored)) {
        Animal rollback;
        list.deleteById(restored.id, rollback);
        bst.deleteById(restored.id);
        history.push(decision);
        cout << "Undo failed; the adoption history was preserved.\n";
        return;
    }

    cout << "Last adoption was undone successfully. Animal restored as Available.\n";
}

void showStatus(const AnimalList& list, const AnimalBST& bst,
                const AdoptionQueue& queue, const AdoptionStack& history) {
    cout << "\nSystem Status\n";
    cout << "-------------\n";
    cout << "Active animals (Linked List): " << list.size() << '\n';
    cout << "Animal index records (BST): " << bst.size() << '\n';
    cout << "Waiting adoption requests (Queue): " << queue.size() << '\n';
    cout << "Adoption history records (Stack): " << history.size() << '\n';
    cout << "Linked List empty: " << (list.isEmpty() ? "Yes" : "No") << '\n';
    cout << "BST empty: " << (bst.isEmpty() ? "Yes" : "No") << '\n';
    cout << "Queue empty: " << (queue.isEmpty() ? "Yes" : "No") << '\n';
    cout << "Stack empty: " << (history.isEmpty() ? "Yes" : "No") << '\n';
}

void printMenu() {
    cout << "\n==============================================\n";
    cout << "       ANIMAL SHELTER MANAGEMENT SYSTEM\n";
    cout << "==============================================\n";
    cout << "1.  Add Animal\n";
    cout << "2.  Delete Animal\n";
    cout << "3.  Update Animal\n";
    cout << "4.  Display All Animals\n";
    cout << "5.  Traverse Linked List\n";
    cout << "6.  Search Animal by ID (BST)\n";
    cout << "7.  Linear Search by Name/Species\n";
    cout << "8.  Sort Animals by Age (Bubble Sort)\n";
    cout << "9.  Add Adoption Request (Queue)\n";
    cout << "10. Display Adoption Queue\n";
    cout << "11. Process Next Adoption\n";
    cout << "12. Show Adoption History (Stack)\n";
    cout << "13. Show Last Adoption (Stack Peek)\n";
    cout << "14. Undo Last Adoption (Stack Pop)\n";
    cout << "15. BST Inorder Traversal\n";
    cout << "16. BST Preorder Traversal\n";
    cout << "17. BST Postorder Traversal\n";
    cout << "18. Show System Status\n";
    cout << "0.  Exit\n";
    cout << "==============================================\n";
}

int main() {
    AnimalList animals;
    AnimalBST animalIndex;
    AdoptionQueue adoptionRequests;
    AdoptionStack adoptionHistory;

    while (true) {
        printMenu();
        int choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                addAnimal(animals, animalIndex, adoptionHistory);
                break;
            case 2:
                deleteAnimal(animals, animalIndex);
                break;
            case 3:
                updateAnimal(animals, animalIndex);
                break;
            case 4:
                animals.display();
                break;
            case 5:
                animals.traverse();
                break;
            case 6:
                searchById(animalIndex);
                break;
            case 7: {
                string keyword = readText("Enter exact animal name or species: ");
                animals.linearSearch(keyword);
                break;
            }
            case 8:
                if (animals.isEmpty()) {
                    cout << "Cannot sort an empty Linked List.\n";
                } else {
                    animals.bubbleSortByAge();
                    cout << "Animals sorted by age using Bubble Sort.\n";
                    animals.display();
                }
                break;
            case 9:
                requestAdoption(animals, animalIndex, adoptionRequests);
                break;
            case 10:
                adoptionRequests.display();
                break;
            case 11:
                processNextAdoption(animals, animalIndex, adoptionRequests, adoptionHistory);
                break;
            case 12:
                adoptionHistory.display();
                break;
            case 13: {
                AdoptionDecision decision;
                if (!adoptionHistory.peek(decision)) {
                    cout << "Adoption history stack is empty.\n";
                } else {
                    cout << "\nTop of Adoption History Stack:\n";
                    cout << "Animal ID: " << decision.animal.id << '\n';
                    cout << "Animal: " << decision.animal.name << '\n';
                    cout << "Adopter: " << decision.adopterName << '\n';
                }
                break;
            }
            case 14:
                undoLastAdoption(animals, animalIndex, adoptionHistory);
                break;
            case 15:
                animalIndex.displayInorder();
                break;
            case 16:
                animalIndex.displayPreorder();
                break;
            case 17:
                animalIndex.displayPostorder();
                break;
            case 18:
                showStatus(animals, animalIndex, adoptionRequests, adoptionHistory);
                break;
            case 0:
                cout << "Thank you for using the Animal Shelter Management System.\n";
                return 0;
            default:
                cout << "Invalid Choice. Please select a valid menu option.\n";
        }
    }
}
