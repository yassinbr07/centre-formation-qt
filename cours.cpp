#include "cours.h"

#include <QSqlDatabase>
#include <QSqlQuery>

#include <utility>

Cours::Cours()
    : idCours(0)
    , nbParticipants(0)
    , idSalle(0)
{
}

Cours::Cours(int idCours, const QString &intitule, const QString &domaine,
             const QDateTime &dateDebut, const QDateTime &dateFin,
             int nbParticipants, int idSalle)
    : idCours(idCours)
    , intitule(intitule)
    , domaine(domaine)
    , dateDebut(dateDebut)
    , dateFin(dateFin)
    , nbParticipants(nbParticipants)
    , idSalle(idSalle)
{
}

int Cours::getIdCours() const
{
    return idCours;
}

QString Cours::getIntitule() const
{
    return intitule;
}

QString Cours::getDomaine() const
{
    return domaine;
}

QDateTime Cours::getDateDebut() const
{
    return dateDebut;
}

QDateTime Cours::getDateFin() const
{
    return dateFin;
}

int Cours::getNbParticipants() const
{
    return nbParticipants;
}

int Cours::getIdSalle() const
{
    return idSalle;
}

void Cours::setIdCours(int idCours)
{
    this->idCours = idCours;
}

void Cours::setIntitule(const QString &intitule)
{
    this->intitule = intitule;
}

void Cours::setDomaine(const QString &domaine)
{
    this->domaine = domaine;
}

void Cours::setDateDebut(const QDateTime &dateDebut)
{
    this->dateDebut = dateDebut;
}

void Cours::setDateFin(const QDateTime &dateFin)
{
    this->dateFin = dateFin;
}

void Cours::setNbParticipants(int nbParticipants)
{
    this->nbParticipants = nbParticipants;
}

void Cours::setIdSalle(int idSalle)
{
    this->idSalle = idSalle;
}

bool Cours::ajouter()
{
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("INSERT INTO COURS "
                  "(ID_COURS, INTITULE, DOMAINE, DATE_DEBUT, DATE_FIN, "
                  "NB_PARTICIPANTS, ID_SALLE) "
                  "VALUES (SEQ_COURS.NEXTVAL, :intitule, :domaine, :dateDebut, "
                  ":dateFin, :nbParticipants, :idSalle)");
    query.bindValue(":intitule", intitule);
    query.bindValue(":domaine", domaine);
    query.bindValue(":dateDebut", dateDebut);
    query.bindValue(":dateFin", dateFin);
    query.bindValue(":nbParticipants", nbParticipants);
    query.bindValue(":idSalle", idSalle);

    return query.exec();
}

QSqlQueryModel *Cours::afficher()
{
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("SELECT ID_COURS, INTITULE, DOMAINE, DATE_DEBUT, DATE_FIN, "
                  "NB_PARTICIPANTS, ID_SALLE FROM COURS ORDER BY ID_COURS");
    query.exec();

    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery(std::move(query));
    return model;
}

bool Cours::modifier()
{
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("UPDATE COURS SET INTITULE = :intitule, DOMAINE = :domaine, "
                  "DATE_DEBUT = :dateDebut, DATE_FIN = :dateFin, "
                  "NB_PARTICIPANTS = :nbParticipants, ID_SALLE = :idSalle "
                  "WHERE ID_COURS = :idCours");
    query.bindValue(":intitule", intitule);
    query.bindValue(":domaine", domaine);
    query.bindValue(":dateDebut", dateDebut);
    query.bindValue(":dateFin", dateFin);
    query.bindValue(":nbParticipants", nbParticipants);
    query.bindValue(":idSalle", idSalle);
    query.bindValue(":idCours", idCours);

    return query.exec();
}

bool Cours::supprimer(int idCours)
{
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("DELETE FROM COURS WHERE ID_COURS = :idCours");
    query.bindValue(":idCours", idCours);

    return query.exec();
}