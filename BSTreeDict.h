#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict : public Dict<V> {
    private:
        // ABB con elementos de tipo TableEntry<V>
        BSTree<TableEntry<V>>* tree;

    public:
        // Constructor: crea un ABB vacío en memoria dinámica
        BSTreeDict() {
            tree = new BSTree<TableEntry<V>>();
        }

        // Destructor: libera el ABB (que a su vez libera sus nodos)
        ~BSTreeDict() {
            delete tree;
        }

        int entries() override {
            return tree->size();
        }

        void insert(std::string key, V value) override {
            try {
                tree->insert(TableEntry<V>(key, value));
            } catch (std::runtime_error &) {
                throw std::runtime_error("Key '" + key + "' already exists!");
            }
        }

        V search(std::string key) override {
            try {
                return tree->search(TableEntry<V>(key)).value;
            } catch (std::runtime_error &) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
        }

        V remove(std::string key) override {
            // BSTree::remove no devuelve el elemento, así que lo buscamos antes
            V val = search(key);
            tree->remove(TableEntry<V>(key));
            return val;
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs) {
            out << *bs.tree;
            return out;
        }
};

#endif
