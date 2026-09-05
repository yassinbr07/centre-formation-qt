#include "salle.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QStringList>

#include <utility>

Salle::Salle()
    : idSalle(0)
    , capacite(0)
{
}

Salle::Salle(int idSalle, const QString &nomSalle, int capacite,
             const QString &typeSalle, const QString &localisation,
             const QString &etat)
    : idSalle(idSalle)
    , nomSalle(nomSalle)
    , capacite(capacite)
    , typeSalle(typeSalle)
    , localisation(localisation)
    , etat(etat)
{
}

int Salle::getIdSalle() const
{
    return idSalle;
}

QString Salle::getNomSalle() const
{
    return nomSalle;
}

int Salle::getCapacite() const
{
    return capacite;
}

QString Salle::getTypeSalle() const
{
    return typeSalle;
}

QString Salle::getLocalisation() const
{
    return localisation;
}

QString Salle::getEtat() const
{
    return etat;
}

void Salle::setIdSalle(int idSalle)
{
    this->idSalle = idSalle;
}

void Salle::setNomSalle(const QString &nomSalle)
{
    this->nomSalle = nomSalle;
}

void Salle::setCapacite(int capacite)
{
    this->capacite = capacite;
}

void Salle::setTypeSalle(const QString &typeSalle)
{
    this->typeSalle = typeSalle;
}

void Salle::setLocalisation(const QString &localisation)
{
    this->localisation = localisation;
}

void Salle::setEtat(const QString &etat)
{
    this->etat = etat;
}

bool Salle::ajouter()
{
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("INSERT INTO SALLE "
                  "(ID_SALLE, NOM_SALLE, CAPACITE, TYPE_SALLE, LOCALISATION, ETAT) "
                  "VALUES (SEQ_SALLE.NEXTVAL, :nomSalle, :capacite, :typeSalle, "
                  ":localisation, :etat)");
    query.bindValue(":nomSalle", nomSalle);
    query.bindValue(":capacite", capacite);
    query.bindValue(":typeSalle", typeSalle);
    query.bindValue(":localisation", localisation);
    query.bindValue(":etat", etat);

    return query.exec();
}

QSqlQueryModel *Salle::afficher()
{
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("SELECT ID_SALLE, NOM_SALLE, CAPACITE, TYPE_SALLE, LOCALISATION, ETAT "
                  "FROM SALLE ORDER BY ID_SALLE");
    query.exec();

    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery(std::move(query));
    return model;
}

QSqlQueryModel *Salle::sallesDisponibles(const QDateTime &debut, const QDateTime &fin)
{
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("SELECT s.ID_SALLE, s.NOM_SALLE, s.CAPACITE, s.TYPE_SALLE, "
                  "s.LOCALISATION, s.ETAT FROM SALLE s "
                  "WHERE s.ETAT = 'ACTIVE' AND NOT EXISTS ("
                  "SELECT 1 FROM COURS c WHERE c.ID_SALLE = s.ID_SALLE "
                  "AND c.DATE_DEBUT < :fin AND c.DATE_FIN > :debut) "
                  "ORDER BY s.ID_SALLE");
    query.bindValue(":debut", debut);
    query.bindValue(":fin", fin);
    query.exec();

    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery(std::move(query));
    return model;
}

QSqlQueryModel *Salle::recommanderSalle(int participants, const QDateTime &debut,
                                        const QDateTime &fin, const QString &type)
{
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("SELECT * FROM (SELECT s.ID_SALLE, s.NOM_SALLE, s.CAPACITE, "
                  "s.TYPE_SALLE, s.LOCALISATION, s.ETAT FROM SALLE s "
                  "WHERE s.ETAT = 'ACTIVE' AND s.CAPACITE >= :participants "
                  "AND (:type = 'TOUS' OR s.TYPE_SALLE = :type) "
                  "AND NOT EXISTS (SELECT 1 FROM COURS c "
                  "WHERE c.ID_SALLE = s.ID_SALLE AND c.DATE_DEBUT < :fin "
                  "AND c.DATE_FIN > :debut) ORDER BY s.CAPACITE, s.ID_SALLE) "
                  "WHERE ROWNUM = 1");
    query.bindValue(":participants", participants);
    query.bindValue(":type", type);
    query.bindValue(":debut", debut);
    query.bindValue(":fin", fin);
    query.exec();

    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery(std::move(query));
    return model;
}

QSqlQueryModel *Salle::statistiquesParEtat()
{
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("SELECT ETAT, COUNT(*) AS TOTAL FROM SALLE "
                  "GROUP BY ETAT ORDER BY ETAT");
    query.exec();

    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery(std::move(query));
    return model;
}

QSqlQueryModel *Salle::rechercherTrier(const QString &nom, const QString &type,
                                       const QString &etat, int capaciteMin,
                                       const QString &critereTri, bool croissant)
{
    QSqlQuery query(QSqlDatabase::database());
    QString sql = "SELECT ID_SALLE, NOM_SALLE, CAPACITE, TYPE_SALLE, LOCALISATION, ETAT "
                  "FROM SALLE";

    QStringList conditions;
    if (!nom.trimmed().isEmpty()) {
        conditions.append("UPPER(NOM_SALLE) LIKE UPPER(:nom)");
    }
    if (type != "TOUS") {
        conditions.append("TYPE_SALLE = :typeSalle");
    }
    if (etat != "TOUS") {
        conditions.append("ETAT = :etat");
    }
    if (capaciteMin > 0) {
        conditions.append("CAPACITE >= :capaciteMin");
    }
    if (!conditions.isEmpty()) {
        sql += " WHERE " + conditions.join(" AND ");
    }

    QString colonneTri = "ID_SALLE";
    if (critereTri == "Nom") {
        colonneTri = "NOM_SALLE";
    } else if (critereTri == "Capacite") {
        colonneTri = "CAPACITE";
    }
    sql += " ORDER BY " + colonneTri + (croissant ? " ASC" : " DESC");

    query.prepare(sql);
    if (!nom.trimmed().isEmpty()) {
        query.bindValue(":nom", "%" + nom.trimmed() + "%");
    }
    if (type != "TOUS") {
        query.bindValue(":typeSalle", type);
    }
    if (etat != "TOUS") {
        query.bindValue(":etat", etat);
    }
    if (capaciteMin > 0) {
        query.bindValue(":capaciteMin", capaciteMin);
    }
    query.exec();

    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery(std::move(query));
    return model;
}

bool Salle::modifier()
{
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("UPDATE SALLE SET NOM_SALLE = :nomSalle, CAPACITE = :capacite, "
                  "TYPE_SALLE = :typeSalle, LOCALISATION = :localisation, ETAT = :etat "
                  "WHERE ID_SALLE = :idSalle");
    query.bindValue(":nomSalle", nomSalle);
    query.bindValue(":capacite", capacite);
    query.bindValue(":typeSalle", typeSalle);
    query.bindValue(":localisation", localisation);
    query.bindValue(":etat", etat);
    query.bindValue(":idSalle", idSalle);

    return query.exec();
}

bool Salle::supprimer(int idSalle)
{
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("DELETE FROM SALLE WHERE ID_SALLE = :idSalle");
    query.bindValue(":idSalle", idSalle);

    return query.exec();
}