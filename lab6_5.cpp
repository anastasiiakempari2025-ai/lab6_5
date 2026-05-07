#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

// ================= СЕРВЕРНИЙ КЛАС B (Vect) =================
// Реалізує логіку динамічного масиву
template <class T>
class Vect {
private:
    T* data;         // Вказівник на динамічний масив
    int size;        // Поточна кількість елементів
    int capacity;    // Виділена пам'ять

    void resize() {
        capacity *= 2;
        T* newData = new T[capacity];
        for (int i = 0; i < size; ++i) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }

public:
    Vect(int cap = 5) : size(0), capacity(cap) {
        if (cap <= 0) throw invalid_argument("Capacity must be positive");
        data = new T[capacity]; // Використання операції new
    }

    ~Vect() {
        delete[] data; // Звільнення пам'яті
    }

    void push_back(T value) {
        if (size >= capacity) resize();
        data[size++] = value;
    }

    void remove_at(int index) {
        if (index < 0 || index >= size)
            throw out_of_range("Vect index out of range");
        for (int i = index; i < size - 1; ++i) {
            data[i] = data[i + 1];
        }
        size--;
    }

    T& operator[](int index) {
        if (index < 0 || index >= size)
            throw out_of_range("Vect index out of range");
        return data[index];
    }

    int get_size() const { return size; }
    bool is_empty() const { return size == 0; }
};

// ================= ЦІЛЬОВИЙ КЛАС A (Deque) =================
// Використовує Vect як серверний клас для зберігання даних
template <class T>
class Deque {
private:
    Vect<T> container; // Об'єкт класу B використовується як елемент класу A

public:
    void pushBack(T value) {
        container.push_back(value);
    }

    void pushFront(T value) {
        // Додаємо в кінець і зсуваємо елементи для імітації черги
        container.push_back(value);
        for (int i = container.get_size() - 1; i > 0; --i) {
            T temp = container[i];
            container[i] = container[i - 1];
            container[i - 1] = temp;
        }
    }

    void popFront() {
        if (container.is_empty())
            throw runtime_error("Error: Deque is empty (popFront failed)");
        container.remove_at(0);
    }

    void popBack() {
        if (container.is_empty())
            throw runtime_error("Error: Deque is empty (popBack failed)");
        container.remove_at(container.get_size() - 1);
    }

    void print() {
        if (container.is_empty()) {
            cout << "Deque is currently empty." << endl;
            return;
        }
        cout << "Current Deque: ";
        for (int i = 0; i < container.get_size(); ++i) {
            cout << container[i] << " ";
        }
        cout << endl;
    }
};

// ================= ГОЛОВНА ФУНКЦІЯ =================
int main() {
    // 1. Демонстрація інстанціювання для типів double та string (вимога умови)
    cout << "--- Standard instantiation tests ---" << endl;
    Deque<double> dDouble; dDouble.pushBack(1.1);
    Deque<string> dStr; dStr.pushBack("Test");
    cout << "Double and String deques initialized successfully.\n" << endl;

    // 2. Робота з основним об'єктом через ввід з клавіатури
    Deque<int> myDeque;
    int choice;
    int value;

    cout << "=== Interactive Deque (Variant 12) ===" << endl;

    do {
        cout << "\nMenu:\n1. Push Front\n2. Push Back\n3. Pop Front\n4. Pop Back\n5. Print\n0. Exit\nChoice: ";
        cin >> choice;

        try {
            switch (choice) {
            case 1:
                cout << "Value to push front: "; cin >> value;
                myDeque.pushFront(value);
                break;
            case 2:
                cout << "Value to push back: "; cin >> value;
                myDeque.pushBack(value);
                break;
            case 3:
                myDeque.popFront();
                cout << "Done." << endl;
                break;
            case 4:
                myDeque.popBack();
                cout << "Done." << endl;
                break;
            case 5:
                myDeque.print();
                break;
            case 0:
                cout << "Exiting program." << endl;
                break;
            default:
                cout << "Wrong choice!" << endl;
            }
        }
        catch (const exception& e) {
            // Опрацювання винятків (вимога умови)
            cerr << "\n[EXCEPTION CAUGHT]: " << e.what() << endl;
        }
    } while (choice != 0);

    return 0;
}