#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpServer>
#include <QTcpSocket>
#include <QList>


struct Lobby{
    QString  name, password, turn = "-1";
    QTcpSocket *players[2] = {nullptr, nullptr};
    QList<QList<int>> pole = {{0,0,0},{0,0,0},{0,0,0}};
    QList<int> check = {0,0,0,0,0,0,0,0,0};
    bool finished=0;
};

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
    QTcpServer *server;
    QList<Lobby> lobby;
    void onConnection();
};
#endif // MAINWINDOW_H
