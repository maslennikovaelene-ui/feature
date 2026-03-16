#include <iostream>
#include <string>
using namespace std;


// Абстрактные продукты (семейство UI-элементов)
class Button {
public:
    virtual std::string render() = 0;
    virtual std::string interact() = 0;
};

class ScrollBar {
public:
    virtual std::string render() = 0;
};

class CheckBox {
public:
    virtual std::string render() = 0;
};

// Конкретные продукты для Windows
class WinButton : public Button {
public:
    std::string render() override { return "Windows Кнопка"; }
    std::string interact()  { return "Клик по кнопке в винде!!!"; }
};

class WinScrollBar : public ScrollBar {
public:
    std::string render() override { return "Windows Скроллбар"; }

};


class WinCheckBox : public CheckBox {
public:
    std::string render() override { return "Window Чекбокс"; }

};

// Конкретные продукты для macOS
class MacButton : public Button {
public:
    std::string render() override { return "macOS Кнопка"; }
    std::string interact() { return "Клик по кнопке в маке!!!"; }
};

class MacScrollBar : public ScrollBar {
public:
    std::string render() override { return "macOS Скроллбар"; }
};

class MacCheckBox : public CheckBox {
public:
    std::string render() override { return "МАк чек бокс"; }

};

class LinuxButton : public Button {
public:
    std::string render() override { return "Linux Кнопка"; }
    std::string interact() { return "Клик по кнопке в линуксе!!!"; }
};

class LinuxScrollBar : public ScrollBar {
public:
    std::string render() override { return "Linux Скроллбар"; }
};

class LinuxCheckBox : public CheckBox {
public:
    std::string render() override { return "Линукс чекбокс"; }

};

// Абстрактная фабрика
class UIFactory {
public:
    virtual Button* createButton() = 0;
    virtual ScrollBar* createScrollBar() = 0;
    virtual CheckBox* createCheckBox() = 0;
};

// Конкретные фабрики
class WinFactory : public UIFactory {
public:
    Button* createButton() override { return new WinButton(); }
    ScrollBar* createScrollBar() override { return new WinScrollBar(); }
    CheckBox* createCheckBox() override { return new WinCheckBox(); }
};

class MacFactory : public UIFactory {
public:
    Button* createButton() override { return new MacButton(); }
    ScrollBar* createScrollBar() override { return new MacScrollBar(); }
    CheckBox* createCheckBox() override { return new MacCheckBox(); }
};

class LinuxFactory : public UIFactory {
public:
    Button* createButton() override { return new LinuxButton(); }
    ScrollBar* createScrollBar() override { return new LinuxScrollBar(); }
    CheckBox* createCheckBox() override { return new LinuxCheckBox(); }
};

/*
почему Abstract Factory лучше отдельных factory
Abstract Factory
Принцип работы :

Определение семейств продуктов
Создание абстрактных интерфейсов
Реализация конкретных продуктов
Абстрактная фабрика
 Клиентский код

Преимущества:
гарантирует совместимость продуктов одной «семьи»
скрывает конкретные классы и инкапсулирует создание
позволяет переключать «окружение»  одной точкой
упрощает тестирование

*/

UIFactory* getFactory() {
    string factory_user = "";
    cout << "Выберите ос: " << endl;
    cin >> factory_user;
    if (factory_user == "win") {
        return new WinFactory();
    }
    else if (factory_user == "mac") {
        return new MacFactory();
    }
    else if (factory_user == "Linux") {
        return new LinuxFactory();
    }
    return nullptr;

}

int main() {
    setlocale(LC_ALL, "RU");
    // Выбираем фабрику по платформе
    UIFactory* factory = getFactory(); 
    if (factory != nullptr) {
        Button* btn = factory->createButton();
        ScrollBar* sb = factory->createScrollBar();
        std::cout << btn->render() << " и " << sb->render() << std::endl;  // Вывод: Windows Кнопка и Windows Скроллбар
        std::cout << btn->interact() << std::endl;
        delete btn; delete sb; delete factory;

    }
    
    UIFactory* factory1 = getFactory();
    if (factory != nullptr) {
        Button* btn1 = factory1->createButton();
        ScrollBar* sb1 = factory1->createScrollBar();
        CheckBox* ch1 = factory1->createCheckBox();
        std::cout << btn1->render() << " и " << sb1->render() << " and " << ch1->render() << std::endl;
        std::cout << btn1->interact() << std::endl;
        delete btn1; delete sb1; delete factory1;

    }
   

}
