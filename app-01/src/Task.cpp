#include "Task.hpp"

#include <stdexcept>
#include <utility>

Task::Task(int id, std::string title, Priority priority)
    : id_(id), title_(std::move(title)), priority_(priority) {
    if (id <= 0) {
        throw std::invalid_argument("O identificador deve ser positivo");
    }
    if (title_.empty()) {
        throw std::invalid_argument("O titulo nao pode estar vazio");
    }
}

int Task::id() const noexcept { return id_; }

const std::string& Task::title() const noexcept { return title_; }

Priority Task::priority() const noexcept { return priority_; }

bool Task::isCompleted() const noexcept { return completed_; }

void Task::complete() noexcept { completed_ = true; }

std::string_view toString(Priority priority) noexcept {
    switch (priority) {
    case Priority::low:
        return "baixa";
    case Priority::medium:
        return "media";
    case Priority::high:
        return "alta";
    }
    return "desconhecida";
}
