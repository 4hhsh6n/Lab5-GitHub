#include <iostream>
#include <clocale>

int main() {
setlocale(LC_ALL, "");

    double* arr = new double[10] {1.5, 2.5, 3.5, 4.5, 5.5,
        6.5, 7.5, 8.5, 9.5, 10.5};

    double* begin = arr;        
    double* end = arr + 10;   

    for (double* it = begin; it != end; ++it) {
        std::cout << *it
            << " | адрес = " << (void*)it
            << " | смещение = " << (it - begin) << " эл."
            << " = " << ((char*)it - (char*)begin) << " байт\n";
    }

    delete[] arr;
    arr = nullptr;   

    return 0;
}
