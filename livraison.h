#ifndef LIVRAISON_H
#define LIVRAISON_H

#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMap>

class Livraison
{
private:
    QString id_livraison;
    QString client;
    QString adresse;
    QString date_livraison;
    QString status;

public:
    // Constructeurs
    Livraison();
    Livraison(QString id, QString client, QString adresse, QString date, QString status);

    // Getters / Setters
    QString getId() const;
    void setId(const QString &newId);

    QString getClient() const;
    void setClient(const QString &newClient);

    QString getAdresse() const;
    void setAdresse(const QString &newAdresse);

    QString getDate() const;
    void setDate(const QString &newDate);

    QString getStatus() const;
    void setStatus(const QString &newStatus);

    // Méthodes CRUD
    bool ajouter();
    QSqlQueryModel* afficher();
    bool supprimer(const QString &id);
    bool modifier();

    // Méthodes utilitaires
    QSqlQueryModel* search(const QString &searchTerm, const QString &searchBy);
    QSqlQueryModel* filter(const QString &filterBy, const QString &sortOrder);
    QMap<QString, double> retrieveGroupedData(const QString &groupBy);
};

#endif // LIVRAISON_H
