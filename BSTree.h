#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
class BSTree {
    private:
        // Número de elementos almacenados en el ABB
        int nelem;
        // Nodo raíz del ABB
        BSNode<T>* root;

        // Búsqueda recursiva: devuelve el nodo que contiene e o lanza excepción
        BSNode<T>* search(BSNode<T>* n, T e) const {
            if (n == nullptr) {
                throw std::runtime_error("Element not found!");
            } else if (n->elem < e) {
                return search(n->right, e);
            } else if (n->elem > e) {
                return search(n->left, e);
            } else {
                return n;
            }
        }

        // Inserción recursiva ordenada: devuelve la raíz del (sub)árbol modificado
        BSNode<T>* insert(BSNode<T>* n, T e) {
            if (n == nullptr) {
                return new BSNode<T>(e);
            } else if (n->elem == e) {
                throw std::runtime_error("Element already exists!");
            } else if (n->elem < e) {
                n->right = insert(n->right, e);
            } else {
                n->left = insert(n->left, e);
            }
            return n;
        }

        // Recorrido inorden: imprime los elementos de menor a mayor
        void print_inorder(std::ostream &out, BSNode<T>* n) const {
            if (n != nullptr) {
                print_inorder(out, n->left);
                out << n->elem << " ";
                print_inorder(out, n->right);
            }
        }

        // Eliminación recursiva: devuelve la raíz del (sub)árbol modificado
        BSNode<T>* remove(BSNode<T>* n, T e) {
            if (n == nullptr) {
                throw std::runtime_error("Element not found!");
            } else if (n->elem < e) {
                n->right = remove(n->right, e);
            } else if (n->elem > e) {
                n->left = remove(n->left, e);
            } else {
                if (n->left != nullptr && n->right != nullptr) {
                    // Dos sucesores: se reemplaza por el máximo del subárbol izquierdo
                    n->elem = max(n->left);
                    n->left = remove_max(n->left);
                } else {
                    // Un sucesor o ninguno
                    BSNode<T>* old = n;
                    n = (n->left != nullptr) ? n->left : n->right;
                    delete old;
                }
            }
            return n;
        }

        // Devuelve el elemento máximo del (sub)árbol cuya raíz es n
        T max(BSNode<T>* n) const {
            if (n == nullptr) {
                throw std::runtime_error("Element not found!");
            } else if (n->right != nullptr) {
                return max(n->right);
            } else {
                return n->elem;
            }
        }

        // Elimina el nodo de valor máximo del (sub)árbol cuya raíz es n
        BSNode<T>* remove_max(BSNode<T>* n) {
            if (n->right == nullptr) {
                BSNode<T>* left = n->left;
                delete n;
                return left;
            } else {
                n->right = remove_max(n->right);
                return n;
            }
        }

        // Liberación recursiva de la memoria de todos los nodos
        void delete_cascade(BSNode<T>* n) {
            if (n != nullptr) {
                delete_cascade(n->left);
                delete_cascade(n->right);
                delete n;
            }
        }

    public:
        // Crea un ABB vacío
        BSTree() : nelem(0), root(nullptr) {}

        // Destructor: libera todos los nodos
        ~BSTree() {
            delete_cascade(root);
        }

        // Número de elementos del ABB
        int size() const {
            return nelem;
        }

        // Busca y devuelve el elemento e (lanza excepción si no existe)
        T search(T e) const {
            return search(root, e)->elem;
        }

        // Sobrecarga de []: actúa como interfaz de search
        T operator[](T e) const {
            return search(e);
        }

        // Inserta e de forma ordenada (lanza excepción si ya existe)
        void insert(T e) {
            root = insert(root, e);
            nelem++;
        }

        // Elimina e (lanza excepción si no existe)
        void remove(T e) {
            root = remove(root, e);
            nelem--;
        }

        // Imprime el ABB mediante un recorrido inorden
        friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst) {
            bst.print_inorder(out, bst.root);
            return out;
        }
};

#endif
