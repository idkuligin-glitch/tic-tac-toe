#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QList>
#include <QHostAddress>
#include <QDebug>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    server = new QTcpServer;
    QObject::connect(server, &QTcpServer::newConnection, this, &MainWindow::onConnection);
    if(!server->listen(QHostAddress::Any, 6767)){
        qDebug()<<server->errorString();
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onConnection(){
    QTcpSocket *socket = server->nextPendingConnection();
    QObject::connect(socket, &QTcpSocket::readyRead, this, [this, socket, id = -1]() mutable{//mutable делает id не статичным и позволяет лямбде ее запоминать
        QByteArray a = socket->readAll();
        QString b = QString::fromUtf8(a);
        if(b[0]=='0'){
            QString name = "";
            int c = 1;
            for (int i = 1; b[i]!=' '; i++){
                name+=b[i];
                c=i;
            }
            QString password = "";
            for (int i = c+2; b[i]!=' '; i++){
                password+=b[i];
            }
            bool f = 1;
            for(int i = 0; i<lobby.length(); i++){
                if(lobby[i].name==name){
                    socket->write("0");
                    f=0;

                    break;
                }
            }
            if (f){
                socket->write("1");
                Lobby l;
                l.name=name;
                l.password=password;
                l.players[0]=socket;
                lobby.append(l);
                id = lobby.length()-1;
            }
        }
        else if(b[0]=='1'){
            QString name = "";
            int c = 1;
            for (int i = 1; b[i]!=' '; i++){
                name+=b[i];
                c=i;
            }
            QString password = "";
            for (int i = c+2; b[i]!=' '; i++){
                password+=b[i];
            }
            bool f = 1;
            for(int i = 0; i<lobby.length(); i++){
                if(lobby[i].name==name){
                    if(password==lobby[i].password && !lobby[i].finished && lobby[i].players[1]==nullptr){
                        id = i;
                        socket->write("1");
                        lobby[id].players[1]=socket;
                        lobby[id].players[0]->write("0");
                    }
                    else{
                        socket->write("0");
                    }
                    f = 0;
                    break;
                }
            }
            if (f){
                socket->write("0");
            }
        }
        else if(b[0]=='2'){
            if (lobby[id].finished) return;
            int y = a[1]-'0';
            int x = a[2] - '0';
            lobby[id].check[8]+=1;
            lobby[id].pole[y][x] = lobby[id].turn.toInt();
            lobby[id].check[y]+=lobby[id].turn.toInt();
            lobby[id].check[x+3]+=lobby[id].turn.toInt();
            if(x==y) lobby[id].check[6]+=lobby[id].turn.toInt();
            if(2-x==y) lobby[id].check[7]+=lobby[id].turn.toInt();
            int w = 0;
            for (int i = 0; i<8; i++){
                if (lobby[id].check[i]==-3) w=-1;
                if (lobby[id].check[i]==3) w=1;
            }

            if (w!=0){
                lobby[id].finished=1;
                lobby[id].name="";
                QByteArray z = "2";
                if(w==-1){
                    z.append("0");
                }
                else{
                    z.append("1");
                }
                socket->write(z);
                lobby[id].players[0]->write(z);
                lobby[id].players[1]->write(z);
                lobby[id].players[0] = nullptr;
                lobby[id].players[1] = nullptr;
            }
            else if (lobby[id].check[8]==9){
                lobby[id].finished=1;
                lobby[id].name="";
                lobby[id].players[0]->write("22");
                lobby[id].players[1]->write("22");
                lobby[id].players[0] = nullptr;
                lobby[id].players[1] = nullptr;
            }
            else{
                QByteArray z = "1";
                z.append(a[1]);
                z.append(a[2]);
                if (lobby[id].turn=="-1"){
                    lobby[id].turn="1";
                    lobby[id].players[1]->write(z);
                }
                else{
                    lobby[id].turn="-1";
                    lobby[id].players[0]->write(z);
                }
            }

        }

    });
    QObject::connect(socket, &QTcpSocket::disconnected, this, [this, socket](){
        for (auto &i : lobby) {
            if (i.players[0] == socket) {
                i.players[0] = nullptr;
                if (i.players[1]) i.players[1]->write("23");
                i.finished=1;
                i.name="";
            }
            else if (i.players[1] == socket) {
                i.players[1] = nullptr;
                if (i.players[0]) i.players[0]->write("23");
                i.finished=1;
                i.name="";
            }
        }
    });
}