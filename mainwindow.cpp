#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "salle.h"
#include "cours.h"

#include <QFileInfo>
#include <QFrame>
#include <QFont>
#include <QItemSelectionModel>
#include <QHeaderView>
#include <QMessageBox>
#include <QModelIndex>
#include <QPageLayout>
#include <QPageSize>
#include <QPalette>
#include <QPainter>
#include <QPointer>
#include <QFileDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPrinter>
#include <QRegularExpression>
#include <QSqlQueryModel>
#include <QTabWidget>
#include <QTimer>
#include <QTextBrowser>
#include <QTextDocument>
#include <QTextStream>
#include <QVBoxLayout>

#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QValueAxis>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , modelSalles(nullptr)
    , modelCours(nullptr)
    , ongletsSalles(nullptr)
    , ongletsCours(nullptr)
    , vueGraphiqueSalles(nullptr)
    , vueGraphiqueCours(nullptr)
    , idSalleSelectionnee(-1)
    , idCoursSelectionne(-1)
{
    ui->setupUi(this);

    ongletsSalles = new QTabWidget(ui->tabGestionSalles);
    ui->horizontalLayoutSalles->removeWidget(ui->widgetTableauSalles);
    ongletsSalles->addTab(ui->widgetTableauSalles, "Liste");
    QWidget *pageStatistiquesSalles = new QWidget(ongletsSalles);
    QVBoxLayout *layoutStatistiquesSalles = new QVBoxLayout(pageStatistiquesSalles);
    vueGraphiqueSalles = new QChartView(pageStatistiquesSalles);
    vueGraphiqueSalles->setRenderHint(QPainter::Antialiasing);
    layoutStatistiquesSalles->addWidget(vueGraphiqueSalles);
    ongletsSalles->addTab(pageStatistiquesSalles, "Statistiques");

    QWidget *pageDisponibilitesSalles = new QWidget(ongletsSalles);
    QVBoxLayout *layoutDisponibilites = new QVBoxLayout(pageDisponibilitesSalles);
    QHBoxLayout *ligneDisponibilites = new QHBoxLayout();
    QLabel *labelDebutDisponibilites = new QLabel("Debut", pageDisponibilitesSalles);
    QLabel *labelFinDisponibilites = new QLabel("Fin", pageDisponibilitesSalles);
    dateDebutDisponibilites = new QDateTimeEdit(pageDisponibilitesSalles);
    dateFinDisponibilites = new QDateTimeEdit(pageDisponibilitesSalles);
    boutonVerifierDisponibilites = new QPushButton("Verifier", pageDisponibilitesSalles);
    boutonVerifierDisponibilites->setObjectName("boutonVerifierDisponibilites");
    dateDebutDisponibilites->setCalendarPopup(true);
    dateFinDisponibilites->setCalendarPopup(true);
    dateDebutDisponibilites->setDisplayFormat("dd/MM/yyyy HH:mm");
    dateFinDisponibilites->setDisplayFormat("dd/MM/yyyy HH:mm");
    dateDebutDisponibilites->setDateTime(QDateTime::currentDateTime());
    dateFinDisponibilites->setDateTime(dateDebutDisponibilites->dateTime().addSecs(3600));
    ligneDisponibilites->addWidget(labelDebutDisponibilites);
    ligneDisponibilites->addWidget(dateDebutDisponibilites);
    ligneDisponibilites->addWidget(labelFinDisponibilites);
    ligneDisponibilites->addWidget(dateFinDisponibilites);
    ligneDisponibilites->addWidget(boutonVerifierDisponibilites);
    layoutDisponibilites->addLayout(ligneDisponibilites);
    tableDisponibilites = new QTableView(pageDisponibilitesSalles);
    tableDisponibilites->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableDisponibilites->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableDisponibilites->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableDisponibilites->setAlternatingRowColors(true);
    layoutDisponibilites->addWidget(tableDisponibilites);
    ongletsSalles->addTab(pageDisponibilitesSalles, "Disponibilites");

    QWidget *pageAssistantSalles = new QWidget(ongletsSalles);
    pageAssistantSalles->setObjectName("pageAssistantSalles");
    QVBoxLayout *layoutAssistantSalles = new QVBoxLayout(pageAssistantSalles);
    historiqueAssistantSalles = new QTextBrowser(pageAssistantSalles);
    historiqueAssistantSalles->setObjectName("historiqueAssistantSalles");
    historiqueAssistantSalles->setPlainText(
        "Bonjour, indiquez la période recherchée.\n"
        "Exemple :\n"
        "du 06/09/2026 14:00 au 06/09/2026 16:00");
    layoutAssistantSalles->addWidget(historiqueAssistantSalles);
    QHBoxLayout *ligneAssistantSalles = new QHBoxLayout();
    demandeAssistantSalles = new QLineEdit(pageAssistantSalles);
    demandeAssistantSalles->setPlaceholderText("Ecrivez votre demande...");
    boutonAssistantSalles = new QPushButton("Envoyer", pageAssistantSalles);
    boutonAssistantSalles->setObjectName("boutonAssistantSalles");
    ligneAssistantSalles->addWidget(demandeAssistantSalles);
    ligneAssistantSalles->addWidget(boutonAssistantSalles);
    layoutAssistantSalles->addLayout(ligneAssistantSalles);
    tableAssistantSalles = new QTableView(pageAssistantSalles);
    tableAssistantSalles->setObjectName("tableAssistantSalles");
    tableAssistantSalles->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableAssistantSalles->setAlternatingRowColors(true);
    tableAssistantSalles->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layoutAssistantSalles->addWidget(tableAssistantSalles);
    ongletsSalles->addTab(pageAssistantSalles, "Assistant local");
    ui->horizontalLayoutSalles->addWidget(ongletsSalles);

    ongletsCours = new QTabWidget(ui->tabGestionCours);
    ui->horizontalLayoutCours->removeWidget(ui->widgetTableauCours);
    ongletsCours->addTab(ui->widgetTableauCours, "Liste");
    QWidget *pageStatistiquesCours = new QWidget(ongletsCours);
    QVBoxLayout *layoutStatistiquesCours = new QVBoxLayout(pageStatistiquesCours);
    vueGraphiqueCours = new QChartView(pageStatistiquesCours);
    vueGraphiqueCours->setRenderHint(QPainter::Antialiasing);
    layoutStatistiquesCours->addWidget(vueGraphiqueCours);
    ongletsCours->addTab(pageStatistiquesCours, "Statistiques");
    QWidget *pageAlertes = new QWidget(ongletsCours);
    pageAlertes->setObjectName("pageAlertes");
    QVBoxLayout *layoutAlertes = new QVBoxLayout(pageAlertes);
    QHBoxLayout *ligneAlertes = new QHBoxLayout();
    QLabel *labelDelaiAlertes = new QLabel(
        "Cours commençant dans les prochaines", pageAlertes);
    delaiAlertes = new QSpinBox(pageAlertes);
    delaiAlertes->setRange(1, 1440);
    delaiAlertes->setValue(60);
    boutonActualiserAlertes = new QPushButton("Actualiser", pageAlertes);
    boutonActualiserAlertes->setObjectName("boutonActualiserAlertes");
    messageAlertes = new QLabel(pageAlertes);
    QLabel *labelMinutesAlertes = new QLabel("minutes", pageAlertes);
    ligneAlertes->addWidget(labelDelaiAlertes);
    ligneAlertes->addWidget(delaiAlertes);
    ligneAlertes->addWidget(labelMinutesAlertes);
    ligneAlertes->addWidget(boutonActualiserAlertes);
    ligneAlertes->addWidget(messageAlertes);
    ligneAlertes->addStretch();
    layoutAlertes->addLayout(ligneAlertes);
    tableAlertes = new QTableView(pageAlertes);
    tableAlertes->setObjectName("tableAlertes");
    tableAlertes->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableAlertes->verticalHeader()->setVisible(false);
    tableAlertes->setAlternatingRowColors(true);
    tableAlertes->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layoutAlertes->addWidget(tableAlertes);
    ongletsCours->addTab(pageAlertes, "Alertes");
    ui->horizontalLayoutCours->addWidget(ongletsCours);

    setMinimumSize(1100, 700);
    ui->widgetFormulaireSalle->setMinimumWidth(360);
    ui->widgetFormulaireSalle->setMaximumWidth(430);
    ui->widgetFormulaireSalle->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
    ui->tableViewSalles->setMinimumWidth(650);
    ui->tableViewSalles->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    ui->horizontalLayoutSalles->setContentsMargins(0, 0, 0, 0);
    ui->horizontalLayoutSalles->setSpacing(18);
    ui->horizontalLayoutSalles->setStretch(0, 0);
    ui->horizontalLayoutSalles->setStretch(1, 1);

    ui->widgetFormulaireCours->setMinimumWidth(360);
    ui->widgetFormulaireCours->setMaximumWidth(430);
    ui->widgetFormulaireCours->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
    ui->tableViewCours->setMinimumWidth(650);
    ui->tableViewCours->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    ui->horizontalLayoutCours->setContentsMargins(0, 0, 0, 0);
    ui->horizontalLayoutCours->setSpacing(18);
    ui->horizontalLayoutCours->setStretch(0, 0);
    ui->horizontalLayoutCours->setStretch(1, 1);
    ui->tableViewCours->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableViewCours->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableViewCours->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableViewCours->setAlternatingRowColors(true);
    ui->tableViewCours->verticalHeader()->setVisible(false);
    ui->tableViewCours->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableViewCours->horizontalHeader()->setHighlightSections(false);

    ui->dateTimeEditDebutCours->setDateTime(QDateTime::currentDateTime());
    ui->dateTimeEditFinCours->setDateTime(ui->dateTimeEditDebutCours->dateTime().addSecs(3600));

    setStyleSheet(
        "QMainWindow, #centralwidget { background-color: #F4F7FB; }"
        "#headerWidget { background-color: #173B57; }"
        "#labelTitreApplication { color: white; font-size: 28px; font-weight: 700; }"
        "#labelSousTitreApplication { color: #C9D8E6; font-size: 14px; }"
        "QTabWidget::pane { border: none; background: #F4F7FB; }"
        "QTabBar::tab { color: #526579; background: transparent; padding: 13px 22px; "
        "font-size: 14px; font-weight: 600; border-bottom: 3px solid transparent; }"
        "QTabBar::tab:selected { color: #173B57; border-bottom-color: #1677FF; }"
        "QTabBar::tab:hover { color: #1677FF; }"
        "#tabGestionSalles, #tabGestionCours { background: #F4F7FB; }"
        "#labelTitreGestionSalles { color: #173B57; font-size: 22px; font-weight: 700; }"
        "#labelDescriptionGestionSalles { color: #64748B; font-size: 14px; }"
        "#widgetFormulaireSalle, #tableViewSalles { background: white; border: 1px solid #D5DEE8; "
        "border-radius: 10px; }"
        "#widgetFormulaireSalle QLabel, #widgetTableauSalles QLabel, #widgetFormulaireCours QLabel, #widgetTableauCours QLabel { color: #334155; background: transparent; font-size: 13px; }"
        "#widgetTableauSalles, #widgetTableauCours { background: white; border: 1px solid #D5DEE8; border-radius: 10px; }"
        "QLineEdit, QSpinBox, QComboBox { background-color: white; color: #1F2937; "
        "border: 1px solid #CBD5E1; border-radius: 6px; min-height: 36px; padding-left: 8px; }"
        "QDateTimeEdit { background-color: white; color: #1F2937; border: 1px solid #CBD5E1; "
        "border-radius: 6px; min-height: 36px; padding-left: 8px; }"
        "QLineEdit:focus, QSpinBox:focus, QComboBox:focus { border: 1px solid #1677FF; }"
        "QPushButton { min-height: 40px; color: white; border: none; border-radius: 6px; "
        "font-size: 14px; font-weight: 600; padding: 0 16px; }"
        "#pushButtonAjouterSalle { background: #22A06B; }"
        "#pushButtonAjouterSalle:hover { background: #198754; }"
        "#pushButtonModifierSalle { background: #1677FF; }"
        "#pushButtonModifierSalle:hover { background: #0D5FCC; }"
        "#pushButtonSupprimerSalle { background: #D64545; }"
        "#pushButtonSupprimerSalle:hover { background: #B93636; }"
        "#pushButtonViderSalle { background: #64748B; }"
        "#pushButtonViderSalle:hover { background: #475569; }"
        "#labelTitreGestionCours { color: #173B57; font-size: 22px; font-weight: 700; }"
        "#labelDescriptionGestionCours { color: #64748B; font-size: 14px; }"
        "#pushButtonRechercherSalle, #pushButtonRechercherCours { min-width: 130px; min-height: 38px; color: white; background: #1677FF; border-radius: 6px; }"
        "#pushButtonRechercherSalle:hover, #pushButtonRechercherCours:hover { background: #0D5FCC; }"
        "#pushButtonReinitialiserRechercheSalle, #pushButtonReinitialiserRechercheCours { min-width: 130px; min-height: 38px; color: white; background: #64748B; border-radius: 6px; }"
        "#pushButtonReinitialiserRechercheSalle:hover, #pushButtonReinitialiserRechercheCours:hover { background: #475569; }"
        "#pushButtonPdfSalles, #pushButtonPdfCours { min-height: 38px; color: white; background: #7C3AED; border: none; border-radius: 6px; }"
        "#pushButtonPdfSalles:hover, #pushButtonPdfCours:hover { background: #6D28D9; }"
        "#widgetFormulaireCours, #tableViewCours { background: white; border: 1px solid #D5DEE8; border-radius: 10px; }"
        "#widgetFormulaireCours QLabel { color: #334155; background: transparent; font-size: 13px; }"
        "#pushButtonAjouterCours { background: #22A06B; }"
        "#pushButtonAjouterCours:hover { background: #198754; }"
        "#pushButtonModifierCours { background: #1677FF; }"
        "#pushButtonModifierCours:hover { background: #0D5FCC; }"
        "#pushButtonSupprimerCours { background: #D64545; }"
        "#pushButtonSupprimerCours:hover { background: #B93636; }"
        "#pushButtonViderCours { background: #64748B; }"
        "#pushButtonViderCours:hover { background: #475569; }"
        "#boutonVerifierDisponibilites { background: #1677FF; color: white; min-height: 38px; border-radius: 6px; }"
        "#boutonAssistantSalles, #boutonActualiserAlertes { background: #22A06B; color: white; min-height: 38px; border-radius: 6px; }"
        "#pageAssistantSalles, #pageAlertes { background: #F4F7FB; }"
        "#pageAlertes QLabel { color: #334155; background: transparent; }"
        "#historiqueAssistantSalles, #tableAssistantSalles, #tableAlertes { color: #1F2937; background-color: #FFFFFF; alternate-background-color: #F1F5F9; border: 1px solid #D5DEE8; }"
        "QTableView { border: none; border-radius: 10px; gridline-color: #E7EDF3; "
        "selection-background-color: #DCEBFF; selection-color: #173B57; }"
        "QTableView::item { padding: 8px; }"
        "QHeaderView::section { color: white; background: #173B57; border: none; "
        "padding: 10px 8px; font-weight: 600; }"
        "QScrollBar:vertical { width: 10px; background: #F4F7FB; margin: 2px; }"
        "QScrollBar::handle:vertical { background: #B7C5D4; border-radius: 5px; min-height: 30px; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }"
        "QTableView#tableViewSalles { color: #1F2937; background-color: #FFFFFF; "
        "alternate-background-color: #F1F5F9; selection-background-color: #075985; "
        "selection-color: #FFFFFF; }"
        "QTableView#tableViewSalles::item:!selected { color: #1F2937; background-color: #FFFFFF; }"
        "QTableView#tableViewSalles::item:alternate:!selected { color: #1F2937; "
        "background-color: #F1F5F9; }"
        "QTableView#tableViewSalles::item:selected { color: #FFFFFF; background-color: #075985; }"
        "QTableView#tableViewCours { color: #1F2937; background-color: #FFFFFF; alternate-background-color: #F1F5F9; selection-background-color: #075985; selection-color: #FFFFFF; }"
        "QTableView#tableViewCours::item { color: #1F2937; background-color: transparent; }"
        "QTableView#tableViewCours::item:!selected { color: #1F2937; background-color: #FFFFFF; }"
        "QTableView#tableViewCours::item:alternate:!selected { color: #1F2937; background-color: #F1F5F9; }"
        "QTableView#tableViewCours::item:selected { color: #FFFFFF; background-color: #075985; }"
        );

    QPalette tablePalette = ui->tableViewSalles->palette();
    tablePalette.setColor(QPalette::Text, QColor("#1F2937"));
    tablePalette.setColor(QPalette::Base, QColor("#FFFFFF"));
    tablePalette.setColor(QPalette::AlternateBase, QColor("#F1F5F9"));
    tablePalette.setColor(QPalette::HighlightedText, QColor("#FFFFFF"));
    tablePalette.setColor(QPalette::Highlight, QColor("#075985"));
    ui->tableViewSalles->setPalette(tablePalette);

    ui->tableViewSalles->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableViewSalles->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableViewSalles->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableViewSalles->setAlternatingRowColors(true);
    ui->tableViewSalles->verticalHeader()->setVisible(false);
    ui->tableViewSalles->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableViewSalles->horizontalHeader()->setHighlightSections(false);

    QPalette coursPalette = ui->tableViewCours->palette();
    coursPalette.setColor(QPalette::Text, QColor("#1F2937"));
    coursPalette.setColor(QPalette::Base, QColor("#FFFFFF"));
    coursPalette.setColor(QPalette::AlternateBase, QColor("#F1F5F9"));
    coursPalette.setColor(QPalette::HighlightedText, QColor("#FFFFFF"));
    coursPalette.setColor(QPalette::Highlight, QColor("#075985"));
    ui->tableViewCours->setPalette(coursPalette);
    connect(ui->pushButtonAjouterSalle, &QPushButton::clicked,
            this, &MainWindow::ajouterSalle);
    connect(ui->pushButtonModifierSalle, &QPushButton::clicked,
            this, &MainWindow::modifierSalle);
    connect(ui->pushButtonSupprimerSalle, &QPushButton::clicked,
            this, &MainWindow::supprimerSalle);
    connect(ui->pushButtonViderSalle, &QPushButton::clicked,
            this, &MainWindow::viderFormulaire);
    connect(ui->tableViewSalles, &QTableView::clicked,
            this, &MainWindow::chargerSalleSelectionnee);
        connect(ongletsSalles, &QTabWidget::currentChanged,
            this, &MainWindow::afficherStatistiquesSalle);
            connect(boutonVerifierDisponibilites, &QPushButton::clicked,
                this, &MainWindow::verifierDisponibilites);
                connect(boutonAssistantSalles, &QPushButton::clicked,
                    this, &MainWindow::envoyerDemandeAssistantSalles);
                connect(demandeAssistantSalles, &QLineEdit::returnPressed,
                    this, &MainWindow::envoyerDemandeAssistantSalles);
        connect(ui->pushButtonRechercherSalle, &QPushButton::clicked,
            this, &MainWindow::rechercherSalles);
        connect(ui->pushButtonReinitialiserRechercheSalle, &QPushButton::clicked,
            this, &MainWindow::reinitialiserRechercheSalle);
        connect(ui->pushButtonPdfSalles, &QPushButton::clicked,
            this, &MainWindow::exporterSallesPdf);
        connect(ui->pushButtonAjouterCours, &QPushButton::clicked,
            this, &MainWindow::ajouterCours);
        connect(ui->pushButtonModifierCours, &QPushButton::clicked,
            this, &MainWindow::modifierCours);
        connect(ui->pushButtonSupprimerCours, &QPushButton::clicked,
            this, &MainWindow::supprimerCours);
        connect(ui->pushButtonViderCours, &QPushButton::clicked,
            this, &MainWindow::viderFormulaireCours);
        connect(ui->tableViewCours, &QTableView::clicked,
            this, &MainWindow::chargerCoursSelectionne);
            connect(ongletsCours, &QTabWidget::currentChanged,
                this, &MainWindow::afficherStatistiquesCours);
            connect(boutonActualiserAlertes, &QPushButton::clicked,
                this, &MainWindow::actualiserAlertes);
            connect(ui->pushButtonRechercherCours, &QPushButton::clicked,
                this, &MainWindow::rechercherCours);
            connect(ui->pushButtonReinitialiserRechercheCours, &QPushButton::clicked,
                this, &MainWindow::reinitialiserRechercheCours);
            connect(ui->pushButtonPdfCours, &QPushButton::clicked,
                this, &MainWindow::exporterCoursPdf);

    actualiserSalles();
        actualiserListeSalles();
        actualiserCours();
        rafraichirStatistiquesSalles();
        rafraichirStatistiquesCours();
        verifierDisponibilites();
        actualiserAlertes();
        timerActualisationCours = new QTimer(this);
        timerActualisationCours->setInterval(60000);
        connect(timerActualisationCours, &QTimer::timeout, this, &MainWindow::actualiserCours);
        connect(timerActualisationCours, &QTimer::timeout, this, &MainWindow::actualiserAlertes);
        timerActualisationCours->start();
}

