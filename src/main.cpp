#include <iostream>
#include <string>
#include <vector>

#include "Dictionary.hpp"
#include "AVLDictionary.hpp"
#include "HashChainingDictionary.hpp"

void testarDicionario(Dictionary<std::string, int>& dicionario, const std::string& nome) {
    std::cout << nome <<  std::endl;

    dicionario.insert("caneta", 3);
    dicionario.insert("casa", 5);
    dicionario.insert("abacaxi", 2);
    dicionario.insert("csgokk", 4);

    dicionario.update("caneta", 8);
    dicionario.remove("csgokk");

    std::cout << "Tamanho: " << dicionario.size() << std::endl;

    if (dicionario.contains("caneta")) {
        int* valor = dicionario.get("caneta");

        if (valor != nullptr) {
            std::cout << "Valor de caneta: " << *valor << std::endl;
        }
    }

    std::cout << "Elementos armazenados:" << std::endl;

    std::vector<std::pair<std::string, int>> elementos = dicionario.items();

    for (const auto& item : elementos) {
        std::cout << item.first << " -> " << item.second << std::endl;
    }

    std::cout << std::endl;
}

int main() {
    AVLDictionary<std::string, int> avl;
    HashChainingDictionary<std::string, int> hashChaining;

    testarDicionario(avl, "AVL");
    testarDicionario(hashChaining, "Hash com encadeamento exterior");

    return 0;
}