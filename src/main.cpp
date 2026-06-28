#include <QApplication>
#include "../gui/mainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Simulador de SO");

    MainWindow window;
    window.show();

    return app.exec();
}