MainWindow::~MainWindow()
{
    if (timerActualisationCours != nullptr) {
        timerActualisationCours->stop();
    }
    ui->tableViewSalles->setModel(nullptr);
    ui->tableViewCours->setModel(nullptr);
    tableDisponibilites->setModel(nullptr);
    tableAssistantSalles->setModel(nullptr);
    tableAlertes->setModel(nullptr);
    delete modelSalles;
    delete modelCours;
    delete modelDisponibilites;
    delete modelAssistantSalles;
    delete modelAlertes;
    delete ui;
}

void MainWindow::actualiserSalles()
{
    rechercherSalles();
}

void MainWindow::actualiserListeSalles()
{
    ui->comboBoxSalleCours->clear();
    ui->comboBoxFiltreSalleCours->clear();
    ui->comboBoxFiltreSalleCours->addItem("TOUTES", -1);

    QSqlQueryModel *toutesLesSalles = Salle().afficher();
    if (toutesLesSalles == nullptr) {
        return;
    }

    for (int row = 0; row < toutesLesSalles->rowCount(); ++row) {
        const QString etat = toutesLesSalles->data(toutesLesSalles->index(row, 5)).toString();
        if (etat != "ACTIVE") {
            continue;
        }

        const int idSalle = toutesLesSalles->data(toutesLesSalles->index(row, 0)).toInt();
        const QString nomSalle = toutesLesSalles->data(toutesLesSalles->index(row, 1)).toString();
        const int capacite = toutesLesSalles->data(toutesLesSalles->index(row, 2)).toInt();
        ui->comboBoxSalleCours->addItem(QString::number(idSalle) + " - " + nomSalle,
                                        idSalle);
        ui->comboBoxSalleCours->setItemData(ui->comboBoxSalleCours->count() - 1,
                                            capacite, Qt::UserRole + 1);
        ui->comboBoxFiltreSalleCours->addItem(QString::number(idSalle) + " - " + nomSalle,
                                              idSalle);
    }
    delete toutesLesSalles;
}

