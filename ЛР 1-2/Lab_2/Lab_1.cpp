#include <clocale>
#include <iostream>
#include <string>


using namespace std;

class Publication {
protected:
  string name;
  float price;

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

class Book : public Publication {
private:
  int count_of_page;

public:
  void getdata() override {
    Publication::getdata();

    cout << "Enter numbers of page: ";
    cin >> count_of_page;
  }

  void putdata() const override {
    Publication::putdata();

    cout << "\nNumbers of page: " << count_of_page;
  }
};

class Type : public Publication {
private:
  int duration;

public:
  void getdata() override {
    Publication::getdata();

    cout << "Enter duration of audiobook (minutes): ";
    cin >> duration;
  }

  void putdata() const override {
    Publication::putdata();
    cout << "\nDuration of audiobook: " << duration;
  }
};

int main() {
  Book book;
  Type audiobook;

  book.getdata();
  printf("\n");

  audiobook.getdata();

  printf("\n------------------------------------\n\n");
  book.putdata();
  printf("\n\n");
  audiobook.putdata();
}
