#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class ProgramError {
public:
    virtual const char* message() const = 0;
    virtual ~ProgramError() = default;
};

class PrivilegeError : public ProgramError {
public:
    const char* message() const override {
        return "Недостаточно привилегий";
    }
};

class ConversionError : public ProgramError {
public:
    const char* message() const override {
        return "Ошибка преобразования";
    }
};

class ValueError : public ConversionError {
public:
    const char* message() const override {
        return "Невозможно преобразовать значение";
    }
};

class InterfaceError : public ConversionError {
public:
    const char* message() const override {
        return "Невозможно привести к интерфейсу";
    }
};

template <typename T>
class PointerArray {
    std::vector<T*> items;

public:
    void add(T& object) {
        items.push_back(&object);
    }

    int size() const {
        return static_cast<int>(items.size());
    }

    T* operator[](int index) const {
        if (index < 0 || index >= size())
            throw std::out_of_range("Индекс за пределами массива");
        return items[index];
    }
};

double squareRoot(double value) {
    if (value < 0)
        throw std::domain_error("Аргумент квадратного корня должен быть неотрицательным");
    return std::sqrt(value);
}

int main() {
    PrivilegeError privilege;
    ConversionError conversion;
    ValueError value;
    InterfaceError interfaceError;

    PointerArray<ProgramError> errors;
    errors.add(privilege);
    errors.add(conversion);
    errors.add(value);
    errors.add(interfaceError);

    for (int i = 0; i < errors.size(); ++i)
        std::cout << errors[i]->message() << '\n';

    std::string name = "Журнал ошибок";
    PointerArray<std::string> names;
    names.add(name);
    std::cout << *names[0] << '\n';

    for (int index : {-1, errors.size()}) {
        try {
            std::cout << errors[index]->message() << '\n';
        } catch (const std::out_of_range& error) {
            std::cout << index << ": " << error.what() << '\n';
        }
    }

    std::cout << "\nПроверка квадратного корня\n";
    for (double number : {9.0, -4.0, 0.0}) {
        try {
            double result = squareRoot(number);
            std::cout << "sqrt(" << number << ") = " << result << '\n';
        } catch (const std::domain_error& error) {
            std::cout << "sqrt(" << number << "): " << error.what() << '\n';
        }
    }
}
