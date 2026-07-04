#include "Task.hpp"

#include <iostream>

/*

Este arquivo diz: 

* * * COMO FAZER * * *

Este arquivo implementa os metodos declarados em Task.hpp.

Repare na sintaxe:

    Task::nomeDoMetodo()

O operador :: informa que aquele metodo pertence a classe Task.

*/


// Implementação do construtor.
// A parte depois dos dois pontos é chamada de lista de inicialização.
// Em C++ moderno, essa é a forma recomendada de inicializar atributos.

Task::Task(int id, const std::string& title) : id(id), title(title), completed(false) {
}

/*
Marca a tarefa como concluida.
Aqui alteramos o estado interno do objeto.
*/

void Task::markAsCompleted() {
    completed = true;
}

/*
Retorna o id da tarefa.
O const no final significa:
"este método não altera o objeto"
*/

int Task::getId() const {
    return id;
}

/*
Retorna o título da terefa.
Arqui retornamos uma cópia da string.
Para este exemplo pequeno está ótimo.
*/

std::string Task::getTitle() const {
    return title;
}

/*
Retorna se a tarefa esta concluída ou não.
*/

bool Task::isCompleted() const {
    return completed;
}

/*
Imprime os dados da tarefa no terminal.
Aqui usamos std:cout, equivalente conceitual ao System.out.println do java.
*/

void Task::print() const {
    std::cout << "Task ID: " << id << '\n';
    std::cout << "Title: " << title << '\n';
    std::cout << "Completed: " << (completed ? "yes" : "no") << '\n';
}
