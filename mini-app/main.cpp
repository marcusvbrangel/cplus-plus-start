#include "Task.hpp"

#include <iostream>

/*
main.cpp

Este é o ponto de entrada da aplicação.

Aqui nós:

- Criamos uma task;
- Imprimimos seu estado inicial;
- Marcamos com concluida;
- Imprimimos novamente.
*/

int main() {

    /*
    Criamos um objeto do tipo Task.
    Isso lembra o java, más em C++ não precisamos usar a palavra reservada "new".
    O objeto será criado na stack e será destruido automaticamente..
    */

    Task task01(1, "Estudar C++ moderno com arquivos .hpp e .cpp");

    std::cout << "Estado inicial da tarefa:\n";

    task01.print();

    std::cout << "\nMarcamos a tarefa como concluída...\n\n";

    // chamamos um metodo que altera o estado do objeto.
    task01.markAsCompleted();

    std::cout << "Estado final da tarefa:\n";

    task01.print();

    return 0;
    
}
































