#pragma once

#include <string>
#include <string_view>

enum class Priority { low, medium, high };

class Task {
  public:
    Task(int id, std::string title, Priority priority);
    virtual ~Task() = default;

    Task(const Task&) = delete;
    Task& operator=(const Task&) = delete;
    Task(Task&&) = default;
    Task& operator=(Task&&) = default;

    [[nodiscard]] int id() const noexcept;
    [[nodiscard]] const std::string& title() const noexcept;
    [[nodiscard]] Priority priority() const noexcept;
    [[nodiscard]] bool isCompleted() const noexcept;

    void complete() noexcept;

    [[nodiscard]] virtual std::string_view type() const noexcept = 0;
    [[nodiscard]] virtual int estimatedHours() const noexcept = 0;

  private:
    int id_;
    std::string title_;
    Priority priority_;
    bool completed_{false};
};

[[nodiscard]] std::string_view toString(Priority priority) noexcept;