void MainWindow::verifierDisponibilites()
{
    if (dateFinDisponibilites->dateTime() <= dateDebutDisponibilites->dateTime()) {
        QMessageBox::warning(this, "Disponibilites", "La date de fin doit etre posterieure a la date de debut.");
        return;
    }

    QSqlQueryModel *nouveauModele = Salle().sallesDisponibles(
        dateDebutDisponibilites->dateTime(), dateFinDisponibilites->dateTime());
    QSqlQueryModel *ancienModele = modelDisponibilites;
    modelDisponibilites = nouveauModele;
    tableDisponibilites->setModel(modelDisponibilites);
    delete ancienModele;
}

void MainWindow::envoyerDemandeAssistantSalles()
{
    const QString demande = demandeAssistantSalles->text().trimmed();
    const QRegularExpression expression(
        R"(^du\s+(\d{2}/\d{2}/\d{4}\s+\d{2}:\d{2})\s+au\s+)"
        R"((\d{2}/\d{2}/\d{4}\s+\d{2}:\d{2})"
        R"(\s*$))",
        QRegularExpression::CaseInsensitiveOption);
    const QRegularExpressionMatch correspondance = expression.match(demande);
    if (!correspondance.hasMatch()) {
        historiqueAssistantSalles->append(
            "Demande invalide. Utilisez : du dd/MM/yyyy HH:mm au dd/MM/yyyy HH:mm");
        return;
    }

    const QDateTime debut = QDateTime::fromString(correspondance.captured(1),
                                                   "dd/MM/yyyy HH:mm");
    const QDateTime fin = QDateTime::fromString(correspondance.captured(2),
                                                "dd/MM/yyyy HH:mm");
    if (!debut.isValid() || !fin.isValid()) {
        historiqueAssistantSalles->append("Les dates indiquees sont invalides.");
        return;
    }
    if (fin <= debut) {
        historiqueAssistantSalles->append("La fin doit etre posterieure au debut.");
        return;
    }

    historiqueAssistantSalles->append("Vous : " + demande.toHtmlEscaped());

    QSqlQueryModel *nouveauModele = Salle().assistantSalles(debut, fin);
    QSqlQueryModel *ancienModele = modelAssistantSalles;
    modelAssistantSalles = nouveauModele;
    tableAssistantSalles->setModel(modelAssistantSalles);
    delete ancienModele;
    const int nombreSalles = modelAssistantSalles == nullptr
                                 ? 0
                                 : modelAssistantSalles->rowCount();
    if (nombreSalles == 0) {
        historiqueAssistantSalles->append(
            "Aucune salle active n’est disponible pendant cette période");
    } else {
        historiqueAssistantSalles->append(
            QString("%1 salles sont disponibles pendant cette période")
                .arg(nombreSalles));
    }
}

