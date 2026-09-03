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
        void actualiserCours();
        void actualiserListeSalles();
    void rechercherSalles();
    void rechercherCours();
    void reinitialiserRechercheSalle();
    void reinitialiserRechercheCours();
    bool formulaireValide();
        bool formulaireCoursValide();
    void viderFormulaire();
        void viderFormulaireCours();

private slots:
    void ajouterSalle();
    void modifierSalle();
    void supprimerSalle();
    void chargerSalleSelectionnee(const QModelIndex &index);
        void ajouterCours();
        void modifierCours();
        void supprimerCours();
        void chargerCoursSelectionne(const QModelIndex &index);

private:
    Ui::MainWindow *ui;
    QSqlQueryModel *modelSalles;
        QSqlQueryModel *modelCours;
    int idSalleSelectionnee = -1;
        int idCoursSelectionne = -1;
};
#endif // MAINWINDOW_H
