#include <clocale>
#include <iostream>
#include <string>

using namespace std;

class Publication {
protected:
  string name = "";
  float price = 0;

public:
  virtual ~Publication() = default;

  virtual void getdata() {
    cout << "Enter name of book: ";
    getline(cin >> ws, name);

    cout << "Enter price: ";
    cin >> price;
  }

  virtual void putdata() const {
    cout << "Name: " << name;
    cout << "\nPrice: " << price;
  }
};

class Sales {
protected:
  float sales[3]{0, 0, 0};

public:
  virtual ~Sales() = default;

  virtual void getdata() {
    for (int i = 0; i < 3; i++) {
      cout << "Enter the value of books sold for the " << i + 1 << " month: ";
      cin >> sales[i];
    }
  }

  virtual void putdata() const {
    for (int i = 0; i < 3; i++) {
      cout << "\nSales for " << i + 1 << " month: " << sales[i];
    }
  }
};

class Book : public Publication, public Sales {
private:
  int count_of_page = 0;

public:
  void getdata() override {
    Publication::getdata();

    cout << "Enter numbers of page: ";
    cin >> count_of_page;

    Sales::getdata();
  }

  void putdata() const override {
    Publication::putdata();

    cout << "\nNumbers of page: " << count_of_page;

    Sales::putdata();
  }
};

class Type : public Publication, public Sales {
private:
  int duration = 0;

public:
  void getdata() override {
    Publication::getdata();

    cout << "Enter duration of audiobook (minutes): ";
    cin >> duration;

    Sales::getdata();
  }

  void putdata() const override {
    Publication::putdata();
    cout << "\nDuration of audiobook: " << duration;

    Sales::putdata();
  }
};

int main() {
  Book book;
  Type audiobook;
  book.getdata();
  printf("\n");
  audiobook.getdata();
  printf("\n\n");
  book.putdata();
  printf("\n\n");
  audiobook.putdata();
}
