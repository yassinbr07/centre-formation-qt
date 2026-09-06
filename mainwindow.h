#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <QStringList>

class QItemSelection;
class QModelIndex;
class QSqlQueryModel;
class QChartView;
class QTabWidget;
class QDateTimeEdit;
class QLabel;
class QLineEdit;
class QPushButton;
class QTableView;
class QSpinBox;
class QComboBox;
class QTimer;
class QTextBrowser;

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
    void verifierDisponibilites();
    void envoyerDemandeAssistantSalles();
    void actualiserAlertes();
    void rafraichirStatistiquesSalles();
    void rafraichirStatistiquesCours();
    void afficherStatistiquesSalle(int index);
    void afficherStatistiquesCours(int index);
    void rechercherSalles();
    void rechercherCours();
    bool exporterModelePdf(QSqlQueryModel *model, const QString &nomFichier,
                           const QString &sousTitre, const QStringList &entetes,
                           bool datesCours);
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
        void exporterSallesPdf();
        void exporterCoursPdf();

private:
    Ui::MainWindow *ui = nullptr;
    QSqlQueryModel *modelSalles = nullptr;
    QSqlQueryModel *modelCours = nullptr;
    QTabWidget *ongletsSalles = nullptr;
    QTabWidget *ongletsCours = nullptr;
    QChartView *vueGraphiqueSalles = nullptr;
    QChartView *vueGraphiqueCours = nullptr;
    QDateTimeEdit *dateDebutDisponibilites = nullptr;
    QDateTimeEdit *dateFinDisponibilites = nullptr;
    QPushButton *boutonVerifierDisponibilites = nullptr;
    QTableView *tableDisponibilites = nullptr;
    QSqlQueryModel *modelDisponibilites = nullptr;
    QSqlQueryModel *modelAssistantSalles = nullptr;
    QTextBrowser *historiqueAssistantSalles = nullptr;
    QLineEdit *demandeAssistantSalles = nullptr;
    QPushButton *boutonAssistantSalles = nullptr;
    QTableView *tableAssistantSalles = nullptr;
    QSqlQueryModel *modelAlertes = nullptr;
    QSpinBox *delaiAlertes = nullptr;
    QPushButton *boutonActualiserAlertes = nullptr;
    QLabel *messageAlertes = nullptr;
    QTableView *tableAlertes = nullptr;
    QTimer *timerActualisationCours = nullptr;
    int idSalleSelectionnee = -1;
    int idCoursSelectionne = -1;
};
#endif // MAINWINDOW_H
