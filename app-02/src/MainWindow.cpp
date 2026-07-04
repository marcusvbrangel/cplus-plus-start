#include "MainWindow.h"

#include "TaskDialog.h"

#include <QAbstractItemView>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>
#include <algorithm>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    buildInterface();
    connectActions();
    loadTasks();
}

void MainWindow::buildInterface() {
    setWindowTitle(QStringLiteral("Gerenciador de Tarefas - Qt 6"));
    resize(980, 600);

    auto* centralWidget = new QWidget(this);
    auto* mainLayout = new QVBoxLayout(centralWidget);
    auto* title = new QLabel(QStringLiteral("Minhas tarefas"), centralWidget);
    QFont titleFont = title->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    title->setFont(titleFont);

    auto* toolbar = new QHBoxLayout;
    newButton_ = new QPushButton(QStringLiteral("Nova tarefa"), centralWidget);
    editButton_ = new QPushButton(QStringLiteral("Editar selecionada"), centralWidget);
    deleteButton_ = new QPushButton(QStringLiteral("Excluir selecionada"), centralWidget);
    toolbar->addWidget(newButton_);
    toolbar->addWidget(editButton_);
    toolbar->addWidget(deleteButton_);
    toolbar->addStretch();

    table_ = new QTableWidget(centralWidget);
    table_->setColumnCount(6);
    table_->setHorizontalHeaderLabels({QStringLiteral("ID"), QStringLiteral("Titulo"),
                                       QStringLiteral("Prioridade"), QStringLiteral("Status"),
                                       QStringLiteral("Prazo"), QStringLiteral("Descricao")});
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);
    table_->setAlternatingRowColors(true);
    table_->setSortingEnabled(true);
    table_->verticalHeader()->setVisible(false);
    table_->horizontalHeader()->setStretchLastSection(true);
    table_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    summaryLabel_ = new QLabel(centralWidget);

    mainLayout->addWidget(title);
    mainLayout->addLayout(toolbar);
    mainLayout->addWidget(table_);
    mainLayout->addWidget(summaryLabel_);
    setCentralWidget(centralWidget);
    statusBar()->showMessage(QStringLiteral("Clique duas vezes em uma linha para editar"));
    updateActionState();
}

void MainWindow::connectActions() {
    connect(newButton_, &QPushButton::clicked, this, &MainWindow::addTask);
    connect(editButton_, &QPushButton::clicked, this, &MainWindow::editSelectedTask);
    connect(deleteButton_, &QPushButton::clicked, this, &MainWindow::deleteSelectedTask);
    connect(table_, &QTableWidget::itemSelectionChanged, this, &MainWindow::updateActionState);
    connect(table_, &QTableWidget::cellDoubleClicked, this,
            [this](int row, int) { editTaskAtRow(row); });
}

void MainWindow::loadTasks() {
    QString errorMessage;
    tasks_ = repository_.load(&errorMessage);
    if (!errorMessage.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("Leitura dos dados"), errorMessage);
    }
    refreshTable();
}

void MainWindow::saveTasks() {
    QString errorMessage;
    if (!repository_.save(tasks_, &errorMessage)) {
        QMessageBox::critical(this, QStringLiteral("Gravacao dos dados"), errorMessage);
        return;
    }
    statusBar()->showMessage(QStringLiteral("Dados salvos em %1").arg(repository_.filePath()),
                             5000);
}

void MainWindow::refreshTable() {
    table_->setSortingEnabled(false);
    table_->setRowCount(static_cast<int>(tasks_.size()));

    for (qsizetype index = 0; index < tasks_.size(); ++index) {
        const Task& task = tasks_.at(index);
        const int row = static_cast<int>(index);
        auto* idItem = new QTableWidgetItem;
        idItem->setData(Qt::DisplayRole, task.id);
        idItem->setData(Qt::UserRole, task.id);
        table_->setItem(row, 0, idItem);
        table_->setItem(row, 1, new QTableWidgetItem(task.title));
        table_->setItem(row, 2, new QTableWidgetItem(priorityToString(task.priority)));
        table_->setItem(row, 3, new QTableWidgetItem(statusToString(task.status)));
        table_->setItem(row, 4,
                        new QTableWidgetItem(task.dueDate.toString(QStringLiteral("dd/MM/yyyy"))));
        table_->setItem(row, 5, new QTableWidgetItem(task.description));
    }

    const auto completed = std::count_if(tasks_.cbegin(), tasks_.cend(), [](const Task& task) {
        return task.status == TaskStatus::Completed;
    });
    summaryLabel_->setText(QStringLiteral("Total: %1 | Concluidas: %2 | Em aberto: %3")
                               .arg(tasks_.size())
                               .arg(completed)
                               .arg(tasks_.size() - completed));
    table_->setSortingEnabled(true);
    updateActionState();
}

void MainWindow::addTask() {
    TaskDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    Task task = dialog.task();
    task.id = nextTaskId();
    tasks_.append(task);
    saveTasks();
    refreshTable();
}

void MainWindow::editSelectedTask() {
    const int row = table_->currentRow();
    if (row >= 0) {
        editTaskAtRow(row);
    }
}

void MainWindow::editTaskAtRow(int row) {
    if (row < 0 || table_->item(row, 0) == nullptr) {
        return;
    }
    const int id = table_->item(row, 0)->data(Qt::UserRole).toInt();
    const auto found = std::find_if(tasks_.begin(), tasks_.end(),
                                    [id](const Task& task) { return task.id == id; });
    if (found == tasks_.end()) {
        return;
    }

    TaskDialog dialog(this);
    dialog.setTask(*found);
    if (dialog.exec() == QDialog::Accepted) {
        *found = dialog.task();
        saveTasks();
        refreshTable();
    }
}

void MainWindow::deleteSelectedTask() {
    const int index = selectedTaskIndex();
    if (index < 0) {
        return;
    }

    const Task& task = tasks_.at(index);
    const auto answer =
        QMessageBox::question(this, QStringLiteral("Excluir tarefa"),
                              QStringLiteral("Deseja excluir a tarefa \"%1\"?").arg(task.title),
                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes) {
        return;
    }

    tasks_.removeAt(index);
    saveTasks();
    refreshTable();
}

void MainWindow::updateActionState() {
    const bool hasSelection = table_ != nullptr && table_->currentRow() >= 0;
    if (editButton_ != nullptr) {
        editButton_->setEnabled(hasSelection);
    }
    if (deleteButton_ != nullptr) {
        deleteButton_->setEnabled(hasSelection);
    }
}

int MainWindow::selectedTaskIndex() const {
    const int row = table_->currentRow();
    if (row < 0 || table_->item(row, 0) == nullptr) {
        return -1;
    }
    const int id = table_->item(row, 0)->data(Qt::UserRole).toInt();
    for (qsizetype index = 0; index < tasks_.size(); ++index) {
        if (tasks_.at(index).id == id) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

int MainWindow::nextTaskId() const {
    int highestId = 0;
    for (const Task& task : tasks_) {
        highestId = std::max(highestId, task.id);
    }
    return highestId + 1;
}
