#include "ConsoleReport.hpp"

#include <ostream>

void ConsoleReport::print(const Project& project, std::ostream& output) {
    output << "\nProjeto: " << project.name() << "\n";
    output << "----------------------------------------\n";

    for (const auto& task : project.tasks()) {
        output << '[' << (task->isCompleted() ? 'x' : ' ') << "] #" << task->id() << " | "
               << task->type() << " | " << task->title() << " | prioridade "
               << toString(task->priority()) << " | " << task->estimatedHours() << "h\n";
    }

    output << "----------------------------------------\n";
    output << "Concluidas: " << project.completedCount() << '/' << project.tasks().size() << '\n';
    output << "Horas restantes: " << project.remainingHours() << "h\n";
}
