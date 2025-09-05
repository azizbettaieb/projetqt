#include "livraison.h"
#include <QSqlError>
#include <QDebug>

// Constructeurs
Livraison::Livraison() {}

Livraison::Livraison(QString id, QString client, QString adresse, QString date, QString status)
{
    this->id_livraison = id;
    this->client = client;
    this->adresse = adresse;
    this->date_livraison = date;
    this->status = status;
}

// Getters / Setters
QString Livraison::getId() const { return id_livraison; }
void Livraison::setId(const QString &newId) { id_livraison = newId; }

QString Livraison::getClient() const { return client; }
void Livraison::setClient(const QString &newClient) { client = newClient; }

QString Livraison::getAdresse() const { return adresse; }
void Livraison::setAdresse(const QString &newAdresse) { adresse = newAdresse; }

QString Livraison::getDate() const { return date_livraison; }
void Livraison::setDate(const QString &newDate) { date_livraison = newDate; }

QString Livraison::getStatus() const { return status; }
void Livraison::setStatus(const QString &newStatus) { status = newStatus; }

// Ajouter une livraison
bool Livraison::ajouter()
{
    QSqlQuery query;
    query.prepare("INSERT INTO LIVRAISONS (ID_LIVRAISON, CLIENT, ADRESSE, DATE_LIVRAISON, STATUS) "
                  "VALUES (:id, :client, :adresse, :date, :status)");

    query.bindValue(":id", id_livraison);
    query.bindValue(":client", client);
    query.bindValue(":adresse", adresse);
    query.bindValue(":date", date_livraison);
    query.bindValue(":status", status);

    if (!query.exec()) {
        qDebug() << "Erreur ajout livraison:" << query.lastError().text();
        return false;
    }
    return true;
}

// Afficher toutes les livraisons
QSqlQueryModel* Livraison::afficher()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM LIVRAISONS");
    return model;
}

// Supprimer une livraison
bool Livraison::supprimer(const QString &id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM LIVRAISONS WHERE ID_LIVRAISON = :id");
    query.bindValue(":id", id);
    return query.exec();
}

// Modifier une livraison
bool Livraison::modifier()
{
    QSqlQuery query;
    QStringList updates;

    // Construction dynamique du SET
    if (!client.isEmpty()) {
        updates << "CLIENT = :client";
    }
    if (!adresse.isEmpty()) {
        updates << "ADRESSE = :adresse";
    }
    if (!date_livraison.isEmpty()) {
        updates << "DATE_LIVRAISON = :date";
    }
    if (!status.isEmpty()) {
        updates << "STATUS = :status";
    }

    // Si rien à mettre à jour → retour
    if (updates.isEmpty()) {
        qDebug() << "Aucune donnée à modifier.";
        return false;
    }

    QString queryStr = "UPDATE LIVRAISONS SET " + updates.join(", ") + " WHERE ID_LIVRAISON = :id";
    query.prepare(queryStr);

    // Bind uniquement ce qui est rempli
    if (!client.isEmpty()) query.bindValue(":client", client);
    if (!adresse.isEmpty()) query.bindValue(":adresse", adresse);
    if (!date_livraison.isEmpty()) query.bindValue(":date", date_livraison);
    if (!status.isEmpty()) query.bindValue(":status", status);
    query.bindValue(":id", id_livraison);

    if (!query.exec()) {
        qDebug() << "Erreur modification livraison:" << query.lastError().text();
        return false;
    }
    return true;
}

// Rechercher une livraison
QSqlQueryModel* Livraison::search(const QString &searchTerm, const QString &searchBy)
{
    QSqlQueryModel *model = new QSqlQueryModel();
    QString queryStr;

    if (searchBy == "Client") {
        queryStr = "SELECT * FROM LIVRAISONS WHERE CLIENT LIKE :searchTerm";
    } else if (searchBy == "Adresse") {
        queryStr = "SELECT * FROM LIVRAISONS WHERE ADRESSE LIKE :searchTerm";
    } else if (searchBy == "Status") {
        queryStr = "SELECT * FROM LIVRAISONS WHERE STATUS LIKE :searchTerm";
    } else {
        queryStr = "SELECT * FROM LIVRAISONS";
    }

    QSqlQuery query;
    query.prepare(queryStr);
    query.bindValue(":searchTerm", "%" + searchTerm + "%");

    if (query.exec()) {
        model->setQuery(query);
    } else {
        qDebug() << "Erreur recherche livraison:" << query.lastError();
    }
    return model;
}

// Filtrer les livraisons
QSqlQueryModel* Livraison::filter(const QString &filterBy, const QString &sortOrder)
{
    QSqlQueryModel *model = new QSqlQueryModel();
    QString queryStr;

    if (sortOrder == "RIEN") {
        queryStr = "SELECT * FROM LIVRAISONS";
    } else if (filterBy == "Client") {
        queryStr = QString("SELECT * FROM LIVRAISONS ORDER BY CLIENT %1").arg(sortOrder);
    } else if (filterBy == "Adresse") {
        queryStr = QString("SELECT * FROM LIVRAISONS ORDER BY ADRESSE %1").arg(sortOrder);
    } else if (filterBy == "Date") {
        queryStr = QString("SELECT * FROM LIVRAISONS ORDER BY DATE_LIVRAISON %1").arg(sortOrder);
    } else if (filterBy == "Status") {
        queryStr = QString("SELECT * FROM LIVRAISONS ORDER BY STATUS %1").arg(sortOrder);
    } else {
        queryStr = "SELECT * FROM LIVRAISONS";
    }

    QSqlQuery query;
    query.prepare(queryStr);

    if (query.exec()) {
        model->setQuery(query);
    } else {
        qDebug() << "Erreur filtre livraison:" << query.lastError();
    }
    return model;
}

// Récupérer des données groupées
QMap<QString, double> Livraison::retrieveGroupedData(const QString &groupBy)
{

    QMap<QString, double> groupedData;

    // Vérifie si le groupBy est valide
    if (groupBy != "CLIENT" && groupBy != "STATUS" && groupBy != "ADRESSE") {
        qWarning() << "GroupBy invalide. Utiliser 'CLIENT', 'STATUS' ou 'ADRESSE'";
        return groupedData;
    }

    // Construire la requête SQL
    QString queryStr = QString("SELECT %1, COUNT(*) FROM LIVRAISONS GROUP BY %1").arg(groupBy);

    QSqlQuery query;
    if (!query.exec(queryStr)) {
        qDebug() << "Erreur regroupement livraison:" << query.lastError().text();
        return groupedData;
    }

    // Remplir la QMap avec les résultats
    int rowCount = 0;
    while (query.next()) {
        QString key = query.value(0).toString();
        double count = query.value(1).toDouble();
        groupedData[key] = count;
        rowCount++;
    }

    if (rowCount == 0) {
        qDebug() << "Aucune donnée trouvée pour le graphique";
    } else {
        qDebug() << "Nombre de lignes récupérées pour le graphique:" << rowCount;
    }

    return groupedData;
}
