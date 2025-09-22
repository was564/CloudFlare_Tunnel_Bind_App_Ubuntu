#include "mainWindow.h"

#include <QtWidgets>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Cloudflare Tunnel Bind Client");
    resize(630, 490);

    createMenuBar();
    createTrayIcon();
    setupUI();

    // 시그널과 슬롯 연결 (이벤트 핸들링)
    connect(startButton, &QPushButton::clicked, this, &MainWindow::startTunnel);
    connect(stopButton, &QPushButton::clicked, this, &MainWindow::stopTunnel);
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI()
{
    // 메인 위젯 및 레이아웃 설정
    QWidget *centralWidget = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // 버튼 레이아웃
    QHBoxLayout *buttonLayout = new QHBoxLayout;
    startButton = new QPushButton(tr("시작"));
    stopButton = new QPushButton(tr("중단"));
    startButton->setFixedSize(98, 41);
    stopButton->setFixedSize(98, 41);
    buttonLayout->addWidget(startButton);
    buttonLayout->addWidget(stopButton);
    buttonLayout->addStretch();

    // 탭 위젯
    tabWidget = new QTabWidget;

    // Cmd 출력 탭
    cmdOutput = new QTextEdit;
    cmdOutput->setReadOnly(true);
    tabWidget->addTab(cmdOutput, tr("Cmd 출력"));

    // 터널 리스트 탭
    tunnelTable = new QTableWidget;
    tunnelTable->setColumnCount(4);
    tunnelTable->setHorizontalHeaderLabels({"Protocol", "Hostname", "Local Bind Url", "Port"});
    tunnelTable->insertRow(0);
    tunnelTable->setItem(0, 0, new QTableWidgetItem("TCP"));
    tunnelTable->setItem(0, 2, new QTableWidgetItem("localhost"));
    tunnelTable->setItem(0, 3, new QTableWidgetItem("10001"));
    tunnelTable->insertRow(1);
    tunnelTable->setItem(1, 0, new QTableWidgetItem("TCP"));
    tunnelTable->setItem(1, 2, new QTableWidgetItem("localhost"));
    tunnelTable->setItem(1, 3, new QTableWidgetItem("10002"));
    tunnelTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    tunnelTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tabWidget->addTab(tunnelTable, tr("터널 리스트"));

    mainLayout->addLayout(buttonLayout);
    mainLayout->addWidget(tabWidget);
    setCentralWidget(centralWidget);
}

void MainWindow::createMenuBar()
{
    // 파일 메뉴
    QMenu *fileMenu = menuBar()->addMenu(tr("파일"));
    QAction *startAction = new QAction(tr("시작"), this);
    QAction *stopAction = new QAction(tr("중단"), this);
    QAction *exitAction = new QAction(tr("종료"), this);
    connect(startAction, &QAction::triggered, this, &MainWindow::startTunnel);
    connect(stopAction, &QAction::triggered, this, &MainWindow::stopTunnel);
    connect(exitAction, &QAction::triggered, this, &MainWindow::exitApp);
    fileMenu->addAction(startAction);
    fileMenu->addAction(stopAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);

    // 언어 메뉴
    QMenu *langMenu = menuBar()->addMenu(tr("언어"));
    langMenu->addAction(tr("한국어"));
    langMenu->addAction(tr("English"));
}

void MainWindow::createTrayIcon()
{
    trayIcon = new QSystemTrayIcon(this);
    // Qt 기본 아이콘 사용, 실제 아이콘 파일이 있다면 QIcon(":/path/to/icon.ico")
    trayIcon->setIcon(this->style()->standardIcon(QStyle::SP_ComputerIcon));
    trayIcon->setToolTip("Cloudflare Tunnel Bind Client");

    QMenu *trayMenu = new QMenu(this);
    QAction *startAction = new QAction(tr("시작"), this);
    QAction *stopAction = new QAction(tr("중단"), this);
    QAction *exitAction = new QAction(tr("종료"), this);
    connect(startAction, &QAction::triggered, this, &MainWindow::startTunnel);
    connect(stopAction, &QAction::triggered, this, &MainWindow::stopTunnel);
    connect(exitAction, &QAction::triggered, this, &MainWindow::exitApp);
    
    trayMenu->addAction(startAction);
    trayMenu->addAction(stopAction);
    trayMenu->addSeparator();
    trayMenu->addAction(exitAction);

    trayIcon->setContextMenu(trayMenu);
    trayIcon->show();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    // 윈도우를 닫는 대신 숨김 처리
    if (isVisible()) {
        event->ignore();
        hide();
        trayIcon->showMessage(
            "Cloudflare Tunnel Bind Client",
            "프로그램이 시스템 트레이에서 계속 실행 중입니다.",
            QSystemTrayIcon::Information,
            2000
        );
    }
}

void MainWindow::startTunnel()
{
    cmdOutput->append("터널 시작 로직을 여기에 구현합니다.");
}

void MainWindow::stopTunnel()
{
    cmdOutput->append("터널 중단 로직을 여기에 구현합니다.");
}

void MainWindow::exitApp()
{
    qApp->quit();
}