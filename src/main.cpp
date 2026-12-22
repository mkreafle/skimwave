#include <QApplication>
#include <QPalette>
#include <QStyleFactory>
#include "MainWindow.h"

static void applyDarkTheme(QApplication &app) {
    app.setStyle(QStyleFactory::create("Fusion"));
    const QColor window("#171a21"), base("#1b2838"), button("#2a3f5a"),
                 text("#c7d5e0"), accent("#66c0f4"), dim("#6b7785");
    QPalette p;
    p.setColor(QPalette::Window, window);
    p.setColor(QPalette::Base, base);
    p.setColor(QPalette::AlternateBase, window);
    p.setColor(QPalette::Button, button);
    for (auto role : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText})
        p.setColor(role, text);
    p.setColor(QPalette::Highlight, accent);
    p.setColor(QPalette::HighlightedText, window);
    p.setColor(QPalette::PlaceholderText, dim);
    for (auto role : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText})
        p.setColor(QPalette::Disabled, role, dim);
    app.setPalette(p);
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setOrganizationName("mkreafle");
    app.setApplicationName("SkimWave");
    app.setDesktopFileName("io.github.mkreafle.SkimWave");
    applyDarkTheme(app);
    MainWindow window;
    window.show();
    return app.exec();
}
