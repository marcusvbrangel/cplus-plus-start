#include "Project.hpp"

#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <utility>

Project::Project(std::string name) : name_(std::move(name)) {
    if (name_.empty()) {
        throw std::invalid_argument("O nome do projeto nao pode estar vazio");
    }
}

void Project::addTask(std::unique_ptr<Task> task) {
    if (!task) {
        throw std::invalid_argument("A tarefa nao pode ser nula");
    }

    const auto repeatedId = std::ranges::any_of(
        tasks_, [&task](const auto& existing) { return existing->id() == task->id(); });
    if (repeatedId) {
        throw std::invalid_argument("Ja existe uma tarefa com esse identificador");
    }

    tasks_.push_back(std::move(task));
}

bool Project::completeTask(int id) noexcept {
    const auto found =
        std::ranges::find_if(tasks_, [id](const auto& task) { return task->id() == id; });
    if (found == tasks_.end()) {
        return false;
    }
    (*found)->complete();
    return true;
}

const std::string& Project::name() const noexcept { return name_; }

const std::vector<std::unique_ptr<Task>>& Project::tasks() const noexcept { return tasks_; }

std::size_t Project::completedCount() const noexcept {
    return static_cast<std::size_t>(
        std::ranges::count_if(tasks_, [](const auto& task) { return task->isCompleted(); }));
}

int Project::remainingHours() const noexcept {
    return std::accumulate(tasks_.begin(), tasks_.end(), 0, [](int total, const auto& task) {
        return total + (task->isCompleted() ? 0 : task->estimatedHours());
    });
}
