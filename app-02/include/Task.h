#pragma once

#include <QDate>
#include <QString>

enum class TaskPriority { Low, Medium, High };
enum class TaskStatus { Pending, InProgress, Completed };

struct Task {
    int id{};
    QString title;
    QString description;
    TaskPriority priority{TaskPriority::Medium};
    TaskStatus status{TaskStatus::Pending};
    QDate dueDate{QDate::currentDate()};
};

[[nodiscard]] QString priorityToString(TaskPriority priority);
[[nodiscard]] TaskPriority priorityFromString(const QString& value);
[[nodiscard]] QString statusToString(TaskStatus status);
[[nodiscard]] TaskStatus statusFromString(const QString& value);
