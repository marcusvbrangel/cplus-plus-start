# Projeto de teste do ambiente C++

Pequeno gerenciador de tarefas criado para validar o ambiente C++20. O exemplo usa
orientacao a objetos, heranca, polimorfismo, composicao, ponteiros inteligentes,
CMake, Ninja e CTest.

## Estrutura

- `Task`: classe base abstrata que representa uma tarefa.
- `FeatureTask` e `BugTask`: especializacoes polimorficas de `Task`.
- `Project`: agrega tarefas e aplica as regras do projeto.
- `ConsoleReport`: exibe o estado do projeto no terminal.
- `ProjectTests`: executa verificacoes automatizadas sem dependencias externas.

## Compilar e executar

Entre primeiro no diretorio do projeto:

```bash
cd app-01
cmake -S . -B build -G Ninja \
  -DCMAKE_CXX_COMPILER=/usr/bin/g++ \
  -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/project_app
```

## Executar os testes

```bash
ctest --test-dir build --output-on-failure
```

## Ferramentas adicionais

```bash
cppcheck --enable=all --std=c++20 --suppress=missingIncludeSystem -Iinclude include src tests
valgrind --leak-check=full --error-exitcode=1 ./build/project_app
```
