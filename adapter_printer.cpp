#include <iostream>
#include <string>
using namespace std;

// Целевой интерфейс (новый ПК ожидает USB)
class USBPrinter {
public:
    virtual std::string printUSB(const std::string& data, const int& quality) = 0;
};

class USBScaner {
public:
    virtual std::string scanUSB(const int & quality) = 0;
};

// Старый принтер с LPT-портом (несовместимый)
class OldLPTPrinter {
public:
    std::string printLPT(const std::string& data) {
        return "Старый принтер печатает по LPT: " + data;
    }
};

class OldLPTScaner {
public:
    std::string scanLPT() {
        return "Старый сканер сканирует по LPT ";
    }
};


// Адаптер: Оборачивает старый принтер для USB-интерфейса
class LPTToUSBAdapter : public USBPrinter, public USBScaner {
private:
    OldLPTPrinter* oldPrinter;
    OldLPTScaner* oldScaner;
public:
    LPTToUSBAdapter(OldLPTPrinter* p, OldLPTScaner* s) : oldPrinter(p), oldScaner(s) {}
    std::string printUSB(const std::string& data, const int& quality) override {
        // Адаптируем вызов
        return oldPrinter->printLPT(data + " (адаптировано для USB)" + " с качеством "+ to_string(quality));
    }
    string scanUSB(const int& quality) override {
        return (oldScaner->scanLPT() + "(Адаптированно под USB)" + " с качеством " + to_string(quality));
    }
};
/*
Adapter лучше изменения старого класса

*/
int main() {
    setlocale(LC_ALL, "RU");
    OldLPTPrinter oldPrinter;
    OldLPTScaner oldScaner;
    LPTToUSBAdapter* adapter = new LPTToUSBAdapter(&oldPrinter, &oldScaner);
    std::cout << adapter->printUSB("Документ", 320) << std::endl;  // Вывод: Старый принтер печатает по LPT: Документ (адаптировано для USB)
    std::cout << adapter->scanUSB(450) << std::endl;
    delete adapter;
    return 0;
}