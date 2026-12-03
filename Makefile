# Parte 1: Diccionario mediante tabla hash
PARTE1 = bin/testTableEntry bin/testHashTable
# Parte 2: Diccionario mediante ABB
PARTE2 = bin/testBSTree bin/testBSTreeDict

all: parte1 parte2

parte1: $(PARTE1)

parte2: $(PARTE2)

# ---------- Parte 1 ----------
bin/testTableEntry: testTableEntry.cpp TableEntry.h
	mkdir -p bin
	g++ -o bin/testTableEntry testTableEntry.cpp

bin/testHashTable: testHashTable.cpp HashTable.h TableEntry.h Dict.h
	mkdir -p bin
	g++ -o bin/testHashTable testHashTable.cpp

# ---------- Parte 2 ----------
bin/testBSTree: testBSTree.cpp BSTree.h BSNode.h
	mkdir -p bin
	g++ -o bin/testBSTree testBSTree.cpp

bin/testBSTreeDict: testBSTreeDict.cpp BSTreeDict.h BSTree.h BSNode.h TableEntry.h Dict.h
	mkdir -p bin
	g++ -o bin/testBSTreeDict testBSTreeDict.cpp

clean:
	rm -rf *.o *.gch *.pch bin

.PHONY: all parte1 parte2 clean