void MainWindow::actualiserCours()
{
    QSqlQueryModel *nouveauModele = Cours().rechercherTrier(
        ui->lineEditRechercheIntituleCours->text(),
        ui->lineEditRechercheDomaineCours->text(),
        ui->comboBoxFiltreSalleCours->currentData().toInt(),
        ui->comboBoxTriCours->currentText(),
        ui->comboBoxOrdreCours->currentText() == "Croissant");
    QSqlQueryModel *ancienModele = modelCours;
    modelCours = nouveauModele;
    ui->tableViewCours->setModel(modelCours);
    delete ancienModele;
}

void MainWindow::actualiserAlertes()
{
    QSqlQueryModel *nouveauModele = Cours().coursImminents(delaiAlertes->value());
    QSqlQueryModel *ancienModele = modelAlertes;
    modelAlertes = nouveauModele;
    tableAlertes->setModel(modelAlertes);
    delete ancienModele;
    QHeaderView *enteteAlertes = tableAlertes->horizontalHeader();
    enteteAlertes->setSectionResizeMode(QHeaderView::ResizeToContents);
    if (modelAlertes != nullptr && modelAlertes->columnCount() > 1) {
        enteteAlertes->setSectionResizeMode(1, QHeaderView::Stretch);
    }

    const int nombreCours = modelAlertes == nullptr ? 0 : modelAlertes->rowCount();
    if (nombreCours == 0) {
        messageAlertes->setText("Aucun cours imminent");
    } else if (nombreCours == 1) {
        messageAlertes->setText(
            QString("1 cours commence dans les %1 prochaines minutes")
                .arg(delaiAlertes->value()));
    } else {
        messageAlertes->setText(QString("%1 cours commencent dans les %2 prochaines minutes")
                                    .arg(nombreCours)
                                    .arg(delaiAlertes->value()));
    }
}

