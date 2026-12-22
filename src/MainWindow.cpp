#include "MainWindow.h"
#include "Waterfall.h"
#include <QtWidgets>

MainWindow::MainWindow() {
    setWindowTitle("SkimWave");
    resize(1280, 800);
    setDockNestingEnabled(true);
    buildToolbar();
    buildPanels();
    buildMenus();
    m_defaultLayout = saveState();

    QSettings s;
    restoreGeometry(s.value("geometry").toByteArray());
    m_mode->setCurrentText(s.value("mode", "PSK31").toString());
    changeMode();
    connect(m_mode, &QComboBox::currentTextChanged, this, [this] { changeMode(); });
    setLocked(s.value("locked", false).toBool());

    auto *esc = new QShortcut(Qt::Key_Escape, this);
    esc->setContext(Qt::ApplicationShortcut);
    connect(esc, &QShortcut::activated, this, [this] { stopTransmit(); });
    statusBar()->showMessage("No radio connected (UI shell)");
}

void MainWindow::buildToolbar() {
    auto *bar = addToolBar("Radio");
    bar->setObjectName("radioBar");
    bar->setMovable(false);
    bar->toggleViewAction()->setEnabled(false);
    bar->setContextMenuPolicy(Qt::PreventContextMenu);

    auto *profile = new QComboBox;
    profile->addItems({"IC-705", "FT-991A"});
    bar->addWidget(profile);
    bar->addWidget(new QLabel("  14.070.000 MHz (sample)  "));

    m_mode = new QComboBox;
    m_mode->addItems({"CW", "RTTY", "PSK31", "PSK63", "Olivia", "MFSK16",
                      "FT8", "FT4", "SSTV", "AX.25", "APRS"});
    bar->addWidget(m_mode);
    bar->addWidget(new QCheckBox("Auto-detect"));
    bar->addSeparator();

    m_tx = bar->addAction("TX (demo)");
    m_tx->setCheckable(true);
    connect(m_tx, &QAction::toggled, this, [this](bool on) {
        m_mode->setEnabled(!on);
        statusBar()->showMessage(on ? "Transmitting (simulated)" : "Receiving");
    });
    connect(bar->addAction("STOP"), &QAction::triggered, this, [this] { stopTransmit(); });
}

QDockWidget *MainWindow::addPanel(const QString &id, const QString &title, QWidget *content) {
    auto *dock = new QDockWidget(title, this);
    dock->setObjectName(id);   // required for saveState()
    dock->setWidget(content);
    addDockWidget(Qt::TopDockWidgetArea, dock);
    m_docks << dock;
    return dock;
}

