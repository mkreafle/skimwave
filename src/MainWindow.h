#pragma once
#include <QList>
#include <QMainWindow>

class QAction;
class QComboBox;
class QDockWidget;
class QPlainTextEdit;
class QStackedWidget;

class MainWindow : public QMainWindow {
public:
    MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    QDockWidget *addPanel(const QString &id, const QString &title, QWidget *content);
    void buildToolbar();
    void buildPanels();
    void buildMenus();
    void changeMode();
    void saveLayout();
    void loadLayout();
    void resetLayout();
    void setLocked(bool locked);
    void stopTransmit();

    QComboBox *m_mode = nullptr;
    QAction *m_tx = nullptr;
    QStackedWidget *m_receive = nullptr;
    QPlainTextEdit *m_transmit = nullptr;
    QList<QDockWidget *> m_docks;
    QByteArray m_defaultLayout;
    QString m_group;
};