void MainWindow::rafraichirStatistiquesSalles()
{
    QSqlQueryModel *model = Salle().statistiquesParEtat();
    QPointer<QChart> ancienGraphique = vueGraphiqueSalles->chart();

    QChart *graphique = new QChart();
    graphique->setTitle(QString::fromUtf8("Répartition des salles par état"));
    graphique->setTitleBrush(QBrush(QColor("#173B57")));
    graphique->setTheme(QChart::ChartThemeBlueCerulean);
    graphique->setBackgroundBrush(QBrush(Qt::white));
    vueGraphiqueSalles->setBackgroundBrush(QBrush(Qt::white));
    vueGraphiqueSalles->setFrameShape(QFrame::NoFrame);
    vueGraphiqueSalles->setStyleSheet("background-color: #FFFFFF; border: none;");

    QPieSeries *serie = new QPieSeries();
    QStringList etats;
    QList<int> totaux;
    int totalGeneral = 0;
    for (int row = 0; row < model->rowCount(); ++row) {
        etats.append(model->data(model->index(row, 0)).toString());
        const int total = model->data(model->index(row, 1)).toInt();
        totaux.append(total);
        totalGeneral += total;
    }

    for (int row = 0; row < etats.size(); ++row) {
        const QString etat = etats.at(row);
        const int total = totaux.at(row);
        const double pourcentage = totalGeneral > 0
                                        ? total * 100.0 / totalGeneral
                                        : 0.0;
        QString textePourcentage = QString::number(pourcentage, 'f', 1);
        while (textePourcentage.endsWith('0')) {
            textePourcentage.chop(1);
        }
        if (textePourcentage.endsWith('.')) {
            textePourcentage.chop(1);
        }

        QPieSlice *part = serie->append(etat, total);
        part->setLabel(QString("%1 : %2 (%3 %%)")
                           .arg(etat)
                           .arg(total)
                           .arg(textePourcentage));
        part->setLabelVisible(true);
        part->setLabelColor(QColor("#1F2937"));
        if (etat == "ACTIVE") {
            part->setBrush(QColor("#22A06B"));
        } else if (etat == "MAINTENANCE") {
            part->setBrush(QColor("#F59E0B"));
        } else if (etat == "HORS_SERVICE") {
            part->setBrush(QColor("#D64545"));
        }
    }

    if (serie->count() > 0) {
        graphique->addSeries(serie);
        graphique->legend()->setVisible(true);
        graphique->legend()->setAlignment(Qt::AlignBottom);
        graphique->legend()->setLabelColor(QColor("#1F2937"));
    }
    QFont titreSalles = graphique->titleFont();
    titreSalles.setBold(true);
    graphique->setTitleFont(titreSalles);
    graphique->setTitle(QString::fromUtf8("Répartition des salles par état"));
    vueGraphiqueSalles->setChart(graphique);
    if (ancienGraphique) {
        ancienGraphique->deleteLater();
    }
    delete model;
}

