#pragma once

#include "Task.hpp"

class BugTask final : public Task {
  public:
    BugTask(int id, std::string title, Priority priority, int severity);

    [[nodiscard]] std::string_view type() const noexcept override;
    [[nodiscard]] int estimatedHours() const noexcept override;

  private:
    int severity_;
};
