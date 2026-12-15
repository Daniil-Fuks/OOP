#include <iostream>
#include <string>
#include <clocale>
#include <Windows.h>




class Book {
public:
	std::string author;
	std::string title;
	unsigned char type;
};


void countBooks(Book** library, int size);
void anotherCountBooks(Book** library, int size);

int main() {

	Book* book_1 = new Book;
	book_1->author = "Fyodor Dostoevsky";
	book_1->title = "Prestuplenie i nakazanie";
	book_1->type = 1;

	Book* book_2 = new Book;
	book_2->author = "Lev Tolstoy";
	book_2->title = "Voina i mir";
	book_2->type = 1;

	Book* book_3 = new Book;
	book_3->author = "Brian Kernighan, Dennis Ritchie";
	book_3->title = "The C Programming Language";
	book_3->type = 2;

	Book* book_4 = new Book;
	book_4->author = "Andrew Tanenbaum";
	book_4->title = "Computer Architecture";
	book_4->type = 2;


	Book** library = new Book* [4];
	library[0] = book_1;
	library[1] = book_2;
	library[2] = book_3;
	library[3] = book_4;

	countBooks(library, 4);
	anotherCountBooks(library, 4);

	for (int i = 0; i < 4; i++) {
		delete library[i];
	}

	delete[] library;
	
	
}

void countBooks(Book** library, int size) {
	int fiction = 0;
	int tech = 0;
	for (int i = 0; i < size; i++) {
		switch (library[i]->type) {
		case 1:
			fiction++;
			break;
		case 2:
			tech++;
			break;
		}
	}
		std::cout << "Fiction books: " << fiction << std::endl;
		std::cout << "Technical books: " << tech << std::endl;

	}

void anotherCountBooks(Book** library, int size) {
	int fiction = 0;
	int tech = 0;
	for (int i = 0; i < size; i++) {
		if (library[i]->type == 1) {
			fiction++;
			continue;
		}
		else if (library[i]->type == 2){
			tech++;
			continue;
		}
	}
	std::cout << std::endl;
	std::cout << "Fiction books: " << fiction << std::endl;
	std::cout << "Technical books: " << tech << std::endl;

}