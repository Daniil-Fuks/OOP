#include <iostream>
#include <random>
#include <vector>

class Base {
public:
  virtual ~Base() = default;

  virtual void print() const {
    std::cout << "Base: вызван метод базового класса\n";
  }

  virtual std::unique_ptr<Base> clone() const {
    return std::unique_ptr<Base>(new Base(*this));
  }
};

class Derived : public Base {
public:
  void print() const override {
    std::cout << "Derived: вызван метод производного класса\n";
  }

  std::unique_ptr<Base> clone() const override {
    return std::unique_ptr<Base>(new Derived(*this));
  }
};

void add(std::vector<std::unique_ptr<Base>> &storage, const Base &object) {
  // Виртуальный clone сохраняет тип объекта при копировании.
  storage.push_back(object.clone());
}

int main() {
  std::vector<std::unique_ptr<Base>> storage;
  std::mt19937 generator(std::random_device{}());
  std::uniform_int_distribution<int> randomNumber(0, 99);

  for (int i = 0; i < 10; ++i) {
    if (randomNumber(generator) % 2 == 0) {
      Base object;
      add(storage, object);
    } else {
      Derived object;
      add(storage, object);
    }
  }

  for (const auto &object : storage) {
    object->print();
  }
}
