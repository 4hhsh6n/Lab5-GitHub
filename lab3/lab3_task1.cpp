#include <iostream>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
 
using namespace std;
 
class Detail;
 
template <typename T, typename... Args>
void addObject(vector<unique_ptr<Detail>>& storage, Args&&... args);
 
// Базовый класс «Деталь».
class Detail {
protected:
    string name;
    double mass;
 
    // Конструкторы защищены: создать объект напрямую из main() нельзя.
    Detail(const string& objectName, double objectMass)
        : name(objectName), mass(objectMass) {}
    Detail(const Detail&) = default;
 
public:
    virtual ~Detail() = default;
 
    virtual void show() const {
        cout << "Тип объекта: деталь" << '\n'
             << "Наименование: " << name << '\n'
             << "Масса: " << mass << " кг" << '\n';
    }
 
    // Шаблонная дружественная функция получает доступ к защищённым конструкторам.
    template <typename T, typename... Args>
    friend void addObject(vector<unique_ptr<Detail>>& storage, Args&&... args);
};
 
// Производный класс «Сборка».
class Assembly : public Detail {
private:
    int partCount;
 
protected:
    Assembly(const string& objectName, double objectMass, int parts)
        : Detail(objectName, objectMass), partCount(parts) {}
    Assembly(const Assembly&) = default;
 
public:
    void show() const override {
        cout << "Тип объекта: сборка" << '\n'
             << "Наименование: " << name << '\n'
             << "Масса: " << mass << " кг" << '\n'
             << "Количество деталей в составе: " << partCount << '\n';
    }
 
    template <typename T, typename... Args>
    friend void addObject(vector<unique_ptr<Detail>>& storage, Args&&... args);
};
 
// Создаёт объект нужного типа и помещает его в общее хранилище.
// Выражение new используется внутри дружественной функции,
// поэтому функция имеет доступ к protected-конструкторам классов.
template <typename T, typename... Args>
void addObject(vector<unique_ptr<Detail>>& storage, Args&&... args) {
    static_assert(is_base_of<Detail, T>::value,
                  "T должен быть классом Detail или его наследником");
 
    unique_ptr<T> object(new T(forward<Args>(args)...));
    storage.push_back(move(object));
}
 
int main() {
    vector<unique_ptr<Detail>> storage;
 
    cout << "СОЗДАНИЕ ОБЪЕКТОВ" << '\n';
    addObject<Detail>(storage, "Вал", 1.8);
    addObject<Assembly>(storage, "Редуктор", 12.5, 8);
    addObject<Detail>(storage, "Шестерня", 0.7);
    addObject<Assembly>(storage, "Приводной узел", 18.2, 12);
    addObject<Detail>(storage, "Ось", 2.1);
 
    cout << "\nОБЪЕКТЫ В ОБЩЕМ ХРАНИЛИЩЕ" << '\n';
    for (size_t i = 0; i < storage.size(); ++i) {
        cout << "\nОбъект " << i + 1 << ':' << '\n';
        storage[i]->show();
    }
 
    cout << "\nКоличество объектов: " << storage.size() << '\n';
    storage.clear(); // unique_ptr автоматически освобождает память объектов.
    cout << "Хранилище очищено, ресурсы освобождены." << '\n';
 
    return 0;
}
