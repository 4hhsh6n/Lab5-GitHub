#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
 
#ifdef _WIN32
#include <windows.h>
#endif
#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif
 
using namespace std;
 
// Базовый абстрактный класс «Средство передвижения».
class Vehicle {
private:
    static int aliveCount; // счётчик существующих объектов
 
protected:
    string model;
    int maxSpeed;
 
public:
    Vehicle(const string& vehicleModel, int speed)
        : model(vehicleModel), maxSpeed(speed) {
        if (speed <= 0)
            throw invalid_argument("скорость должна быть положительной");
        ++aliveCount;
    }
    Vehicle(const Vehicle&) = delete;
    Vehicle& operator=(const Vehicle&) = delete;
 
    // Виртуальный деструктор: корректное удаление через указатель на базу.
    virtual ~Vehicle() { --aliveCount; }
 
    virtual void show() const = 0;
 
    static int alive() { return aliveCount; }
};
 
int Vehicle::aliveCount = 0;
 
class Bicycle : public Vehicle {
private:
    int gears;
 
public:
    Bicycle(const string& vehicleModel, int speed, int gearCount)
        : Vehicle(vehicleModel, speed), gears(gearCount) {}
 
    void show() const override {
        cout << "Велосипед: " << model << ", скорость " << maxSpeed
             << " км/ч, передач: " << gears << '\n';
    }
};
 
class Car : public Vehicle {
private:
    int seats;
 
public:
    Car(const string& vehicleModel, int speed, int seatCount)
        : Vehicle(vehicleModel, speed), seats(seatCount) {}
 
    void show() const override {
        cout << "Автомобиль: " << model << ", скорость " << maxSpeed
             << " км/ч, мест: " << seats << '\n';
    }
};
 
class Truck : public Vehicle {
private:
    double cargo; // масса груза в кузове, т
 
public:
    Truck(const string& vehicleModel, int speed, double cargoMass)
        : Vehicle(vehicleModel, speed), cargo(cargoMass) {
        if (cargoMass < 0)
            throw invalid_argument("масса груза не может быть отрицательной");
    }
 
    // Нельзя выгрузить больше, чем есть: остаток стал бы отрицательным.
    void unload(double mass) {
        if (mass < 0)
            throw invalid_argument("масса выгрузки не может быть отрицательной");
        if (mass > cargo)
            throw underflow_error("масса груза не может стать отрицательной");
        cargo -= mass;
    }
 
    void show() const override {
        cout << "Грузовик: " << model << ", скорость " << maxSpeed
             << " км/ч, груз: " << cargo << " т\n";
    }
};
 
// Шаблонный массив указателей на объекты произвольного класса.
// Массив владеет объектами и сам освобождает память.
template <typename T>
class PointerArray {
private:
    T** items;
    size_t capacity;
    size_t count;
 
    void check(size_t index) const {
        if (index >= count)
            throw out_of_range("нет элемента с индексом " + to_string(index));
    }
 
public:
    explicit PointerArray(size_t maxSize)
        : items(new T*[maxSize]{}), capacity(maxSize), count(0) {}
 
    // Копирование запрещено, чтобы объекты не удалялись дважды.
    PointerArray(const PointerArray&) = delete;
    PointerArray& operator=(const PointerArray&) = delete;
 
    ~PointerArray() {
        for (size_t i = 0; i < count; ++i)
            delete items[i];
        delete[] items;
    }
 
    // Принимает во владение объект, созданный оператором new.
    void add(T* object) {
        if (object == nullptr)
            throw invalid_argument("передан нулевой указатель");
        if (count == capacity) {
            delete object; // иначе объект был бы потерян (утечка)
            throw length_error("массив заполнен");
        }
        items[count++] = object;
    }
 
    T* operator[](size_t index) {
        check(index);
        return items[index];
    }
 
    const T* operator[](size_t index) const {
        check(index);
        return items[index];
    }
 
    size_t size() const { return count; }
};
 
// Вывод через константную ссылку вызывает const-версию operator[].
void showAll(const PointerArray<Vehicle>& vehicles) {
    for (size_t i = 0; i < vehicles.size(); ++i) {
        cout << '[' << i << "] ";
        vehicles[i]->show();
    }
}
 
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
 
    { // при выходе из блока вызываются деструкторы массивов
        cout << "=== PointerArray<Vehicle> ===\n";
        PointerArray<Vehicle> garage(3);
        garage.add(new Bicycle("Stels Navigator", 30, 21));
        garage.add(new Car("Lada Vesta", 180, 5));
        garage.add(new Truck("КамАЗ-5490", 110, 12.5));
        showAll(garage);
 
        cout << "\n=== PointerArray<Truck> ===\n";
        PointerArray<Truck> trucks(2);
        trucks.add(new Truck("ГАЗон NEXT", 105, 4));
        trucks.add(new Truck("МАЗ-6312", 100, 8));
        trucks[0]->unload(1.5); // доступ к методу Truck через []
        for (size_t i = 0; i < trucks.size(); ++i)
            trucks[i]->show();
 
        cout << "\n=== PointerArray<string> ===\n";
        PointerArray<string> drivers(2);
        drivers.add(new string("Иванов"));
        drivers.add(new string("Петров"));
        *drivers[1] = "Сидоров"; // изменение объекта через []
        for (size_t i = 0; i < drivers.size(); ++i)
            cout << "Водитель: " << *drivers[i] << '\n';
 
        cout << "\n=== Обработка исключений ===\n";
        try {
            garage[10]->show();
        } catch (const out_of_range& e) {
            cout << "out_of_range: " << e.what() << '\n';
        }
 
        try {
            trucks[1]->unload(20);
        } catch (const underflow_error& e) {
            cout << "underflow_error: " << e.what() << '\n';
        }
 
        try {
            garage.add(new Car("Москвич 3", 195, 5));
        } catch (const length_error& e) {
            cout << "length_error: " << e.what() << '\n';
        }
 
        cout << "\nОбъектов Vehicle в памяти: " << Vehicle::alive() << '\n';
    }
 
    cout << "После освобождения памяти: " << Vehicle::alive() << '\n';
    return 0;
}