void MainWindow::rafraichirStatistiquesCours()
{
    QSqlQueryModel *model = Cours().statistiquesParDomaine();
    QPointer<QChart> ancienGraphique = vueGraphiqueCours->chart();

    QChart *graphique = new QChart();
    graphique->setTitle("Nombre de cours par domaine");
    graphique->setTitleBrush(QBrush(QColor("#173B57")));
    graphique->setTheme(QChart::ChartThemeBlueCerulean);
    graphique->setBackgroundBrush(QBrush(Qt::white));
    vueGraphiqueCours->setBackgroundBrush(QBrush(Qt::white));
    vueGraphiqueCours->setFrameShape(QFrame::NoFrame);
    vueGraphiqueCours->setStyleSheet("background-color: #FFFFFF; border: none;");

    QBarSeries *serie = new QBarSeries();
    QBarSet *barres = new QBarSet("Cours");
    barres->setColor(QColor("#1677FF"));
    QStringList domaines;
    int maximum = 0;
    for (int row = 0; row < model->rowCount(); ++row) {
        domaines.append(model->data(model->index(row, 0)).toString());
        const int total = model->data(model->index(row, 1)).toInt();
        barres->append(total);
        maximum = qMax(maximum, total);
    }

    if (domaines.isEmpty()) {
        graphique->setTitle("Nombre de cours par domaine");
    } else {
        serie->append(barres);
        serie->setLabelsVisible(true);
        serie->setLabelsFormat("@value");
        serie->setLabelsPosition(QAbstractBarSeries::LabelsOutsideEnd);
        graphique->addSeries(serie);

        QBarCategoryAxis *axeHorizontal = new QBarCategoryAxis();
        axeHorizontal->append(domaines);
        axeHorizontal->setLabelsBrush(QBrush(QColor("#334155")));
        axeHorizontal->setTitleBrush(QBrush(QColor("#334155")));
        graphique->addAxis(axeHorizontal, Qt::AlignBottom);
        serie->attachAxis(axeHorizontal);

        QValueAxis *axeVertical = new QValueAxis();
        axeVertical->setRange(0, qMax(1, maximum));
        axeVertical->setTickCount(qMax(2, maximum + 1));
        axeVertical->setLabelFormat("%d");
        axeVertical->setLabelsBrush(QBrush(QColor("#334155")));
        axeVertical->setTitleBrush(QBrush(QColor("#334155")));
        graphique->addAxis(axeVertical, Qt::AlignLeft);
        serie->attachAxis(axeVertical);
        graphique->legend()->setVisible(true);
        graphique->legend()->setAlignment(Qt::AlignBottom);
        graphique->legend()->setLabelColor(QColor("#1F2937"));
    }
    QFont titreCours = graphique->titleFont();
    titreCours.setBold(true);
    graphique->setTitleFont(titreCours);
    graphique->setTitle("Nombre de cours par domaine");
    vueGraphiqueCours->setChart(graphique);
    if (ancienGraphique) {
        ancienGraphique->deleteLater();
    }
    delete model;
}

void MainWindow::afficherStatistiquesSalle(int index)
{
    if (index == 1) {
        rafraichirStatistiquesSalles();
    }
}

void MainWindow::afficherStatistiquesCours(int index)
{
    if (index == 0) {
        actualiserCours();
    } else if (index == 1) {
        rafraichirStatistiquesCours();
    } else if (index == 2) {
        actualiserAlertes();
    }
}

void MainWindow::rechercherSalles()
{
    QSqlQueryModel *nouveauModele = Salle().rechercherTrier(
        ui->lineEditRechercheNomSalle->text(),
        ui->comboBoxFiltreTypeSalle->currentText(),
        ui->comboBoxFiltreEtatSalle->currentText(),
        ui->spinBoxCapaciteMinSalle->value(),
        ui->comboBoxTriSalle->currentText(),
        ui->comboBoxOrdreSalle->currentText() == "Croissant");
    QSqlQueryModel *ancienModele = modelSalles;
    modelSalles = nouveauModele;
    ui->tableViewSalles->setModel(modelSalles);
    delete ancienModele;
}

void MainWindow::rechercherCours()
{
    actualiserCours();
}

bool MainWindow::exporterModelePdf(QSqlQueryModel *model, const QString &nomFichier,
                                   const QString &sousTitre, const QStringList &entetes,
                                   bool datesCours)
{
    if (model == nullptr || model->rowCount() == 0) {
        QMessageBox::warning(this, "Export PDF", "Aucune donnee a exporter.");
        return false;
    }

    const QString horodatage = QDateTime::currentDateTime().toString("yyyyMMdd_HHmm");
    QString chemin = QFileDialog::getSaveFileName(
        this, "Enregistrer le PDF", nomFichier + "_" + horodatage + ".pdf",
        "Fichiers PDF (*.pdf)");
    if (chemin.isEmpty()) {
        return false;
    }
    if (!chemin.endsWith(".pdf", Qt::CaseInsensitive)) {
        chemin += ".pdf";
    }

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(chemin);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageOrientation(QPageLayout::Landscape);
    printer.setPageMargins(QMarginsF(12, 12, 12, 12), QPageLayout::Millimeter);

    QString html;
    QTextStream contenu(&html);
    contenu << "<html><head><meta charset='utf-8'><style>"
               "body{font-family:Arial;color:#1F2937;width:100%;}"
               "h1{color:#173B57;font-size:20pt;margin:0 0 4px;}"
               "h2{color:#64748B;font-size:14pt;margin:0 0 14px;}"
               ".meta{color:#475569;font-size:11px;margin-bottom:12px;}"
               "table{width:100%;border-collapse:collapse;table-layout:fixed;font-size:9pt;}"
               "th{background-color:#173B57;color:white;padding:7px;border:1px solid #CBD5E1;text-align:left;}"
               "td{color:#1F2937;padding:6px;border:1px solid #CBD5E1;}"
               "tr:nth-child(even){background:#F1F5F9;}"
               ".footer{color:#64748B;font-size:10px;margin-top:16px;}"
               "</style></head><body>";
    contenu << "<h1>Centre de Formation</h1>"
            << "<h2>" << sousTitre.toHtmlEscaped() << "</h2>"
            << "<div class='meta'>Genere le "
            << QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm").toHtmlEscaped()
            << "<br>Nombre total de lignes affichees : " << model->rowCount() << "</div>"
            << "<table><thead><tr>";
    for (const QString &entete : entetes) {
        contenu << "<th>" << entete.toHtmlEscaped() << "</th>";
    }
    contenu << "</tr></thead><tbody>";

    for (int row = 0; row < model->rowCount(); ++row) {
        contenu << "<tr>";
        for (int column = 0; column < model->columnCount(); ++column) {
            QString valeur;
            if (datesCours && (column == 3 || column == 4)) {
                valeur = model->data(model->index(row, column)).toDateTime()
                             .toString("dd/MM/yyyy HH:mm");
            } else {
                valeur = model->data(model->index(row, column)).toString();
            }
            contenu << "<td>" << valeur.toHtmlEscaped() << "</td>";
        }
        contenu << "</tr>";
    }

    contenu << "</tbody></table><div class='footer'>"
            << "Application de gestion du centre de formation</div></body></html>";

    QTextDocument document;
    document.setHtml(html);
    const QRectF pageRectPoints = printer.pageLayout().paintRect(QPageLayout::Point);
    document.setPageSize(pageRectPoints.size());
    document.print(&printer);
    if (!QFileInfo::exists(chemin) || QFileInfo(chemin).size() == 0) {
        QMessageBox::critical(this, "Export PDF", "La generation du fichier PDF a echoue.");
        return false;
    }

    QMessageBox::information(this, "Export PDF", "PDF genere avec succes : " + chemin);
    return true;
}

