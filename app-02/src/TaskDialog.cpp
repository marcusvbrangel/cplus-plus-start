#include "TaskDialog.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>

TaskDialog::TaskDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle(QStringLiteral("Cadastro de tarefa"));
    setMinimumWidth(480);

    titleEdit_ = new QLineEdit(this);
    titleEdit_->setMaxLength(120);
    titleEdit_->setPlaceholderText(QStringLiteral("Informe o titulo da tarefa"));

    descriptionEdit_ = new QTextEdit(this);
    descriptionEdit_->setPlaceholderText(QStringLiteral("Detalhes, observacoes e criterios"));
    descriptionEdit_->setMinimumHeight(120);

    priorityCombo_ = new QComboBox(this);
    priorityCombo_->addItems(
        {QStringLiteral("Baixa"), QStringLiteral("Media"), QStringLiteral("Alta")});

    statusCombo_ = new QComboBox(this);
    statusCombo_->addItems(
        {QStringLiteral("Pendente"), QStringLiteral("Em andamento"), QStringLiteral("Concluida")});

    dueDateEdit_ = new QDateEdit(QDate::currentDate(), this);
    dueDateEdit_->setCalendarPopup(true);
    dueDateEdit_->setDisplayFormat(QStringLiteral("dd/MM/yyyy"));

    auto* form = new QFormLayout;
    form->addRow(QStringLiteral("Titulo:*"), titleEdit_);
    form->addRow(QStringLiteral("Descricao:"), descriptionEdit_);
    form->addRow(QStringLiteral("Prioridade:"), priorityCombo_);
    form->addRow(QStringLiteral("Status:"), statusCombo_);
    form->addRow(QStringLiteral("Prazo:"), dueDateEdit_);

    buttons_ = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, this);
    buttons_->button(QDialogButtonBox::Save)->setText(QStringLiteral("Salvar"));
    buttons_->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("Cancelar"));

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(new QLabel(QStringLiteral("* Campo obrigatorio"), this));
    layout->addWidget(buttons_);

    connect(buttons_, &QDialogButtonBox::accepted, this, &TaskDialog::validateAndAccept);
    connect(buttons_, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void TaskDialog::setTask(const Task& task) {
    taskId_ = task.id;
    titleEdit_->setText(task.title);
    descriptionEdit_->setPlainText(task.description);
    priorityCombo_->setCurrentText(priorityToString(task.priority));
    statusCombo_->setCurrentText(statusToString(task.status));
    dueDateEdit_->setDate(task.dueDate);
    setWindowTitle(QStringLiteral("Editar tarefa #%1").arg(task.id));
}

Task TaskDialog::task() const {
    return Task{taskId_,
                titleEdit_->text().trimmed(),
                descriptionEdit_->toPlainText().trimmed(),
                priorityFromString(priorityCombo_->currentText()),
                statusFromString(statusCombo_->currentText()),
                dueDateEdit_->date()};
}

void TaskDialog::validateAndAccept() {
    if (titleEdit_->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("Campo obrigatorio"),
                             QStringLiteral("Informe o titulo da tarefa."));
        titleEdit_->setFocus();
        return;
    }
    accept();
}
