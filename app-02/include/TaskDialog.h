#pragma once

#include "Task.h"

#include <QDialog>

class QComboBox;
class QDateEdit;
class QDialogButtonBox;
class QLineEdit;
class QTextEdit;

class TaskDialog final : public QDialog {
  public:
    explicit TaskDialog(QWidget* parent = nullptr);

    void setTask(const Task& task);
    [[nodiscard]] Task task() const;

  private:
    void validateAndAccept();

    int taskId_{};
    QLineEdit* titleEdit_{};
    QTextEdit* descriptionEdit_{};
    QComboBox* priorityCombo_{};
    QComboBox* statusCombo_{};
    QDateEdit* dueDateEdit_{};
    QDialogButtonBox* buttons_{};
};