void MainWindow::buildPanels() {
    m_receive = new QStackedWidget;
    auto *rxText = new QPlainTextEdit;
    rxText->setReadOnly(true);
    rxText->setPlaceholderText("Decoded text will appear here.");
    auto *ft = new QTableWidget(0, 4);
    ft->setHorizontalHeaderLabels({"UTC", "SNR", "Hz", "Message"});
    ft->horizontalHeader()->setStretchLastSection(true);
    auto *image = new QLabel("Received images will appear here.");
    image->setAlignment(Qt::AlignCenter);
    auto *packets = new QPlainTextEdit;
    packets->setReadOnly(true);
    packets->setPlaceholderText("Received packets will appear here.");
    for (QWidget *page : {static_cast<QWidget *>(rxText), static_cast<QWidget *>(ft),
                          static_cast<QWidget *>(image), static_cast<QWidget *>(packets)})
        m_receive->addWidget(page);

    auto *txBox = new QWidget;
    auto *txLayout = new QVBoxLayout(txBox);
    m_transmit = new QPlainTextEdit;
    m_transmit->setPlaceholderText("Type text to send.");
    txLayout->addWidget(m_transmit);
    auto *macros = new QHBoxLayout;
    const QList<QPair<QString, QString>> list = {
        {"CQ", "CQ CQ de N0CALL N0CALL K\n"},
        {"Reply", "de N0CALL "},
        {"73", "73 de N0CALL SK\n"}};
    for (const auto &[name, text] : list) {
        auto *button = new QPushButton(name);
        connect(button, &QPushButton::clicked, this,
                [this, text] { m_transmit->insertPlainText(text); });
        macros->addWidget(button);
    }
    txLayout->addLayout(macros);

    auto *signalList = new QListWidget;
    signalList->addItems({"1000 Hz  PSK31 (sample)", "1650 Hz  RTTY (sample)"});

    auto *log = new QWidget;
    auto *form = new QFormLayout(log);
    for (const char *field : {"Call", "Name", "RST sent", "RST received"})
        form->addRow(field, new QLineEdit);

    auto *waterfall = new Waterfall;
    waterfall->onTune = [this](int hz) {
        statusBar()->showMessage(QString("Tuned to %1 Hz").arg(hz));
    };

    auto *rx = addPanel("receive", "Receive", m_receive);
    auto *logDock = addPanel("log", "Log entry", log);
    splitDockWidget(rx, logDock, Qt::Horizontal);
    splitDockWidget(logDock, addPanel("signals", "Signals heard", signalList), Qt::Vertical);
    splitDockWidget(rx, addPanel("transmit", "Transmit", txBox), Qt::Vertical);
    addDockWidget(Qt::BottomDockWidgetArea, addPanel("waterfall", "Waterfall", waterfall));
    resizeDocks({rx, logDock}, {900, 320}, Qt::Horizontal);
}

void MainWindow::buildMenus() {
    auto *view = menuBar()->addMenu("&View");
    for (auto *dock : m_docks)
        view->addAction(dock->toggleViewAction());
    view->addSeparator();
    auto *lock = view->addAction("Lock layout");
    lock->setCheckable(true);
    lock->setChecked(QSettings().value("locked", false).toBool());
    connect(lock, &QAction::toggled, this, [this](bool on) {
        QSettings().setValue("locked", on);
        setLocked(on);
    });
    connect(view->addAction("Reset this layout"), &QAction::triggered,
            this, [this] { resetLayout(); });
}

static QString groupFor(const QString &mode) {
    if (mode == "FT8" || mode == "FT4") return "weak";
    if (mode == "SSTV") return "image";
    if (mode == "AX.25" || mode == "APRS") return "packet";
    return "keyboard";
}

void MainWindow::changeMode() {
    const QString group = groupFor(m_mode->currentText());
    QSettings().setValue("mode", m_mode->currentText());
    if (group == m_group) return;
    if (!m_group.isEmpty()) saveLayout();
    m_group = group;
    const QStringList pages = {"keyboard", "weak", "image", "packet"};
    m_receive->setCurrentIndex(pages.indexOf(group));
    loadLayout();
}

void MainWindow::saveLayout() {
    QSettings().setValue("layouts/" + m_group, saveState());
}

void MainWindow::loadLayout() {
    const QByteArray state = QSettings().value("layouts/" + m_group).toByteArray();
    if (state.isEmpty() || !restoreState(state))
        restoreState(m_defaultLayout);
    // Bring back floating panels stranded on a monitor that is gone.
    for (auto *dock : m_docks) {
        if (dock->isFloating() && !QGuiApplication::screenAt(dock->frameGeometry().center()))
            dock->setFloating(false);
    }
}

void MainWindow::resetLayout() {
    QSettings().remove("layouts/" + m_group);
    restoreState(m_defaultLayout);
}

void MainWindow::setLocked(bool locked) {
    const auto features = locked ? QDockWidget::NoDockWidgetFeatures
        : QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable
              | QDockWidget::DockWidgetFloatable;
    for (auto *dock : m_docks)
        dock->setFeatures(features);
}

void MainWindow::stopTransmit() {
    m_tx->setChecked(false);
}

void MainWindow::closeEvent(QCloseEvent *event) {
    saveLayout();
    QSettings().setValue("geometry", saveGeometry());
    QMainWindow::closeEvent(event);
}
