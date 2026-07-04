
### Como compilar no terminal

Dentro da pasta onde estão os 3 arquivos:

```
g++ -std=c++20 -Wall -Wextra -pedantic Task.cpp main.cpp -o mini_app
```

Depois execute:

```
./mini_app
```


A saída esperada será parecida com isto:

Estado inicial da tarefa:
Task ID: 1
Title: Estudar C++ moderno com arquivos .hpp e .cpp
Completed: no

Marcando tarefa como concluida...

Estado final da tarefa:
Task ID: 1
Title: Estudar C++ moderno com arquivos .hpp e .cpp
Completed: yes

A moral desse exemplo é:

Task.hpp  -> mostra a cara pública da classe
Task.cpp  -> guarda a implementação
main.cpp  -> usa a classe sem saber os detalhes internos

