#include <iostream>
#include <string>
using namespace std;

// Базовый класс издание для книги или аудиозаписи
class Publication {
protected:              
    string title;       
    float price;       

public:
    Publication() : title(""), price(0.0f) {}
    virtual ~Publication() {}

    // виртуальные методы - переопределяются в наследниках
    virtual void getdata() {
        cout << "Введите название: ";
        cin.ignore();             
getline(cin >> ws, title);
        cout << "Введите цену: ";
        cin >> price;
    }

    virtual void putdata() const {
        cout << "Название: " << title << endl;
        cout << "Цена: "     << price << " руб." << endl;
    }
};

// Класс "книга" наследуется от Publication
class Book : public Publication {
private:
    int pages;                  // количество страниц

public:
    Book() : pages(0) {}

    void getdata() override {
        Publication::getdata();  // сначала данные базового класса
        cout << "Введите количество страниц: ";
        cin >> pages;
    }

    void putdata() const override {
        Publication::putdata();
        cout << "Страниц: " << pages << endl;
    }
};

// Класс аудиозапись  тоже наследник Publication
class Type : public Publication {
private:
    float minutes;              // время записи в минутах

public:
    Type() : minutes(0.0f) {}

    void getdata() override {
        Publication::getdata();
        cout << "Введите время записи (в минутах): ";
        cin >> minutes;
    }

    void putdata() const override {
        Publication::putdata();
        cout << "Время записи: " << minutes << " мин." << endl;
    }
};

int main() {
    cout << "ВВОД ДАННЫХ О КНИГЕ" << endl;
    Book  book;
    book.getdata();

    cout << "\nВВОД ДАННЫХ ОБ АУДИОЗАПИСИ" << endl;
    Type  audio;
    audio.getdata();

    cout << "\nВЫВОД ДАННЫХ" << endl;
    cout << "\nКнига" << endl;
    book.putdata();

    cout << "\nАудиозапись" << endl;
    audio.putdata();

    // демонстрация полиморфизма через указатель базового класса
    cout << "\nПОЛИМОРФИЗМ" << endl;
    Publication* p = &book;
    p->putdata();               // вызовется Book::putdata()

    p = &audio;
    p->putdata();               // вызовется Type::putdata()

    return 0;
}
