#ifndef SALLE_H
#define SALLE_H

#include <QString>
#include <QDateTime>
#include <QSqlQueryModel>

class Salle
{
public:
    Salle();
    Salle(int idSalle, const QString &nomSalle, int capacite,
          const QString &typeSalle, const QString &localisation,
          const QString &etat);

    int getIdSalle() const;
    QString getNomSalle() const;
    int getCapacite() const;
    QString getTypeSalle() const;
    QString getLocalisation() const;
    QString getEtat() const;

    void setIdSalle(int idSalle);
    void setNomSalle(const QString &nomSalle);
    void setCapacite(int capacite);
    void setTypeSalle(const QString &typeSalle);
    void setLocalisation(const QString &localisation);
    void setEtat(const QString &etat);

    bool ajouter();
    QSqlQueryModel *afficher();
    QSqlQueryModel *sallesDisponibles(const QDateTime &debut, const QDateTime &fin);
    QSqlQueryModel *recommanderSalle(int participants, const QDateTime &debut,
                                     const QDateTime &fin, const QString &type);
    QSqlQueryModel *statistiquesParEtat();
    QSqlQueryModel *rechercherTrier(const QString &nom,
                                    const QString &type,
                                    const QString &etat,
                                    int capaciteMin,
                                    const QString &critereTri,
                                    bool croissant);
    bool modifier();
    bool supprimer(int idSalle);

private:
    int idSalle;
    QString nomSalle;
    int capacite;
    QString typeSalle;
    QString localisation;
    QString etat;
};

#endif // SALLE_H