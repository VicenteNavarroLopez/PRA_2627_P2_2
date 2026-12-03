#include <ostream>
#include <stdexcept>
#include "List.h"
#include "Node.h"

template <typename T>
class ListLinked : public List<T> {

    private:

        Node<T>* first;
        int n;

    public:

        ListLinked();
        ~ListLinked();

        T operator [](int pos);

		
		template <typename U>
		friend std::ostream& operator <<(std::ostream &out, ListLinked<U> &List);

		
		template <typename U>
		friend ListLinked<U> operator +(ListLinked<U> &I1, U n2);


        void insert(int pos, T e);
		void append(T e);
		void prepend(T e);

		T remove(int pos);
		T get(int pos);

		int search(T e);
		bool empty();
		int size();
};

template <typename T>
ListLinked<T>::ListLinked() : first(nullptr), n(0) {}

template <typename T>
ListLinked<T>::~ListLinked() {

   
    while(first != nullptr) {

        Node<T>* aux = first -> next;
        delete first;
        first = aux;
    }
}

template <typename T>
T ListLinked<T>::operator[](int pos) {

   
    Node<T>* actual = first;

	if (pos < 0 || pos > n - 1) throw std::out_of_range("Posición invalida! \n");

	else {
        for (int i = 0; i < pos; i++) actual = actual -> next;
        return actual -> data;
    }
}

template <typename T>
std::ostream& operator <<(std::ostream &out, ListLinked<T> &List) {

	out << "=================" << std::endl;
    if (List.n == 0) out << "Lista vacia." << std::endl;
    else {
		out << "Lista: [";
        Node<T>* actual = List.first; 
		while (actual != nullptr) { out << actual -> data; if (actual -> next != nullptr) out << ", "; else out << "]" << std::endl; actual = actual -> next; }
	}
	out << "=================" << std::endl;

	return out;
}

template <typename T>
void ListLinked<T>::insert(int pos, T e) {

	
	if (pos < 0|| pos > n) throw std::out_of_range("Posición inválida! \n");

    
    Node<T>* nuevo_nodo = new Node<T>(e);

   
    if (pos == 0) { prepend(e); return; }

   
    Node<T>* actual = first;

    
    for (int i = 0; i < pos - 1; i++) actual = actual -> next;

    
    Node<T>* aux = actual -> next;
    actual -> next = nuevo_nodo;
    nuevo_nodo -> next = aux;

	
    n++;
}

template <typename T>
void ListLinked<T>::append(T e) {

    
    Node<T>* nuevo_nodo = new Node<T>(e);

    
    if (first == nullptr) {
        first = nuevo_nodo;
        n++;
    return;
    }

    
    Node<T>* actual = first;

   
    while (actual -> next != nullptr) actual = actual -> next;

    
    actual -> next = nuevo_nodo;

	
	n++;
}

template <typename T>
void ListLinked<T>::prepend(T e) {

    
    Node<T>* nuevo_nodo = new Node<T>(e);

	
    nuevo_nodo -> next = first;
	first = nuevo_nodo;

	
	n++;
}

template <typename T>
T ListLinked<T>::remove(int pos) {

	
	if (pos < 0 || pos >= n) throw std::out_of_range("Posición inválida! \n");

   
    if (pos == 0) {

        Node<T>* aux = first;

        T dato = aux -> data;
        first = first -> next;

        delete aux;
        n--;

        return dato;
    }


   
    Node<T>* actual = first;

   
    for (int i = 0; i < pos - 1; i++) actual = actual -> next;

   
    T dato = actual -> next -> data;

  
    Node<T>* aux = actual -> next;
    actual -> next = aux -> next;
    delete aux;
    aux = nullptr;


	n--;
	return dato;
}

template <typename T>
T ListLinked<T>::get(int pos) {

	
	if (pos < 0 || pos >= size()) throw std::out_of_range("Posición inválida! \n");

   
    Node<T>* actual = first;

   
    for (int i = 0; i < pos - 1; i++) actual = actual -> next;

	return actual -> next -> data;
}

template <typename T>
int ListLinked<T>::search(T e) {

 
    Node<T>* actual = first;

	
    int i = 0;
	while (actual != nullptr) { if (actual -> data == e) return i; actual = actual -> next; i++;}

	
	return -1;
}

template <typename T>
bool ListLinked<T>::empty() { return n == 0; }

template <typename T>
int ListLinked<T>::size() { return n; }



template <typename T>
ListLinked<T> operator +(ListLinked<T> &I1, T n2) {
    
    ListLinked<T> result;

    
    Node<T>* actual = I1.first;
    while (actual != nullptr) {
	result.append(actual->data);
	actual = actual->next;
    }

   
    result.append(n2);

    return result;
}
