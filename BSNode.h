#ifndef BSNODE_H
#define BSNODE_H

#include <ostream>

template <typename T>
class BSNode {
    public:
        // Elemento almacenado en el nodo
        T elem;
        // Punteros a los nodos sucesores izquierdo y derecho
        BSNode<T>* left;
        BSNode<T>* right;

        // Constructor: crea un BSNode con el elemento y los sucesores dados
        BSNode(T elem, BSNode<T>* left = nullptr, BSNode<T>* right = nullptr)
            : elem(elem), left(left), right(right) {}

        // Imprime el elemento del nodo
        friend std::ostream& operator<<(std::ostream &out, const BSNode<T> &bsn) {
            out << bsn.elem;
            return out;
        }
};

#endif
