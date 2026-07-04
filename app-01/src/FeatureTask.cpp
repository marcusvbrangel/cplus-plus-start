#include "FeatureTask.hpp"

#include <stdexcept>
#include <utility>

FeatureTask::FeatureTask(int id, std::string title, Priority priority, int estimatedHours)
    : Task(id, std::move(title), priority), estimatedHours_(estimatedHours) {
    if (estimatedHours <= 0) {
        throw std::invalid_argument("A estimativa deve ser positiva");
    }
}

std::string_view FeatureTask::type() const noexcept { return "Funcionalidade"; }

int FeatureTask::estimatedHours() const noexcept { return estimatedHours_; }
