#pragma once

#include "Task.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class Project {
  public:
    explicit Project(std::string name);

    void addTask(std::unique_ptr<Task> task);
    [[nodiscard]] bool completeTask(int id) noexcept;

    [[nodiscard]] const std::string& name() const noexcept;
    [[nodiscard]] const std::vector<std::unique_ptr<Task>>& tasks() const noexcept;
    [[nodiscard]] std::size_t completedCount() const noexcept;
    [[nodiscard]] int remainingHours() const noexcept;

  private:
    std::string name_;
    std::vector<std::unique_ptr<Task>> tasks_;
};
