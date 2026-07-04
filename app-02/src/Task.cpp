#include "Task.h"

QString priorityToString(TaskPriority priority) {
    switch (priority) {
    case TaskPriority::Low:
        return QStringLiteral("Baixa");
    case TaskPriority::Medium:
        return QStringLiteral("Media");
    case TaskPriority::High:
        return QStringLiteral("Alta");
    }
    return QStringLiteral("Media");
}

TaskPriority priorityFromString(const QString& value) {
    if (value == QStringLiteral("Baixa")) {
        return TaskPriority::Low;
    }
    if (value == QStringLiteral("Alta")) {
        return TaskPriority::High;
    }
    return TaskPriority::Medium;
}

QString statusToString(TaskStatus status) {
    switch (status) {
    case TaskStatus::Pending:
        return QStringLiteral("Pendente");
    case TaskStatus::InProgress:
        return QStringLiteral("Em andamento");
    case TaskStatus::Completed:
        return QStringLiteral("Concluida");
    }
    return QStringLiteral("Pendente");
}

TaskStatus statusFromString(const QString& value) {
    if (value == QStringLiteral("Em andamento")) {
        return TaskStatus::InProgress;
    }
    if (value == QStringLiteral("Concluida")) {
        return TaskStatus::Completed;
    }
    return TaskStatus::Pending;
}
