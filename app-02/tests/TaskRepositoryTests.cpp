#include "TaskRepository.h"

#include <QCoreApplication>
#include <QFile>
#include <QList>
#include <QTemporaryDir>

int main(int argc, char* argv[]) {
    QCoreApplication application(argc, argv);
    QTemporaryDir temporaryDirectory;
    if (!temporaryDirectory.isValid()) {
        return 1;
    }

    const QString filePath = temporaryDirectory.filePath(QStringLiteral("tasks-data.csv"));
    const TaskRepository repository(filePath);
    const QList<Task> expected{Task{1, QStringLiteral("Estudar \"Qt\", C++"),
                                    QStringLiteral("Linha 1\nLinha 2, com virgula"),
                                    TaskPriority::High, TaskStatus::InProgress, QDate(2026, 7, 10)},
                               Task{2, QStringLiteral("Concluir CRUD"),
                                    QStringLiteral("Validar o arquivo CSV"), TaskPriority::Medium,
                                    TaskStatus::Completed, QDate(2026, 7, 11)}};

    QString errorMessage;
    if (!repository.save(expected, &errorMessage) || !errorMessage.isEmpty()) {
        return 2;
    }
    if (!QFile::exists(filePath)) {
        return 3;
    }

    const QList<Task> loaded = repository.load(&errorMessage);
    if (!errorMessage.isEmpty() || loaded.size() != expected.size()) {
        return 4;
    }

    for (qsizetype index = 0; index < expected.size(); ++index) {
        const Task& first = expected.at(index);
        const Task& second = loaded.at(index);
        if (first.id != second.id || first.title != second.title ||
            first.description != second.description || first.priority != second.priority ||
            first.status != second.status || first.dueDate != second.dueDate) {
            return 5;
        }
    }

    return 0;
}
