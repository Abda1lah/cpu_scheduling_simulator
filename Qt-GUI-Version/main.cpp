// ============================================================================
// main.cpp - application entry point
// ============================================================================
#include <QApplication>
#include <QFont>
#include <QStyleHints>

#include "MainWindow.h"
#include "Theme.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    app.setStyle("Fusion");                                   // consistent base for the stylesheet
    app.styleHints()->setColorScheme(Qt::ColorScheme::Light); // light theme only, even if Windows is dark
    app.setFont(QFont("Segoe UI", 10));
    app.setStyleSheet(appStyleSheet());

    MainWindow window;
    window.show();
    return app.exec();
}
