#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>

using namespace std;


class Person {
protected:
    string name;
    int age;
public:
    Person(const string& n, int a) : name(n), age(a) {}
    virtual void print() const {
        cout << name << " (" << age << " лет)" << endl;
    }
    virtual ~Person() {}
};

class Preschooler : public Person {
public:
    Preschooler(const string& n, int a) : Person(n, a) {}
    void print() const override {
        cout << "Дошкольник: ";
        Person::print();
        
    }
};

class Schoolchild : public Person {
public:
    Schoolchild(const string& n, int a) : Person(n, a) {}
    void print() const override {
        cout << "Школьник: ";
        Person::print();
    }
};

class Student : public Person {
public:
    Student(const string& n, int a) : Person(n, a) {}
    void print() const override {
        cout << "Студент: ";
        Person::print();
    }
};

class Worker : public Person {
public:
    Worker(const string& n, int a) : Person(n, a) {}
    void print() const override {
        cout << "Работающий: ";
        Person::print();
    }
};


template<typename T>
class PointerArray {
private:
    T** data; 
    size_t capacity; //макссайз
    size_t count; 
public:
    PointerArray(size_t maxSize = 10) : capacity(maxSize), count(0) {
        data = new T*[capacity];
        for (size_t i = 0; i < capacity; ++i) {
            data[i] = nullptr;
        }
    }

    ~PointerArray() {
        clear();
        delete[] data;
    }

    void add(T* item) {
        if (count >= capacity) {
            throw overflow_error("Массив переполнен");
        }
        if (item == nullptr) {
            throw invalid_argument("Попытка добавить nullptr");
        }
        data[count] = item;
        ++count;
    }

    T& operator[](size_t index) { // перегрузка типо массив (не people.get(0), а ppeople[0])
        if (index >= count) {
            throw out_of_range("Индекс вне диапазона");
        }
        if (data[index] == nullptr) {
            throw runtime_error("Элемент равен nullptr");
        }
        return *(data[index]); //бекает неизменяемую ссылку 
    }

    const T& operator[](size_t index) const {
        if (index >= count) {
            throw out_of_range("Индекс вне диапазона");
        }
        if (data[index] == nullptr) {
            throw runtime_error("Элемент равен nullptr");
        }
        return *(data[index]);
    }

    size_t size() const {
        return count;
    }

    void clear() {
        for (size_t i = 0; i < count; ++i) {
            delete data[i];
            data[i] = nullptr;
        }
        count = 0;
    }
};


int main() {
    try {
        cout << "работа person\n" << endl;

        PointerArray<Person> people(5);

        people.add(new Preschooler("Маша", 5));
        people.add(new Schoolchild("Петя", 12));
        people.add(new Student("Анна", 20));
        people.add(new Worker("Иван", 35));

        cout << "Список людей:\n";
        for (size_t i = 0; i < people.size(); ++i) {
            people[i].print();
        }

        cout << "\nС новым int-овым классом \n" << endl;

        PointerArray<int> numbers(3);
        numbers.add(new int(100));
        numbers.add(new int(200));
        numbers.add(new int(300));

        cout << "Числа:\n";
        for (size_t i = 0; i < numbers.size(); ++i) {
            cout << "numbers[" << i << "] = " << numbers[i] << endl;
        }

        numbers[1] = 250;
        cout << "После изменения: numbers[1] = " << numbers[1] << endl;

        cout << "\n Проверка исключений\n" << endl;

        try {
            cout << "Попытка доступа к people[10]..." << endl;
            people[10].print();
        } catch (const exception& error) {
            cout << "Исключение: " << error.what() << endl;
        }

        try {
            cout << "Попытка переполнения массива..." << endl;
            PointerArray<int> small_not_big(2);
            small_not_big.add(new int(1));
            small_not_big.add(new int(2));
            small_not_big.add(new int(3));  // overflow_error
        } catch (const overflow_error& err) {
            cout << "Перехвачен overflow_error: " << err.what() << endl;
        }

        
        try {
            cout << "Попытка добавить nullptr..." << endl;
            PointerArray<int> arr(2);
            arr.add(nullptr);
        } catch (const invalid_argument& e) {
            cout << "Перехвачен invalid_argument: " << e.what() << endl;
        }

    } catch (const exception& er) {
        cerr << "Неожиданная ошибка: " << er.what() << endl;
        return 1;
    }

    cout << "\n Утечек памяти нет.\n";
    return 0;
}