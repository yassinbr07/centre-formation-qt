#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "salle.h"

#include <QItemSelectionModel>
#include <QHeaderView>
#include <QMessageBox>
#include <QModelIndex>
#include <QPalette>
#include <QSqlQueryModel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , modelSalles(nullptr)
    , idSalleSelectionnee(-1)
{
    ui->setupUi(this);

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
        "#widgetFormulaireSalle QLabel { color: #334155; background: transparent; font-size: 13px; }"
        "QLineEdit, QSpinBox, QComboBox { background-color: white; color: #1F2937; "
        "border: 1px solid #CBD5E1; border-radius: 6px; min-height: 36px; padding-left: 8px; }"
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

    actualiserSalles();
}

MainWindow::~MainWindow()
{
    delete modelSalles;
    delete ui;
}

void MainWindow::actualiserSalles()
{
    QSqlQueryModel *nouveauModele = Salle().afficher();
    delete modelSalles;
    modelSalles = nouveauModele;
    ui->tableViewSalles->setModel(modelSalles);
    ui->tableViewSalles->resizeColumnsToContents();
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
