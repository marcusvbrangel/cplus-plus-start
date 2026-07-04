#include "BugTask.hpp"
#include "ConsoleReport.hpp"
#include "FeatureTask.hpp"
#include "Project.hpp"

#include <exception>
#include <iostream>
#include <memory>

int main() {
    try {
        Project project{"Teste do ambiente C++20"};

        project.addTask(
            std::make_unique<FeatureTask>(1, "Criar estrutura CMake", Priority::high, 3));
        project.addTask(
            std::make_unique<BugTask>(2, "Validar diagnostico de memoria", Priority::medium, 2));
        project.addTask(
            std::make_unique<FeatureTask>(3, "Executar testes automatizados", Priority::high, 2));

        if (!project.completeTask(1)) {
            std::cerr << "Nao foi possivel concluir a tarefa solicitada\n";
            return 1;
        }
        ConsoleReport::print(project, std::cout);
    } catch (const std::exception& error) {
        std::cerr << "Erro: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
