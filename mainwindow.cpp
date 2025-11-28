#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QVector>
#include <stdio.h>
#include <iostream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //conects
    connect(ui->Plotbutton, SIGNAL(clicked(bool)), this, SLOT(plot()));
    connect(ui->computebutton, SIGNAL(clicked(bool)), this, SLOT(Energia()));
    connect(ui->evaluar, SIGNAL(clicked(bool)), this, SLOT(Evaluar()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow:: plot(){
    FILE *f = fopen("registro_dron.dat", "rb");

    if(f == NULL){
        std::cout << "ERROR< no se pudo abrir el archivo";
        return;
    }

    float aux;

    fseek(f, 0, SEEK_SET);

    while(fread(&aux, sizeof(aux), 1, f) == 1){
        Coordx.append((double)aux);
        fread(&aux, sizeof(aux), 1, f);
        Coordy.append((double)aux);
        fread(&aux, sizeof(aux), 1, f);
        Tiempo.append((double)aux);
        fread(&aux, sizeof(aux), 1, f);
        Bateria.append((double)aux);
    }
    fclose(f);

    if(ui->widget1->graphCount() == 0){
        ui->widget1->addGraph();
    } else {
        ui->widget1->clearGraphs();
        ui->widget1->addGraph();
    }
    if(ui->widget2->graphCount() == 0){
        ui->widget2->addGraph();
    } else {
        ui->widget2->clearGraphs();
        ui->widget2->addGraph();
    }
    if(ui->widget3->graphCount() == 0){
        ui->widget3->addGraph();
    } else {
        ui->widget3->clearGraphs();
        ui->widget3->addGraph();
    }

    ui->widget1->graph(0)->addData(Tiempo, Coordx);
    ui->widget1->graph(0)->rescaleAxes();

    ui->widget2->graph(0)->addData(Tiempo, Coordy);
    ui->widget2->graph(0)->rescaleAxes();

    ui->widget3->graph(0)->addData(Tiempo, Bateria);
    ui->widget3->graph(0)->rescaleAxes();

    ui->widget1->replot();
    ui->widget2->replot();
    ui->widget3->replot();
}

void MainWindow:: Energia(){
    double tmax = ui->tmax->text().toDouble();
    double tmin = ui->tmin->text().toDouble();
    int N = Tiempo.size();
    double dt = tmax-tmin;

    double area = 0.0;
    for( int i=0; i<(N-1) ; i++){
        area+= (Bateria[i]+Bateria[i+1])*dt/2.0;
    }
    ui->enegy->setText(QString::number(area, 'f', 3) + "J");

}

void MainWindow:: Evaluar(){
    double time = ui->timeline->text().toDouble();
    int N = Tiempo.size();
    //veo cual es el valor maximo de t y cual el valor minimo para limitar el rango
    double max = Tiempo[0];
    double min = Tiempo[0];
    for(int i=1; i < N; i++){
        if(max < Tiempo[i]){
            max = Tiempo[i];
        }
        if(min > Tiempo[i]){
            min = Tiempo[i];
        }
    }

    if((time<min) || (time>max)){
        std::cout <<"ERROR";
        return;
    }

    for(int i=1; i<N; i++){
        if((Tiempo[i-1]<time) && (Tiempo[i]>time)){
            double t1 = Tiempo[i-1];
            double t2 = Tiempo[i];

            qDebug() << t1;
            qDebug() << t2;

            double cx1 = Coordx[i-1];
            double cx2 = Coordx[i];
            qDebug() <<cx1;
            qDebug() <<cx2;
            double puntox = cx1 + ((cx2-cx1)/(t2-t1)*(time - t1));
            ui->coorx->setText(QString::number(puntox, 'f', 3));

            double cy1 = Coordy[i-1];
            double cy2 = Coordy[i];
            qDebug() <<cy1;
            qDebug() <<cy2;
            double puntoy = cy1 + ((cy2-cy1)/(t2-t1)*(time - t1));
            ui->coory->setText(QString::number(puntoy, 'f', 3));

            double b1 = Bateria[i-1];
            double b2 = Bateria[i];
            qDebug() <<b1;
            qDebug() <<b2;
            double puntob = b1 + ((b2-b1)/(t2-t1)*(time - t1));
            ui->batter->setText(QString::number(puntob, 'f', 3));
        }
    }
}


/*como subir el parcial
 1)git init
 2) git add.
 3)git commit -m "Primer commit del proyecto de motor"
 4)git remote add origin [URL_DEL_REPOSITORIO.git]
 5)git branch -M main
 6)git push -u origin main
*/
