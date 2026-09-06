#include "cours.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QStringList>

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

int Cours::existeConflitHoraire(const QDateTime &debut, const QDateTime &fin,
                                int idSalle, int idCoursExclu)
{
    QSqlQuery query(QSqlDatabase::database());
    QString sql = "SELECT COUNT(*) FROM COURS WHERE ID_SALLE = :idSalle "
                  "AND DATE_DEBUT < :fin AND DATE_FIN > :debut";
    if (idCoursExclu >= 0) {
        sql += " AND ID_COURS <> :idCoursExclu";
    }

    query.prepare(sql);
    query.bindValue(":idSalle", idSalle);
    query.bindValue(":debut", debut);
    query.bindValue(":fin", fin);
    if (idCoursExclu >= 0) {
        query.bindValue(":idCoursExclu", idCoursExclu);
    }
    if (!query.exec() || !query.next()) {
        return 0;
    }
    return query.value(0).toInt();
}

QSqlQueryModel *Cours::afficher()
{
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("SELECT ID_COURS, INTITULE, DOMAINE, DATE_DEBUT, DATE_FIN, "
                  "NB_PARTICIPANTS, ID_SALLE, CASE "
                  "WHEN SYSDATE < DATE_DEBUT THEN 'A_VENIR' "
                  "WHEN SYSDATE >= DATE_DEBUT AND SYSDATE < DATE_FIN THEN 'EN_COURS' "
                  "ELSE 'TERMINE' END AS STATUT FROM COURS ORDER BY ID_COURS");
    query.exec();

    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery(std::move(query));
    return model;
}

QSqlQueryModel *Cours::coursImminents(int delaiMinutes)
{
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("SELECT ID_COURS, INTITULE, DOMAINE, DATE_DEBUT, DATE_FIN, "
                  "NB_PARTICIPANTS, ID_SALLE, CASE "
                  "WHEN SYSDATE < DATE_DEBUT THEN 'A_VENIR' "
                  "WHEN SYSDATE >= DATE_DEBUT AND SYSDATE < DATE_FIN THEN 'EN_COURS' "
                  "ELSE 'TERMINE' END AS STATUT, "
                  "ROUND((CAST(DATE_DEBUT AS DATE) - SYSDATE) * 1440) "
                  "AS MINUTES_RESTANTES FROM COURS "
                  "WHERE DATE_DEBUT >= SYSDATE "
                  "AND DATE_DEBUT <= SYSDATE + (:delaiMinutes / 1440) "
                  "ORDER BY DATE_DEBUT");
    query.bindValue(":delaiMinutes", qMax(1, delaiMinutes));
    query.exec();

    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery(std::move(query));
    return model;
}

QSqlQueryModel *Cours::statistiquesParDomaine()
{
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("SELECT DOMAINE, COUNT(*) AS TOTAL FROM COURS "
                  "GROUP BY DOMAINE ORDER BY DOMAINE");
    query.exec();

    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery(std::move(query));
    return model;
}

QSqlQueryModel *Cours::rechercherTrier(const QString &intitule, const QString &domaine,
                                       int idSalle, const QString &critereTri,
                                       bool croissant)
{
    QSqlQuery query(QSqlDatabase::database());
    QString sql = "SELECT ID_COURS, INTITULE, DOMAINE, DATE_DEBUT, DATE_FIN, "
                  "NB_PARTICIPANTS, ID_SALLE, CASE "
                  "WHEN SYSDATE < DATE_DEBUT THEN 'A_VENIR' "
                  "WHEN SYSDATE >= DATE_DEBUT AND SYSDATE < DATE_FIN THEN 'EN_COURS' "
                  "ELSE 'TERMINE' END AS STATUT FROM COURS";
    QStringList conditions;
    if (!intitule.trimmed().isEmpty()) {
        conditions.append("UPPER(INTITULE) LIKE UPPER(:intitule)");
    }
    if (!domaine.trimmed().isEmpty()) {
        conditions.append("UPPER(DOMAINE) LIKE UPPER(:domaine)");
    }
    if (idSalle >= 0) {
        conditions.append("ID_SALLE = :idSalle");
    }
    if (!conditions.isEmpty()) {
        sql += " WHERE " + conditions.join(" AND ");
    }

    QString colonneTri = "ID_COURS";
    if (critereTri == "Intitule") {
        colonneTri = "INTITULE";
    } else if (critereTri == "Date de debut") {
        colonneTri = "DATE_DEBUT";
    } else if (critereTri == "Participants") {
        colonneTri = "NB_PARTICIPANTS";
    }
    sql += " ORDER BY " + colonneTri + (croissant ? " ASC" : " DESC");

    query.prepare(sql);
    if (!intitule.trimmed().isEmpty()) {
        query.bindValue(":intitule", "%" + intitule.trimmed() + "%");
    }
    if (!domaine.trimmed().isEmpty()) {
        query.bindValue(":domaine", "%" + domaine.trimmed() + "%");
    }
    if (idSalle >= 0) {
        query.bindValue(":idSalle", idSalle);
    }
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