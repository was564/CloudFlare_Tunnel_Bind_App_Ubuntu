#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSystemTrayIcon>

// 위젯 클래스 전방 선언
class QPushButton;
class QTextEdit;
class QTableWidget;
class QTabWidget;
class QCloseEvent;
class QMenu;

class MainWindow : public QMainWindow
{
    Q_OBJECT // Qt의 시그널/슬롯 기능을 사용하기 위해 필수

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    // 윈도우 닫기 이벤트를 재정의하기 위한 함수
    void closeEvent(QCloseEvent *event) override;

private slots:
    // 버튼, 메뉴 클릭 시 호출될 함수들
    void startTunnel();
    void stopTunnel();
    void exitApp();

private:
    // UI 요소들을 생성하는 함수
    void createMenuBar();
    void createTrayIcon();
    void setupUI();

    // 멤버 변수 (UI 위젯 포인터)
    QPushButton *startButton;
    QPushButton *stopButton;
    QTextEdit *cmdOutput;
    QTableWidget *tunnelTable;
    QTabWidget *tabWidget;
    QSystemTrayIcon *trayIcon;
};

#endif // MAINWINDOW_H