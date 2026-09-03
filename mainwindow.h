#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QItemSelection;
class QModelIndex;
class QSqlQueryModel;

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

private:
    void actualiserSalles();
    bool formulaireValide();
    void viderFormulaire();

private slots:
    void ajouterSalle();
    void modifierSalle();
    void supprimerSalle();
    void chargerSalleSelectionnee(const QModelIndex &index);

private:
    Ui::MainWindow *ui;
    QSqlQueryModel *modelSalles;
    int idSalleSelectionnee = -1;
};
#endif // MAINWINDOW_H
