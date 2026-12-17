#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <clocale>


enum class BookType { Fiction, Technical };

class Book {
    std::string author, title;
    BookType type;
public:
    Book(std::string a, std::string t, BookType ty)
        : author(a), title(t), type(ty) {
        if (author.empty() || title.empty())
            throw std::invalid_argument("Книга без автора или названия");
    }
    std::string getAuthor() const { return author; }
    std::string getTitle()  const { return title; }
    BookType    getType()   const { return type; }
};

void countsSwitch(const std::vector<Book>& lib) {
    int fic = 0, tech = 0;
    for (auto& b : lib) {
        switch (b.getType()) {
        case BookType::Fiction:   fic++;  break;
        case BookType::Technical: tech++; break;
        }
    }
    std::cout << "switch:   художественных = " << fic
        << ", технических = " << tech << '\n';
}

void countsNoSwitch(const std::vector<Book>& lib) {
    std::map<BookType, int> c;
    for (auto& b : lib) c[b.getType()]++;
    std::cout << "без switch: художественных = " << c[BookType::Fiction]
        << ", технических = " << c[BookType::Technical] << '\n';
}

int main() {
setlocale(LC_ALL, "");
std::vector<Book> lib;
    lib.push_back(Book("Пушкин", "Евгений Онегин", BookType::Fiction));
    lib.push_back(Book("Толстой", "Война и мир", BookType::Fiction));
    lib.push_back(Book("Страуструп", "Язык C++", BookType::Technical));
    lib.push_back(Book("Кнут", "Искусство программирования", BookType::Technical));


    try { lib.push_back(Book("", "Без автора", BookType::Fiction)); }
    catch (std::exception& e) { std::cout << "Отклонено: " << e.what() << '\n'; }


    countsSwitch(lib);
    countsNoSwitch(lib);

    return 0;   
}
