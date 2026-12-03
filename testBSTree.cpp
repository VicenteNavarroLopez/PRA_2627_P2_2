#include <iostream>
#include "BSTree.h"

int main() {
    BSTree<int> bst;

    std::cout << "bst.size(): " << bst.size() << std::endl;
    int vals[] = {15, 7, 18, 3, 11, 21, 9};
    for (int v : vals) {
        std::cout << "bst.insert(" << v << ") ..." << std::endl;
        bst.insert(v);
    }
    std::cout << std::endl << "bst: " << bst << std::endl;
    std::cout << "bst.size(): " << bst.size() << std::endl;
    std::cout << "bst.search(11): " << bst.search(11) << std::endl;
    std::cout << "bst[18]: " << bst[18] << std::endl << std::endl;

    std::cout << "bst.remove(3) ... (hoja)" << std::endl;
    bst.remove(3);
    std::cout << "bst: " << bst << std::endl;
    std::cout << "bst.remove(18) ... (un hijo)" << std::endl;
    bst.remove(18);
    std::cout << "bst: " << bst << std::endl;
    std::cout << "bst.remove(15) ... (raiz, dos hijos)" << std::endl;
    bst.remove(15);
    std::cout << "bst: " << bst << std::endl;
    std::cout << "bst.size(): " << bst.size() << std::endl << std::endl;

    try { bst.insert(7); std::cout << "Oooops! insert(7) no lanzo excepcion" << std::endl; }
    catch (std::runtime_error &e) { std::cout << "bst.insert(7) => throwed std::runtime_error: " << e.what() << std::endl; }
    try { bst.search(100); std::cout << "Oooops! search(100) no lanzo excepcion" << std::endl; }
    catch (std::runtime_error &e) { std::cout << "bst.search(100) => throwed std::runtime_error: " << e.what() << std::endl; }
    try { bst.remove(100); std::cout << "Oooops! remove(100) no lanzo excepcion" << std::endl; }
    catch (std::runtime_error &e) { std::cout << "bst.remove(100) => throwed std::runtime_error: " << e.what() << std::endl; }
    return 0;
}
