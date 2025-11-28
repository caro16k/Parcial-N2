#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QVector>

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void plot();
    void Energia();
    void Evaluar();

private:
    Ui::MainWindow *ui;
    QVector<double> Coordx;
    QVector<double> Coordy;
    QVector<double> Tiempo;
    QVector<double> Bateria;

};
#endif // MAINWINDOW_H
