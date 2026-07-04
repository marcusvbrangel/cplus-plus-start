#include "MainWindow.h"

#include <QApplication>
#include <QStyleFactory>

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);
    QApplication::setApplicationName(QStringLiteral("Gerenciador de Tarefas"));
    QApplication::setOrganizationName(QStringLiteral("CPlusPlusStart"));

    if (QStyleFactory::keys().contains(QStringLiteral("Fusion"))) {
        application.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
    }

    MainWindow window;
    window.show();
    return application.exec();
}