void MainWindow::exporterSallesPdf()
{
    exporterModelePdf(modelSalles, "rapport_salles",
                      "Rapport des salles",
                      {"ID", "Nom", "Capacite", "Type", "Localisation", "Etat"}, false);
}

void MainWindow::exporterCoursPdf()
{
    exporterModelePdf(modelCours, "planning_cours",
                      "Planning des cours",
                      {"ID", "Intitule", "Domaine", "Date de debut", "Date de fin",
                       "Participants", "ID Salle", "Statut"}, true);
}

void MainWindow::reinitialiserRechercheSalle()
{
    ui->lineEditRechercheNomSalle->clear();
    ui->comboBoxFiltreTypeSalle->setCurrentIndex(0);
    ui->comboBoxFiltreEtatSalle->setCurrentIndex(0);
    ui->spinBoxCapaciteMinSalle->setValue(0);
    ui->comboBoxTriSalle->setCurrentIndex(0);
    ui->comboBoxOrdreSalle->setCurrentIndex(0);
    rechercherSalles();
}

void MainWindow::reinitialiserRechercheCours()
{
    ui->lineEditRechercheIntituleCours->clear();
    ui->lineEditRechercheDomaineCours->clear();
    ui->comboBoxFiltreSalleCours->setCurrentIndex(0);
    ui->comboBoxTriCours->setCurrentIndex(0);
    ui->comboBoxOrdreCours->setCurrentIndex(0);
    rechercherCours();
}

bool MainWindow::formulaireValide()
{
    if (ui->spinBoxCapacite->value() <= 0) {
        QMessageBox::warning(this, "Validation", "La capacite doit etre strictement positive.");
        return false;
    }

    if (ui->lineEditNomSalle->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "Le nom de la salle est obligatoire.");
        return false;
    }

    if (ui->lineEditLocalisation->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "La localisation est obligatoire.");
        return false;
    }

    return true;
}

void MainWindow::ajouterSalle()
{
    if (!formulaireValide()) {
        return;
    }

    Salle salle(0, ui->lineEditNomSalle->text().trimmed(),
                ui->spinBoxCapacite->value(), ui->comboBoxTypeSalle->currentText(),
                ui->lineEditLocalisation->text().trimmed(), ui->comboBoxEtat->currentText());

    if (salle.ajouter()) {
        QMessageBox::information(this, "Ajout", "La salle a ete ajoutee avec succes.");
        actualiserSalles();
        actualiserListeSalles();
        rafraichirStatistiquesSalles();
        viderFormulaire();
    } else {
        QMessageBox::critical(this, "Ajout", "Impossible d'ajouter la salle.");
    }
}

void MainWindow::modifierSalle()
{
    if (!formulaireValide()) {
        return;
    }

    if (idSalleSelectionnee == -1) {
        QMessageBox::warning(this, "Modification", "Selectionnez une salle a modifier.");
        return;
    }

    Salle salle(idSalleSelectionnee, ui->lineEditNomSalle->text().trimmed(),
                ui->spinBoxCapacite->value(), ui->comboBoxTypeSalle->currentText(),
                ui->lineEditLocalisation->text().trimmed(), ui->comboBoxEtat->currentText());

    if (salle.modifier()) {
        QMessageBox::information(this, "Modification", "La salle a ete modifiee avec succes.");
        actualiserSalles();
        actualiserListeSalles();
        rafraichirStatistiquesSalles();
        viderFormulaire();
    } else {
        QMessageBox::critical(this, "Modification", "Impossible de modifier la salle.");
    }
}

void MainWindow::supprimerSalle()
{
    const QModelIndex index = ui->tableViewSalles->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "Suppression", "Selectionnez une salle a supprimer.");
        return;
    }

    const QMessageBox::StandardButton reponse = QMessageBox::question(
        this, "Confirmation", "Voulez-vous vraiment supprimer cette salle ?");
    if (reponse != QMessageBox::Yes) {
        return;
    }

    Salle salle;
    if (salle.supprimer(idSalleSelectionnee)) {
        QMessageBox::information(this, "Suppression", "La salle a ete supprimee avec succes.");
        actualiserSalles();
        actualiserListeSalles();
        rafraichirStatistiquesSalles();
        viderFormulaire();
    } else {
        QMessageBox::critical(this, "Suppression", "Impossible de supprimer la salle.");
    }
}

void MainWindow::chargerSalleSelectionnee(const QModelIndex &index)
{
    if (!index.isValid() || modelSalles == nullptr) {
        return;
    }

    idSalleSelectionnee = modelSalles->data(modelSalles->index(index.row(), 0)).toInt();
    ui->lineEditNomSalle->setText(modelSalles->data(modelSalles->index(index.row(), 1)).toString());
    ui->spinBoxCapacite->setValue(modelSalles->data(modelSalles->index(index.row(), 2)).toInt());
    ui->comboBoxTypeSalle->setCurrentText(modelSalles->data(modelSalles->index(index.row(), 3)).toString());
    ui->lineEditLocalisation->setText(modelSalles->data(modelSalles->index(index.row(), 4)).toString());
    ui->comboBoxEtat->setCurrentText(modelSalles->data(modelSalles->index(index.row(), 5)).toString());
}

void MainWindow::viderFormulaire()
{
    ui->lineEditNomSalle->clear();
    ui->spinBoxCapacite->setValue(1);
    ui->comboBoxTypeSalle->setCurrentIndex(0);
    ui->lineEditLocalisation->clear();
    ui->comboBoxEtat->setCurrentIndex(0);
    idSalleSelectionnee = -1;
    ui->tableViewSalles->clearSelection();
}

