#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpSocket>
#include <QPushButton>
#include <QLineEdit>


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
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent *event) override;
private:
    Ui::MainWindow *ui;
    QTcpSocket* socket;
    QList<QPushButton*> but;
    QList<QLineEdit*> edit;
    QList<QList<int>> pole = {{0,0,0}, {0,0,0}, {0,0,0}};
    int screen = 0;
    int t = 0;
    bool move = 0;
    void screen0();
    void screen1();
    void screen3();
};
#endif // MAINWINDOW_H
