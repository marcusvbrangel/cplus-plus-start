#include "BugTask.hpp"

#include <stdexcept>
#include <utility>

BugTask::BugTask(int id, std::string title, Priority priority, int severity)
    : Task(id, std::move(title), priority), severity_(severity) {
    if (severity < 1 || severity > 5) {
        throw std::invalid_argument("A severidade deve estar entre 1 e 5");
    }
}

std::string_view BugTask::type() const noexcept { return "Correcao"; }

int BugTask::estimatedHours() const noexcept {
    // Uma regra simples de negocio para este projeto demonstrativo.
    return severity_ * 2;
}
