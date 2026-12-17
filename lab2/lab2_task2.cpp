#include <iostream>
#include <string>
using namespace std;

// Базовый класс 1 публикации
class Publication {
protected:
    string title;       
    float price;        

public:
    Publication() : title(""), price(0.0f) {}
    virtual ~Publication() {}

    virtual void getdata() {
        cout << "Введите название: ";
        getline(cin >> ws, title);
        cout << "Введите цену: ";
        cin >> price;
    }

    virtual void putdata() const {
        cout << "Название: " << title << endl;
        cout << "Цена: " << price << " руб." << endl;
    }
};


// Базовый класс 2 продажи
class Sales {
protected:
    float sales[3];   

public:
    Sales() {
        for (int i = 0; i < 3; i++) {
            sales[i] = 0.0f;
        }
    }
    virtual ~Sales() {}

    virtual void getdata() {
        cout << "Ввод данных о продажах" << endl;
        for (int i = 0; i < 3; i++) {
            cout << "Введите общую стоимость продаж за " << (i + 1) << "-й месяц: ";
            cin >> sales[i];
        }
    }

    virtual void putdata() const {
        cout << "Данные о продажах" << endl;
        for (int i = 0; i < 3; i++) {
            cout << "Продажи за " << (i + 1) << "-й месяц: " << sales[i] << " руб." << endl;
        }
    }
};

// Класс Книга Наследует Publication и Sales

class Book : public Publication, public Sales {
private:
    int pages;          

public:
    Book() : Publication(), Sales(), pages(0) {}

    void getdata() override {
        cout << "\nВВОД ДАННЫХ КНИГИ" << endl;
        Publication::getdata();  
        cout << "Введите количество страниц: ";
        cin >> pages;
        
        Sales::getdata();        
    }

    void putdata() const override {
        cout << "\nДАННЫЕ КНИГИ" << endl;
        Publication::putdata();  
        cout << "Страниц: " << pages << endl;
        
        Sales::putdata();        
    }
};

// Класс Аудиокнига НаследуетPublication и Sales
class Type : public Publication, public Sales {
private:
    
    float minutes;    

public:
    Type() : Publication(), Sales(), minutes(0.0f) {}

    void getdata() override {
        cout << "\nВВОД ДАННЫХ АУДИОКНИГИ" << endl;
        Publication::getdata();  
        cout << "Введите время записи (в минутах): ";
        cin >> minutes;
        
        Sales::getdata();        
    }

    void putdata() const override {
        cout << "\nДАННЫЕ АУДИОКНИГИ" << endl;
        Publication::putdata();  
        cout << "Время записи: " << minutes << " мин." << endl;
        
        Sales::putdata();        
    }
};


// Главная функция
int main() {
    Book book;
    book.getdata();

    Type audio;
    audio.getdata();

    book.putdata();
    audio.putdata();

    cout << "\n\nПРОВЕРКА ПОЛИМОРФИЗМА" << endl;
    Publication* p1 = &book;
    Publication* p2 = &audio;
    
    p1->putdata(); 
    p2->putdata();

    return 0;
}
