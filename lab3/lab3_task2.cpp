#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <vector>
 
using namespace std;
 
// Базовый полиморфный класс.
class Base {
protected:
    string name;
    int value;
 
public:
    Base(const string& objectName, int objectValue)
        : name(objectName), value(objectValue) {}
    Base(const Base&) = default;
    virtual ~Base() = default;
 
    virtual void show() const {
        cout << "Тип объекта: Base" << '\n'
             << "Наименование: " << name << '\n'
             << "Значение: " << value << '\n';
    }
 
    // Виртуальное копирование сохраняет фактический тип объекта.
    virtual unique_ptr<Base> clone() const {
        return unique_ptr<Base>(new Base(*this));
    }
};
 
// Производный класс с дополнительным полем.
class Derived : public Base {
private:
    int level;
 
public:
    Derived(const string& objectName, int objectValue, int objectLevel)
        : Base(objectName, objectValue), level(objectLevel) {}
    Derived(const Derived&) = default;
 
    void show() const override {
        cout << "Тип объекта: Derived" << '\n'
             << "Наименование: " << name << '\n'
             << "Значение: " << value << '\n'
             << "Уровень: " << level << '\n';
    }
 
    unique_ptr<Base> clone() const override {
        return unique_ptr<Base>(new Derived(*this));
    }
};
 
// Добавляет в хранилище копию объекта, не теряя его динамический тип.
void add(const Base& source, vector<unique_ptr<Base>>& storage) {
    storage.push_back(source.clone());
}
 
int main() {
    vector<unique_ptr<Base>> storage;
    random_device randomDevice;
    mt19937 generator(randomDevice());
    uniform_int_distribution<int> typeDistribution(0, 1);
    uniform_int_distribution<int> valueDistribution(10, 99);
    uniform_int_distribution<int> levelDistribution(1, 5);
 
    const int objectCount = 8;
    cout << "СЛУЧАЙНОЕ СОЗДАНИЕ ОБЪЕКТОВ" << '\n';
 
    for (int i = 0; i < objectCount; ++i) {
        string objectName = "Объект " + to_string(i + 1);
        int objectValue = valueDistribution(generator);
 
        if (typeDistribution(generator) == 0) {
            Base object(objectName, objectValue);
            add(object, storage); // В хранилище попадает копия объекта Base.
        } else {
            Derived object(objectName, objectValue, levelDistribution(generator));
            add(object, storage); // Копия Derived сохраняет производный тип.
        }
    }
 
    cout << "\nПОЛИМОРФНЫЙ ВЫВОД ИЗ ХРАНИЛИЩА" << '\n';
    for (size_t i = 0; i < storage.size(); ++i) {
        cout << "\nОбъект " << i + 1 << ':' << '\n';
        storage[i]->show();
    }
 
    cout << "\nКоличество объектов в хранилище: " << storage.size() << '\n';
    storage.clear(); // Удаление всех копий и освобождение ресурсов.
    cout << "Хранилище очищено, ресурсы освобождены." << '\n';
 
    return 0;
}
