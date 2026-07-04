#pragma once

#include "Task.h"
#include "TaskRepository.h"

#include <QList>
#include <QMainWindow>

class QLabel;
class QPushButton;
class QTableWidget;

class MainWindow final : public QMainWindow {
  public:
    explicit MainWindow(QWidget* parent = nullptr);

  private:
    void buildInterface();
    void connectActions();
    void loadTasks();
    void saveTasks();
    void refreshTable();
    void addTask();
    void editSelectedTask();
    void editTaskAtRow(int row);
    void deleteSelectedTask();
    void updateActionState();

    [[nodiscard]] int selectedTaskIndex() const;
    [[nodiscard]] int nextTaskId() const;

    TaskRepository repository_;
    QList<Task> tasks_;
    QTableWidget* table_{};
    QPushButton* newButton_{};
    QPushButton* editButton_{};
    QPushButton* deleteButton_{};
    QLabel* summaryLabel_{};
};
