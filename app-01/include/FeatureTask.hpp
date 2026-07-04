#pragma once

#include "Task.hpp"

class FeatureTask final : public Task {
  public:
    FeatureTask(int id, std::string title, Priority priority, int estimatedHours);

    [[nodiscard]] std::string_view type() const noexcept override;
    [[nodiscard]] int estimatedHours() const noexcept override;

  private:
    int estimatedHours_;
};
