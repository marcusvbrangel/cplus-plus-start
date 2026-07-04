# pragma once

#include <string>

/*

Este arquivo diz: 

* * * O QUE FAZER * * *

Este arquivo é o "contrato publico" da classe Task

Aqui é declarado:

- Quais atributos a classe possui;
- Quais metodos a classe oferece;
- Qual e a assinatura dos metodos.

OBSERVAÇÃO:

Mas nesta classe nao colocamos a logica principal dos metodos.

A logica vai ficar no arquivo Task.cpp

*/

class Task {

private:

    /*
    Atributos privados.
    Em C++, assim como no java, normalmente deixamos os dados internos
    privados para proteger o estado do objeto..
    */

    int id;
    std::string title;
    bool completed;

public:

    /*
    Construtor da classe.
    Ele sera usado para criar para criar uma tarefa já com id e titulo.
    A implementação real dele estara no arquivo Task.cpp.
    */

    Task(int id, const std::string& title);

    /*
    Método para marcar a tarefa como concluída.
    A assinatura fica aqui.
    A lógica fica no arquivo Task.cpp.
    */

    void markAsCompleted();
    
    /*
    Métodos de consulta.
    Eles permitem acessar dados internos sem expor diretamente
    os atributos privados.        
    */

    int getId() const;

    std::string getTitle() const;

    bool isCompleted() const;

    /*
    Método para imprimir a tarefa no terminal.
    Poderiamos deixar isto fora da classe em projeto maiores
    más aqui serve bem para aprendizado.
    */

    void print() const;

};
