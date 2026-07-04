# Gerenciador de tarefas com Qt 6

Aplicacao desktop CRUD escrita em C++20 com Qt 6 Widgets e CMake. Permite cadastrar,
listar, editar e excluir tarefas. Os registros sao salvos automaticamente no arquivo
CSV `tasks-data.csv`, criado no diretorio de onde o programa for executado.

## Dependencias no Ubuntu

```bash
sudo apt update
sudo apt install qt6-base-dev qt6-tools-dev cmake ninja-build g++
```

## Compilar

Execute dentro de `app-02`:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

Para validar a persistencia CSV:

```bash
ctest --test-dir build --output-on-failure
```

## Executar

```bash
./build/task_manager
```

Use **Nova tarefa** para cadastrar. Selecione uma linha e use os botoes para editar
ou excluir. Um clique duplo em qualquer linha abre diretamente o formulario de edicao.
