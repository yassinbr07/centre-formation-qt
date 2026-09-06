#ifndef COURS_H
#define COURS_H

#include <QDateTime>
#include <QString>
#include <QSqlQueryModel>

class Cours
{
public:
    Cours();
    Cours(int idCours, const QString &intitule, const QString &domaine,
          const QDateTime &dateDebut, const QDateTime &dateFin,
          int nbParticipants, int idSalle);

    int getIdCours() const;
    QString getIntitule() const;
    QString getDomaine() const;
    QDateTime getDateDebut() const;
    QDateTime getDateFin() const;
    int getNbParticipants() const;
    int getIdSalle() const;

    void setIdCours(int idCours);
    void setIntitule(const QString &intitule);
    void setDomaine(const QString &domaine);
    void setDateDebut(const QDateTime &dateDebut);
    void setDateFin(const QDateTime &dateFin);
    void setNbParticipants(int nbParticipants);
    void setIdSalle(int idSalle);

    bool ajouter();
    int existeConflitHoraire(const QDateTime &debut, const QDateTime &fin,
                             int idSalle, int idCoursExclu = -1);
    QSqlQueryModel *afficher();
    QSqlQueryModel *coursImminents(int delaiMinutes);
    QSqlQueryModel *statistiquesParDomaine();
    QSqlQueryModel *rechercherTrier(const QString &intitule,
                                    const QString &domaine,
                                    int idSalle,
                                    const QString &critereTri,
                                    bool croissant);
    bool modifier();
    bool supprimer(int idCours);

private:
    int idCours;
    QString intitule;
    QString domaine;
    QDateTime dateDebut;
    QDateTime dateFin;
    int nbParticipants;
    int idSalle;
};

#endif // COURS_H