bool MainWindow::formulaireCoursValide()
{
    if (ui->lineEditIntituleCours->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "L'intitule du cours est obligatoire.");
        return false;
    }

    if (ui->lineEditDomaineCours->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "Le domaine du cours est obligatoire.");
        return false;
    }

    if (ui->spinBoxParticipantsCours->value() <= 0) {
        QMessageBox::warning(this, "Validation", "Le nombre de participants doit etre positif.");
        return false;
    }

    if (ui->dateTimeEditFinCours->dateTime() <= ui->dateTimeEditDebutCours->dateTime()) {
        QMessageBox::warning(this, "Validation", "La date de fin doit etre posterieure a la date de debut.");
        return false;
    }

    if (ui->comboBoxSalleCours->currentIndex() < 0) {
        QMessageBox::warning(this, "Validation", "Aucune salle active n'est disponible.");
        return false;
    }

    const int capacite = ui->comboBoxSalleCours->currentData(Qt::UserRole + 1).toInt();
    if (ui->spinBoxParticipantsCours->value() > capacite) {
        QMessageBox::warning(this, "Validation", "Le nombre de participants depasse la capacite de la salle.");
        return false;
    }

    return true;
}

void MainWindow::ajouterCours()
{
    if (!formulaireCoursValide()) {
        return;
    }

    Cours cours(0, ui->lineEditIntituleCours->text().trimmed(),
                ui->lineEditDomaineCours->text().trimmed(),
                ui->dateTimeEditDebutCours->dateTime(), ui->dateTimeEditFinCours->dateTime(),
                ui->spinBoxParticipantsCours->value(),
                ui->comboBoxSalleCours->currentData().toInt());
    if (cours.existeConflitHoraire(ui->dateTimeEditDebutCours->dateTime(),
                                   ui->dateTimeEditFinCours->dateTime(),
                                   ui->comboBoxSalleCours->currentData().toInt()) > 0) {
        QMessageBox::warning(this, "Conflit horaire",
                             "Cette salle est déjà occupée pendant cette période.");
        return;
    }
    if (cours.ajouter()) {
        QMessageBox::information(this, "Ajout", "Le cours a ete ajoute avec succes.");
        actualiserCours();
        rafraichirStatistiquesCours();
        viderFormulaireCours();
    } else {
        QMessageBox::critical(this, "Ajout", "Impossible d'ajouter le cours.");
    }
}

void MainWindow::modifierCours()
{
    if (!formulaireCoursValide()) {
        return;
    }
    if (idCoursSelectionne == -1) {
        QMessageBox::warning(this, "Modification", "Selectionnez un cours a modifier.");
        return;
    }

    Cours cours(idCoursSelectionne, ui->lineEditIntituleCours->text().trimmed(),
                ui->lineEditDomaineCours->text().trimmed(),
                ui->dateTimeEditDebutCours->dateTime(), ui->dateTimeEditFinCours->dateTime(),
                ui->spinBoxParticipantsCours->value(),
                ui->comboBoxSalleCours->currentData().toInt());
    if (cours.existeConflitHoraire(ui->dateTimeEditDebutCours->dateTime(),
                                   ui->dateTimeEditFinCours->dateTime(),
                                   ui->comboBoxSalleCours->currentData().toInt(),
                                   idCoursSelectionne) > 0) {
        QMessageBox::warning(this, "Conflit horaire",
                             "Cette salle est déjà occupée pendant cette période.");
        return;
    }
    if (cours.modifier()) {
        QMessageBox::information(this, "Modification", "Le cours a ete modifie avec succes.");
        actualiserCours();
        rafraichirStatistiquesCours();
        viderFormulaireCours();
    } else {
        QMessageBox::critical(this, "Modification", "Impossible de modifier le cours.");
    }
}

void MainWindow::supprimerCours()
{
    if (idCoursSelectionne == -1) {
        QMessageBox::warning(this, "Suppression", "Selectionnez un cours a supprimer.");
        return;
    }
    if (QMessageBox::question(this, "Confirmation", "Voulez-vous vraiment supprimer ce cours ?")
        != QMessageBox::Yes) {
        return;
    }

    Cours cours;
    if (cours.supprimer(idCoursSelectionne)) {
        QMessageBox::information(this, "Suppression", "Le cours a ete supprime avec succes.");
        actualiserCours();
        rafraichirStatistiquesCours();
        viderFormulaireCours();
    } else {
        QMessageBox::critical(this, "Suppression", "Impossible de supprimer le cours.");
    }
}

void MainWindow::chargerCoursSelectionne(const QModelIndex &index)
{
    if (!index.isValid() || modelCours == nullptr) {
        return;
    }

    idCoursSelectionne = modelCours->data(modelCours->index(index.row(), 0)).toInt();
    ui->lineEditIntituleCours->setText(modelCours->data(modelCours->index(index.row(), 1)).toString());
    ui->lineEditDomaineCours->setText(modelCours->data(modelCours->index(index.row(), 2)).toString());
    ui->dateTimeEditDebutCours->setDateTime(modelCours->data(modelCours->index(index.row(), 3)).toDateTime());
    ui->dateTimeEditFinCours->setDateTime(modelCours->data(modelCours->index(index.row(), 4)).toDateTime());
    ui->spinBoxParticipantsCours->setValue(modelCours->data(modelCours->index(index.row(), 5)).toInt());
    ui->comboBoxSalleCours->setCurrentIndex(
        ui->comboBoxSalleCours->findData(modelCours->data(modelCours->index(index.row(), 6)).toInt()));
}

void MainWindow::viderFormulaireCours()
{
    ui->lineEditIntituleCours->clear();
    ui->lineEditDomaineCours->clear();
    ui->dateTimeEditDebutCours->setDateTime(QDateTime::currentDateTime());
    ui->dateTimeEditFinCours->setDateTime(ui->dateTimeEditDebutCours->dateTime().addSecs(3600));
    ui->spinBoxParticipantsCours->setValue(1);
    ui->comboBoxSalleCours->setCurrentIndex(ui->comboBoxSalleCours->count() > 0 ? 0 : -1);
    idCoursSelectionne = -1;
    ui->tableViewCours->clearSelection();
}
