#include "TaskRepository.h"

#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QStringConverter>
#include <QStringList>
#include <QTextStream>
#include <utility>

namespace {
QString defaultDataFile() { return QDir::current().filePath(QStringLiteral("tasks-data.csv")); }

QString escapeCsv(QString value) {
    value.replace(QLatin1Char('"'), QStringLiteral("\"\""));
    return QStringLiteral("\"") + value + QLatin1Char('"');
}

QList<QStringList> parseCsv(const QString& contents) {
    QList<QStringList> rows;
    QStringList row;
    QString field;
    bool insideQuotes = false;

    for (qsizetype index = 0; index < contents.size(); ++index) {
        const QChar character = contents.at(index);
        if (character == QLatin1Char('"')) {
            if (insideQuotes && index + 1 < contents.size() &&
                contents.at(index + 1) == QLatin1Char('"')) {
                field.append(QLatin1Char('"'));
                ++index;
            } else {
                insideQuotes = !insideQuotes;
            }
        } else if (character == QLatin1Char(',') && !insideQuotes) {
            row.append(field);
            field.clear();
        } else if ((character == QLatin1Char('\n') || character == QLatin1Char('\r')) &&
                   !insideQuotes) {
            if (character == QLatin1Char('\r') && index + 1 < contents.size() &&
                contents.at(index + 1) == QLatin1Char('\n')) {
                ++index;
            }
            row.append(field);
            field.clear();
            if (!(row.size() == 1 && row.first().isEmpty())) {
                rows.append(row);
            }
            row.clear();
        } else {
            field.append(character);
        }
    }

    if (!field.isEmpty() || !row.isEmpty()) {
        row.append(field);
        rows.append(row);
    }
    return rows;
}
} // namespace

TaskRepository::TaskRepository(QString filePath)
    : filePath_(filePath.isEmpty() ? defaultDataFile() : std::move(filePath)) {}

QList<Task> TaskRepository::load(QString* errorMessage) const {
    QFile file(filePath_);
    if (!file.exists()) {
        return {};
    }
    if (!file.open(QIODevice::ReadOnly)) {
        if (errorMessage != nullptr) {
            *errorMessage = QStringLiteral("Nao foi possivel abrir %1").arg(filePath_);
        }
        return {};
    }

    QList<Task> tasks;
    const QList<QStringList> rows = parseCsv(QString::fromUtf8(file.readAll()));
    for (qsizetype index = 1; index < rows.size(); ++index) {
        const QStringList& columns = rows.at(index);
        if (columns.size() != 6) {
            continue;
        }

        bool validId = false;
        Task task;
        task.id = columns.at(0).toInt(&validId);
        task.title = columns.at(1);
        task.description = columns.at(2);
        task.priority = priorityFromString(columns.at(3));
        task.status = statusFromString(columns.at(4));
        task.dueDate = QDate::fromString(columns.at(5), Qt::ISODate);
        if (validId && task.id > 0 && !task.title.trimmed().isEmpty() && task.dueDate.isValid()) {
            tasks.append(task);
        }
    }
    return tasks;
}

bool TaskRepository::save(const QList<Task>& tasks, QString* errorMessage) const {
    QSaveFile file(filePath_);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        if (errorMessage != nullptr) {
            *errorMessage = QStringLiteral("Nao foi possivel salvar %1").arg(filePath_);
        }
        return false;
    }

    QTextStream output(&file);
    output.setEncoding(QStringConverter::Utf8);
    output << "id,title,description,priority,status,due_date\n";
    for (const Task& task : tasks) {
        output << task.id << ',' << escapeCsv(task.title) << ',' << escapeCsv(task.description)
               << ',' << escapeCsv(priorityToString(task.priority)) << ','
               << escapeCsv(statusToString(task.status)) << ','
               << task.dueDate.toString(Qt::ISODate) << '\n';
    }

    output.flush();
    if (output.status() != QTextStream::Ok || !file.commit()) {
        if (errorMessage != nullptr) {
            *errorMessage = QStringLiteral("Falha durante a gravacao de %1").arg(filePath_);
        }
        return false;
    }
    return true;
}

const QString& TaskRepository::filePath() const noexcept { return filePath_; }
