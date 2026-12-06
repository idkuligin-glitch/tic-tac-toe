#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMessageBox>
#include <QPainter>
#include <QMouseEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    socket = new QTcpSocket;
    QObject::connect(socket, &QTcpSocket::readyRead, this, [this](){
        QByteArray a = socket->readAll();
        if (screen==1 || screen==2){
            if(a=="1"){
                screen = 3;
                screen3();
                return;
            }
            else{
                if (screen==1){
                    QMessageBox::warning(this, "Ошибка ввода", "Такое имя сервера уже существует");
                }
                else{
                    QMessageBox::warning(this, "Ошибка ввода", "Не правильное имя сервера или пароль");
                }
            }
        }
        if (screen==3){
            if(a[0]=='0'){
                move=1;
            }
            else if(a[0] == '1'){
                move=1;
                int y = a[1]-'0';
                int x = a[2] - '0';
                if (t==-1){
                    pole[y][x] = 1;
                }
                else{
                    pole[y][x] = -1;
                }
                update();

            }
            else if(a[0]=='2'){
                move = 0;
                if (a[1]=='0'){
                    if (t==1){
                        QMessageBox::information(this, "Победа", "поздравляем с победой");
                    }
                    else{
                        QMessageBox::information(this, "Поражение", "удачи в следующий раз");
                    }
                }
                else if (a[1]=='1'){
                    if (t==-1){
                        QMessageBox::information(this, "Победа", "поздравляем с победой");
                    }
                    else{
                        QMessageBox::information(this, "Поражение", "удачи в следующий раз");
                    }
                }
                else if (a[1]=='2'){
                    QMessageBox::information(this, "Ничья", "удачи в следующий раз");
                }
                else if (a[1]=='3'){
                    QMessageBox::information(this, "Оппонент отключился", "можете считать это победой)");
                }
                pole = {{0,0,0}, {0,0,0}, {0,0,0}};
                screen=0;
                screen0();
            }
        }
    });
    socket->connectToHost("192.168.1.42",6767);
    screen0();
}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::screen0(){
    t=0;
    update();
    for (auto i:but){
        delete i;
    }
    for (auto i:edit){
        delete i;
    }
    edit={};
    but={};
    QPushButton *but1 = new QPushButton(this);
    but1->setText("Create");
    but1->setGeometry(this->width()/2-100, this->height()/2-75, 200,100);
    QPushButton *but2 = new QPushButton(this);
    but2->setText("Join");
    but2->setGeometry(this->width()/2-100, this->height()/2+25, 200,100);
    QObject::connect(but1, &QPushButton::clicked, this, [this](){
        screen = 1;
        t=1;
        screen1();
    });
    QObject::connect(but2, &QPushButton::clicked, this, [this](){
        screen = 2;
        t=-1;
        screen1();
    });
    but1->show();
    but2->show();
    but.append(but1);
    but.append(but2);
}
void MainWindow::screen1(){
    update();
    for (auto i:but){
        delete i;
    }
    but={};
    for (auto i:edit){
        delete i;
    }
    edit={};
    QLineEdit *line1 = new QLineEdit(this);
    QLineEdit *line2 = new QLineEdit(this);
    line1->setGeometry(this->width()/2-100, this->height()/2-75, 200,100);
    line2->setGeometry(this->width()/2-100, this->height()/2+25, 200,100);
    QPushButton *but1 = new QPushButton(this);
    if(screen==1){
        but1->setText("Create");
    }
    else{
        but1->setText("Join");
    }
    but1->setGeometry(this->width()/2-100, this->height()/2+75+100, 200,100);
    QObject::connect(but1, &QPushButton::clicked, this, [this,line1,line2](){
        QString name = line1->text();
        QString password = line2->text();
        if(name.isEmpty() || password.isEmpty()){
            QMessageBox::warning(this, "Ошибка ввода", "Заполните все поля");
        }
        else if(name.contains(' ') || password.contains(' ')){
            QMessageBox::warning(this, "Ошибка ввода", "Используются пробелы");
        }
        else{
            if (screen==1){
                socket->write("0"+name.toUtf8()+" "+password.toUtf8()+" ");
            }
            else{
                socket->write("1"+name.toUtf8()+" "+password.toUtf8()+" ");
            }

        }
    });
    but1->show();
    line1->show();
    line2->show();
    but.append(but1);
    edit.append(line1);
    edit.append(line2);
}
void MainWindow::screen3(){
    update();
    for (auto i:but){
        delete i;
    }
    but={};
    for (auto i:edit){
        delete i;
    }
    edit={};
}

void MainWindow::paintEvent(QPaintEvent* event){
    QPainter p(this);
    if (screen==3){
        p.setPen(QPen(10));
        int h = this->height()/3;
        int w = this->width()/3;
        p.drawLine(25,h, this->width()-25, h);
        p.drawLine(25,h*2, this->width()-25, h*2);
        p.drawLine(this->width()/3, 25, this->width()/3, this->height()-25);
        p.drawLine(w*2, 25, w*2, this->height()-25);
        for(int i = 0; i<3; i++){
            for (int j = 0; j<3; j++){
                int x1 = w*j+35;
                int y1 = h*i+35;
                int x2 = w*(j+1)-35;
                int y2 = h*(i+1)-35;
                if(pole[i][j]==1){
                    p.setPen(QPen(Qt::red, 5));
                    p.drawLine(x1, y1, x2, y2);
                    p.drawLine(x2, y1, x1, y2);
                }
                else if(pole[i][j]==-1){
                    p.setPen(QPen(Qt::blue, 5));
                    p.drawEllipse(QRect(x1, y1, x2 - x1, y2 - y1));
                }
            }
        }
    }
}
void MainWindow::mousePressEvent(QMouseEvent *event){
    if (screen==3 && event->button()==Qt::LeftButton && move){
        int h = this->height()/3;
        int w = this->width()/3;
        if(h!=0 && w!=0){
            int x = event->pos().x()/w;
            int y = event->pos().y()/h;
            if(x>=0 &&x<3&&y>=0&&y<3 && pole[y][x]==0){
                pole[y][x]=t;
                socket->write("2" + QString::number(y).toUtf8() + QString::number(x).toUtf8());
                move = 0;
                update();
            }
        }
    }
}
