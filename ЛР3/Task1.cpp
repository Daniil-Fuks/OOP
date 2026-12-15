#include <iostream>
#include <string>
#include <vector>

class Part {
public:
  virtual ~Part() = default;

  virtual void print() const { std::cout << "Деталь: " << name << '\n'; }

protected:
  explicit Part(std::string name) : name(std::move(name)) {}
  Part(const Part &) = delete;

  const std::string &getName() const { return name; }

private:
  std::string name;

  template <typename T, typename... Args>
  friend void addToStorage(std::vector<std::unique_ptr<Part>> &storage,
                           Args &&...args);
};

class Assembly : public Part {
public:
  void print() const override {
    std::cout << "Сборка: " << getName() << " (деталей: " << partCount << ")\n";
  }

protected:
  Assembly(std::string name, int partCount)
      : Part(std::move(name)), partCount(partCount) {}
  Assembly(const Assembly &) = delete;

private:
  int partCount;

  template <typename T, typename... Args>
  friend void addToStorage(std::vector<std::unique_ptr<Part>> &storage,
                           Args &&...args);
};

template <typename T, typename... Args>
void addToStorage(std::vector<std::unique_ptr<Part>> &storage, Args &&...args) {
  std::unique_ptr<Part> item(new T(std::forward<Args>(args)...));
  storage.push_back(std::move(item));
}

int main() {
  std::vector<std::unique_ptr<Part>> storage;

  addToStorage<Part>(storage, "Вал");
  addToStorage<Assembly>(storage, "Редуктор", 12);
  addToStorage<Part>(storage, "Шайба");
  addToStorage<Assembly>(storage, "Подшипниковый узел", 5);

  for (const auto &item : storage) {
    item->print();
  }
}
