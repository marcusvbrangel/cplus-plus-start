#pragma once

#include "Task.h"

#include <QList>
#include <QString>

class TaskRepository {
  public:
    explicit TaskRepository(QString filePath = {});

    [[nodiscard]] QList<Task> load(QString* errorMessage = nullptr) const;
    [[nodiscard]] bool save(const QList<Task>& tasks, QString* errorMessage = nullptr) const;
    [[nodiscard]] const QString& filePath() const noexcept;

  private:
    QString filePath_;
};
