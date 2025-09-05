#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "commande.h"
#include "livraison.h"
#include <QPrinter>
#include <QPrintDialog>
#include <QPainter>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
using namespace QtCharts;


#include "mainwindow.h"
#include <QMessageBox>
#include <QDebug>
#include <QButtonGroup>
// Widget used to display charts
#include <QtCharts/QChartView>
// Used to draw bars representing data provided
// grouped into categories
#include <QtCharts/QBarSeries>
// Represents 1 set of bars in a bar chart
#include <QtCharts/QBarSet>
// Displays the color used to represent each
// QBarSet
#include <QtCharts/QLegend>
// Adds categories to the charts axes
#include <QtCharts/QBarCategoryAxis>
// Used to create stacked bar charts
#include <QtCharts/QHorizontalStackedBarSeries>
// Used to create a line chart
#include <QtCharts/QLineSeries>
// Used to change names on axis
#include <QtCharts/QCategoryAxis>
// Used to make Pie Charts
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QPieSeries.h>
#include <QAbstractItemModel>
#include <QPdfWriter>

#include <QFileDialog>
#include <QVBoxLayout>
#include <QTextTableCell>
#include <QDateTime>      // ✅ ajout obligatoire
#include <QtCharts/QPieSeries>

#include <QTextDocument>
#include <QFileDialog>
#include <QTextCursor>



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    loadCommandes();
     loadLivraisons();

    connect(ui->Radio_NomFiltre, &QRadioButton::toggled, this, &MainWindow::on_radioButton_toggled);
    connect(ui->Radio_PaymentFiltre, &QRadioButton::toggled, this, &MainWindow::on_radioButton_toggled);
    connect(ui->Radio_QuantiteFiltre, &QRadioButton::toggled, this, &MainWindow::on_radioButton_toggled);
    ui->Radio_Asc->setChecked(true);
    connect(ui->Radio_Asc, &QRadioButton::toggled, this, &MainWindow::on_radioButton_order_toggled);
    connect(ui->Radio_Desc, &QRadioButton::toggled, this, &MainWindow::on_radioButton_order_toggled);
    connect(ui->Radio_RienFilter, &QRadioButton::toggled, this, &MainWindow::on_radioButton_order_toggled);
    setCentralWidget(ui->centralwidget);

    ui->Radio_ChartNom->setChecked(true);
    connect(ui->Radio_ChartNom, &QRadioButton::toggled, this, &MainWindow::on_radioButton_chart_order_toggled);
    connect(ui->Radio_ChartPayment, &QRadioButton::toggled, this, &MainWindow::on_radioButton_chart_order_toggled);
}


void MainWindow::on_radioButton_chart_order_toggled()
{
    QString filterBy;
    filterBy.clear();
    if (ui->Radio_ChartNom->isChecked()) {
        qDebug() << "Nom radio button is checked";
        filterBy = "Nom";
    } else if (ui->Radio_ChartPayment->isChecked()) {
        qDebug() << "Payment radio button is checked";
        filterBy = "Payment";
    }
    QMap<QString, double> groupedData = C.retrieveGroupedData(filterBy);
    QMapIterator<QString, double> i(groupedData);
    updateChart(i);
}
// filtre
void MainWindow::on_radioButton_toggled(bool checked)
{
    if (checked) {
        QString filterBy;  // The column to filter by (Nom, Payment, Quantite)
        QString sortOrder; // The order for sorting (ASC or DESC)
        filterBy.clear();
        // Determine the filter column
        if (ui->Radio_NomFiltre->isChecked()) {
            qDebug() << "Nom radio button is checked";
            filterBy = "Nom";
        } else if (ui->Radio_PaymentFiltre->isChecked()) {
            qDebug() << "Payment radio button is checked";
            filterBy = "Payment";
        } else if (ui->Radio_QuantiteFiltre->isChecked()) {
            qDebug() << "Quantite radio button is checked";
            filterBy = "Quantite";
        }

        // Determine the sort order (ascending or descending)
        if (ui->Radio_Asc->isChecked()) {
            sortOrder = "ASC";
        } else if (ui->Radio_Desc->isChecked()) {
            sortOrder = "DESC";
        }else if (ui->Radio_RienFilter->isChecked()) {
            sortOrder = "rien";
        }

        // Now call the filter function with the chosen parameters
        QSqlQueryModel *filteredModel = C.filter(filterBy, sortOrder);

        // Set the model to display data in tableView
        ui->tableView->reset();
        ui->tableView->setModel(filteredModel);
        ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    }
}
// filtre
void MainWindow::on_radioButton_order_toggled(bool checked)
{
    if (checked) {
        QString filterBy;  // The column to filter by (Nom, Payment, Quantite)
        QString sortOrder; // The order for sorting (ASC or DESC)
        filterBy.clear();
        // Determine the filter column
        if (ui->Radio_NomFiltre->isChecked()) {
            qDebug() << "Nom radio button is checked";
            filterBy = "Nom";
        } else if (ui->Radio_PaymentFiltre->isChecked()) {
            qDebug() << "Payment radio button is checked";
            filterBy = "Payment";
        } else if (ui->Radio_QuantiteFiltre->isChecked()) {
            qDebug() << "Quantite radio button is checked";
            filterBy = "Quantite";
        }

        // Determine the sort order (ascending or descending)
        if (ui->Radio_Asc->isChecked()) {
            sortOrder = "ASC";
        } else if (ui->Radio_Desc->isChecked()) {
            sortOrder = "DESC";
        }else if (ui->Radio_RienFilter->isChecked()) {
            sortOrder = "RIEN";
        }

        // Now call the filter function with the chosen parameters
        QSqlQueryModel *filteredModel = C.filter(filterBy, sortOrder);

        // Set the model to display data in tableView
        ui->tableView->reset();
        ui->tableView->setModel(filteredModel);
        ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_supprimer_clicked()
{
    int id = ui->lineEdit_id_2->text().toInt(); // Supposons que vous avez un champ pour saisir l'ID
    // Créer une instance de la classe Commande (l'objet peut être utilisé pour d'autres méthodes, mais ici c'est pour accéder à supprimer)
    C.setId(id);
    // Appeler la méthode supprimer() de l'objet Commande
    bool test = C.supprimer(id);
    // Vérifier si la suppression a réussi
    if (test) {
        QMessageBox::information(this, "Succès", "Commande supprimée avec succès.");
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de la suppression de la commande.");
    }
    ClearLinesView();
    loadCommandes();
}


void MainWindow::on_Ajouter_2_clicked()
{
    //    int id = ui->lineEdit_id->text().toInt();
    QString nom = ui->lineEdit_nom_2->text();
    QString quantite = ui->lineEdit_quantite_2->text();
    QString prix = ui->lineEdit_prix_2->text();
    QString payment = ui->lineEdit_payment_2->text();
    int quantite_ToInt = quantite.toInt();
    double prix_ToDouble = prix.toDouble();
    C.setPrix(prix_ToDouble);
    C.setNom(nom);
    C.setPayment(payment);
    C.setQuantite(quantite_ToInt);
    bool test=C.ajouter();
    if (test) {
        QMessageBox::information(this, "Succès", "Commande ajoutée avec succès.");
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de l'ajout de la commande.");
    }
    ClearLinesView();
    loadCommandes();
}

void MainWindow::loadCommandes()
{
    // Load Ordonnance data into the table view
    QSqlQueryModel *model = new QSqlQueryModel(this);

    model->setQuery("SELECT * From COMMANDES");

    // Set the model to display data in tableView
    ui->tableView->reset();
    ui->tableView->setModel(model);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void MainWindow::on_tableView_doubleClicked(const QModelIndex &index)
{
    ClearLinesView();
    // Get the row number of the clicked cell
    int row = index.row();

    // Get the model associated with the table view
    QAbstractItemModel *model = ui->tableView->model();

    // Extract data from each column in the selected row
    QModelIndex idIndex = model->index(row, 0); // Assuming 'id' is in the first column (index 0)
    QModelIndex nomIndex = model->index(row, 1); // Assuming 'nom' is in the second column (index 1)
    QModelIndex quantiteIndex = model->index(row, 2); // 'quantite' in the third column (index 2)
    QModelIndex prixIndex = model->index(row, 3); // 'prix' in the fourth column (index 3)
    QModelIndex paymentIndex = model->index(row, 4); // 'payment' in the fifth column (index 4)

    // Extract the data from each column (convert to appropriate types)
    int id = model->data(idIndex).toInt();        // Assuming 'id' is an integer
    QString nom = model->data(nomIndex).toString(); // Assuming 'nom' is a string
    int quantite = model->data(quantiteIndex).toInt();  // Assuming 'quantite' is an integer
    double prix = model->data(prixIndex).toDouble();   // Assuming 'prix' is a double
    QString payment = model->data(paymentIndex).toString(); // Assuming 'payment' is a string

    // You can now use these variables as needed
    qDebug() << "id:" << id;
    qDebug() << "nom:" << nom;
    qDebug() << "quantite:" << quantite;
    qDebug() << "prix:" << prix;
    qDebug() << "payment:" << payment;

    // Populate the QLineEdits with the extracted data
    ui->lineEdit_id_2->setText(QString::number(id)); // Set 'id' to the corresponding line edit
    ui->lineEdit_nom_2->setText(nom); // Set 'nom' to the corresponding line edit
    ui->lineEdit_quantite_2->setText(QString::number(quantite)); // Set 'quantite' to the corresponding line edit
    ui->lineEdit_prix_2->setText(QString::number(prix, 'f', 2)); // Set 'prix' to the corresponding line edit, format as a float (2 decimals)
    ui->lineEdit_payment_2->setText(payment); // Set 'payment' to the corresponding line edit
    ui->lineEdit_id_2->setDisabled(true);
}

void MainWindow::ClearLinesView(){
    ui->lineEdit_id_2->clear();
    ui->lineEdit_nom_2->clear();
    ui->lineEdit_quantite_2->clear();
    ui->lineEdit_prix_2->clear();
    ui->lineEdit_payment_2->clear();
}

void MainWindow::on_mettre_a_jour_clicked()
{
    int id = ui->lineEdit_id_2->text().toInt();
    QString nom = ui->lineEdit_nom_2->text();
    QString quantite = ui->lineEdit_quantite_2->text();
    QString prix = ui->lineEdit_prix_2->text();
    QString payment = ui->lineEdit_payment_2->text();
    int quantite_ToInt = quantite.toInt();
    double prix_ToDouble = prix.toDouble();
    C.setPrix(prix_ToDouble);
    C.setNom(nom);
    C.setPayment(payment);
    C.setQuantite(quantite_ToInt);
    C.setId(id);
    bool test=C.modifier();
    if (test) {
        QMessageBox::information(this, "Succès", "Commande modifier avec succès.");
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de la modification de la commande.");
    }
    ClearLinesView();
    loadCommandes();
    ui->lineEdit_id_2->setDisabled(false);
}


void MainWindow::on_Search_LineEdit_textChanged(const QString &arg1)
{
    QString searchBy;
    searchBy.clear();
    if (ui->Radio_Nom->isChecked()){
        qDebug() << "Nom";
        searchBy = "Nom";
    }else if (ui->Radio_Payment->isChecked()){
        qDebug() << "Payment";
        searchBy = "Payment";
    }

    qDebug() << "arg edit:" << arg1;
    // Load Ordonnance data into the table view
    QSqlQueryModel *model = C.search(arg1,searchBy);;


    // Set the model to display data in tableView
    ui->tableView->reset();
    ui->tableView->setModel(model);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

}


void MainWindow::on_groupBox_3_clicked()
{
    // bool checkedButton = ui->buttonGroup->isChecked();
    QAbstractButton *checkedButton = buttonGroup->checkedButton();

    if (checkedButton) {
        if (checkedButton == ui->Radio_NomFiltre) {
            qDebug() << "Nom radio button is checked";
        } else if (checkedButton == ui->Radio_PaymentFiltre) {
            qDebug() << "Payment radio button is checked";
        }
    } else {
        qDebug() << "No radio button is checked";
    }
    // Check if the radio buttons inside the group box are checked
    // if (ui->Radio_NomFiltre->isChecked()) {
    //     qDebug() << "Nom radio button is checked";
    // } else if (ui->Radio_PaymentFiltre->isChecked()) {
    //     qDebug() << "Payment radio button is checked";
    // } else {
    //     qDebug() << "No radio button is checked";
    // }
}


void MainWindow::on_pushButton_5_clicked()
{
    QString filterBy;
    filterBy.clear();
    if (ui->Radio_ChartNom->isChecked()) {
        qDebug() << "Nom radio button is checked";
        filterBy = "Nom";
    } else if (ui->Radio_ChartPayment->isChecked()) {
        qDebug() << "Payment radio button is checked";
        filterBy = "Payment";
    }
    QMap<QString, double> groupedData = C.retrieveGroupedData(filterBy);
    QMapIterator<QString, double> i(groupedData);
    updateChart(i);
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::on_page2a1_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::updateChart(QMapIterator<QString, double> i)
{
    QtCharts::QPieSeries *series = new QtCharts::QPieSeries();
    int j=0;
    int position = 0;
    int puissance = 0;
    while (i.hasNext()) {
        i.next();  // Move to the next item
        qDebug() << "Group:" << i.key() << "Count:" << i.value();
        series->append(i.key(),i.value()/100);
        QtCharts::QPieSlice *slice = series->slices().at(j);
        slice->setLabelVisible();
        if ( i.value() > puissance ){
            puissance = i.value();
            position = j;
        }
        j++;
    }
    QtCharts::QPieSlice *slice = series->slices().at(position);
    slice->setExploded();
    QPen qPen(Qt::darkGreen, 2);
    slice->setPen(qPen);
    slice->setBrush(Qt::green);
    QtCharts::QChart *chart = new QtCharts::QChart();
    chart->addSeries(series);
    chart->setTitle("what the hell bro");
    QtCharts::QChartView *chartView = new QtCharts::QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    QLayout *oldLayout = ui->ChartFrame->layout();
    delete oldLayout;
    QVBoxLayout *layout = new QVBoxLayout(ui->ChartFrame);
    layout->addWidget(chartView);
    // ui->ChartFrame->clearMask();
    ui->ChartFrame->setLayout(layout);
}


void MainWindow::on_pushButton_4_clicked()
{
    // Ask the user for the file path to save the PDF
    QString filePath = QFileDialog::getSaveFileName(nullptr, "Save as PDF", "", "PDF Files (*.pdf)");
    if (filePath.isEmpty()) {
        return; // User canceled the dialog
    }

    // Create a QPdfWriter object to write the PDF
    QPdfWriter writer(filePath);
    writer.setPageSize(QPagedPaintDevice::A4);
    writer.setPageOrientation(QPageLayout::Portrait);

    // Create a QPainter object to draw on the PDF
    QPainter painter(&writer);
    if (!painter.isActive()) {
        qWarning() << "Failed to create painter for PDF";
        return;
    }

    // Set some general settings for the painter
    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 10));

    // Get the model from the TableView
    QAbstractItemModel *model = ui->tableView->model();
    int rowCount = model->rowCount();
    int columnCount = model->columnCount();

    // Define column widths
    QVector<int> columnWidths;
    for (int col = 0; col < columnCount; ++col) {
        columnWidths.append(ui->tableView->columnWidth(col));
    }

    // Starting Y position for drawing
    int yPos = 40;  // Space for title and header
    const int startX = 20;  // Left margin
    const int cellHeight = 20; // Height of each row

    // Draw table header
    for (int col = 0; col < columnCount; ++col) {
        QRect rect(startX + columnWidths[col] * col, yPos, columnWidths[col], cellHeight);
        painter.drawText(rect, Qt::AlignCenter, model->headerData(col, Qt::Horizontal).toString());
    }
    yPos += cellHeight;

    // Draw the table rows
    for (int row = 0; row < rowCount; ++row) {
        for (int col = 0; col < columnCount; ++col) {
            QModelIndex index = model->index(row, col);
            QString cellText = model->data(index).toString();
            QRect rect(startX + columnWidths[col] * col, yPos, columnWidths[col], cellHeight);

            // Draw the text inside the cell
            painter.drawText(rect, Qt::AlignCenter, cellText);
        }
        yPos += cellHeight;

        // Check if we need to add a new page
        if (yPos > writer.height() - 40) {
            painter.end();  // Finish the current page
            writer.newPage();  // Start a new page
            painter.begin(&writer);  // Reinitialize painter for the new page
            yPos = 40;  // Reset the y-position for the new page
        }
    }

    // End the painter and finalize the PDF
    painter.end();
    qDebug() << "Exported to PDF successfully!";

}


void MainWindow::on_pushButton_9_clicked()
{
    int index_page = ui->stackedWidget->indexOf(ui->page);
    ui->stackedWidget->setCurrentIndex(index_page);

    qDebug() << "Returned to page_3 (index:" << index_page << ")";
}
void MainWindow::loadLivraisons()
{
    QSqlQueryModel *model = new QSqlQueryModel(this);
    model->setQuery("SELECT * FROM LIVRAISONS");

    ui->tableView_2->reset();
    ui->tableView_2->setModel(model);
    ui->tableView_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}
void MainWindow::on_tableViewLivraisons_doubleClicked(const QModelIndex &index)
{



    int row = index.row();
    QAbstractItemModel *model = ui->tableView_2->model();

    ui->lineEdit_id_4->setText(model->data(model->index(row, 0)).toString());
    ui->lineEdit_id_5->setText(model->data(model->index(row, 1)).toString());
    ui->lineEdit_prix_4->setText(model->data(model->index(row, 2)).toString());
    ui->lineEdit_prix_5->setText(model->data(model->index(row, 3)).toString());
    ui->comboBox->setCurrentText(model->data(model->index(row, 4)).toString());

    // ID ne doit pas être modifiable
    ui->lineEdit_id_2->setDisabled(true);
}







void MainWindow::on_Ajouter_4_clicked()
{QString id = ui->lineEdit_id_4->text();
    QString client = ui->lineEdit_id_5->text();
    QString adresse = ui->lineEdit_prix_4->text();
    QString date = ui->lineEdit_prix_5->text();
    QString status = ui->comboBox->currentText();

    // Vérification des champs
    if (id.isEmpty() || client.isEmpty() || adresse.isEmpty() || date.isEmpty() || status.isEmpty()) {
        QMessageBox::warning(this, "Champs manquants", "Veuillez remplir tous les champs !");
        return;
    }

    Livraison liv(id, client, adresse, date, status);

    if (liv.ajouter()) {
        QMessageBox::information(this, "Succès", "Livraison ajoutée avec succès !");
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de l'ajout de la livraison.");
    }

    loadLivraisons();
}

void MainWindow::on_mettre_a_jour_3_clicked()
{
     QString idStr = ui->lineEdit_id_4->text();

    QString client = ui->lineEdit_id_5->text();
    QString adresse = ui->lineEdit_prix_4->text();
    QString date = ui->lineEdit_prix_5->text();
    QString status = ui->comboBox->currentText();
    Livraison L;
    L.setId(idStr);
    L.setClient(client);
    L.setAdresse(adresse);
    L.setDate(date);
    L.setStatus(status);

    bool test = L.modifier();
    if (test) {
        QMessageBox::information(this, "Succès", "Livraison modifiée avec succès.");
    }


         else {
            QMessageBox::critical(this, "Erreur", "Échec de la modification de la livraison.");
        }

        loadLivraisons();
         ui->lineEdit_id_2->setDisabled(false);

    }



void MainWindow::on_supprimer_2_clicked()
{
    QString id = ui->lineEdit_id_4->text();

    if (id.isEmpty()) {
        QMessageBox::warning(this, "Attention", "Veuillez saisir l'ID de la livraison à supprimer.");
        return;
    }

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirmation",
                                  "Êtes-vous sûr de vouloir supprimer cette livraison ?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        Livraison L;
        bool test = L.supprimer(id);

        if (test) {
            QMessageBox::information(this, "Succès", "Livraison supprimée avec succès.");
            loadLivraisons();  // recharger la table
            ClearLinesView();  // nettoyer les champs si tu as une méthode pour ça
        } else {
            QMessageBox::critical(this, "Erreur", "Échec de la suppression de la livraison.");
        }
    }


}


void MainWindow::on_Search_LineEdit_2_textChanged(const QString &arg1)
{
    QString searchTerm = arg1;  // Récupère le texte tapé dans la ligne
    QString searchBy;

    // Vérifie quel radio button est sélectionné
    if (ui->Radio_client->isChecked()) {
        searchBy = "Client";
    } else if (ui->Radio_adresse->isChecked()) {
        searchBy = "Adresse";
    } else if (ui->Radio_date->isChecked()) {
        searchBy = "Date";
    } else {
        // Aucun critère sélectionné : affiche toutes les livraisons
        Livraison liv;
        QSqlQueryModel *model = liv.afficher();
        ui->tableView_2->reset();
        ui->tableView_2->setModel(model);
        ui->tableView_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        return;
    }

    // Recherche selon le critère sélectionné
    Livraison liv;
    QSqlQueryModel *model = liv.search(searchTerm, searchBy);

    // Met à jour la table
    ui->tableView_2->reset();
    ui->tableView_2->setModel(model);
    ui->tableView_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}





void MainWindow::on_pushButton_8_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Exporter PDF", "", "*.pdf");
    if (fileName.isEmpty()) return;

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);

    QTextDocument doc;
    QString html = "<h2>Liste des Livraisons</h2><table border='1' cellspacing='0' cellpadding='4'>";
    html += "<tr><th>ID</th><th>Client</th><th>Adresse</th><th>Date</th><th>Status</th></tr>";

    QSqlQueryModel *model = qobject_cast<QSqlQueryModel*>(ui->tableView_2->model());
    if (!model) return;

    for (int row = 0; row < model->rowCount(); ++row) {
        html += "<tr>";
        for (int col = 0; col < model->columnCount(); ++col) {
            html += "<td>" + model->data(model->index(row, col)).toString() + "</td>";
        }
        html += "</tr>";
    }
    html += "</table>";
    doc.setHtml(html);
    doc.print(&printer);

    QMessageBox::information(this, "Succès", "PDF exporté avec succès !");
}


void MainWindow::on_pushButton_7_clicked()
{

    // Étape 2 : Aller sur page_4 dans le stackedWidget_2 (qui est dans page_3)
    int widget_index_chart = ui->stackedWidget_2->indexOf(ui->page_7);
    ui->stackedWidget_2->setCurrentIndex(widget_index_chart);

    Livraison liv;
    QMap<QString,double> data = liv.retrieveGroupedData("ADRESSE");

    if (data.isEmpty()) {
        QMessageBox::warning(this,"Stat","Aucune donnée pour générer le graphique.");
        return;
    }

    QPieSeries *series = new QPieSeries();
    for(auto it = data.begin(); it != data.end(); ++it) {
        series->append(it.key(), it.value());
    }

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Répartition des livraisons par adresse");
    chart->legend()->setAlignment(Qt::AlignRight);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    // Préparer le layout
    if (!ui->chartContainer->layout())
        ui->chartContainer->setLayout(new QVBoxLayout());

    // Supprimer les anciens widgets
    QLayoutItem *child;
    while((child = ui->chartContainer->layout()->takeAt(0)) != nullptr) {
        if (child->widget())
            delete child->widget();
        delete child;
    }

    ui->chartContainer->layout()->addWidget(chartView);

    qDebug() << "Graphique généré avec succès !";

}





void MainWindow::on_pushButton_6_clicked()
{
    // ui->stackedWidget->setCurrentIndex(4);
    int widget_index3 = ui->stackedWidget->indexOf(ui->page_3);
    ui->stackedWidget->setCurrentIndex(widget_index3);

    // Étape 2 : Aller sur page_4 dans le stackedWidget_2 (qui est dans page_3)
    int widget_index4 = ui->stackedWidget_2->indexOf(ui->page_4);
    ui->stackedWidget_2->setCurrentIndex(widget_index4);

    // Debug
    qDebug() << "Switched to page_3 (index:" << widget_index3 << ")";
    qDebug() << "Switched to page_4 (index:" << widget_index4 << " inside stackedWidget_2)";

}

void MainWindow::on_tableView_2_doubleClicked(const QModelIndex &index)
{
    // Check if the index is valid
    if (!index.isValid()) {
        qDebug() << "Invalid index clicked";
        return;
    }

    // Get the model from the table view
    QAbstractItemModel *model = ui->tableView_2->model();
    if (!model) {
        qDebug() << "No model found for tableView_2";
        return;
    }

    // Get the row number that was double-clicked
    int row = index.row();
    qDebug() << "Double-clicked row:" << row;

    // Retrieve data from each column in the selected row
    // Column 0: id_livraison
    QVariant idLivraison = model->data(model->index(row, 0));
    qDebug() << "ID Livraison:" << idLivraison.toString();

    // Column 1: client
    QVariant client = model->data(model->index(row, 1));
    qDebug() << "Client:" << client.toString();

    // Column 2: adresse
    QVariant adresse = model->data(model->index(row, 2));
    qDebug() << "Adresse:" << adresse.toString();

    // Column 3: date_livraison
    QVariant dateLivraison = model->data(model->index(row, 3));
    qDebug() << "Date Livraison:" << dateLivraison.toString();

    // Column 4: status
    QVariant status = model->data(model->index(row, 4));
    qDebug() << "Status:" << status.toString();

    // Populate the line edits with the retrieved data
    // Assuming the mapping based on your description:
    ui->lineEdit_id_4->setText(idLivraison.toString());    // ID Livraison
    ui->lineEdit_id_5->setText(client.toString());         // Client
    ui->lineEdit_prix_4->setText(adresse.toString());      // Address
    ui->lineEdit_prix_5->setText(dateLivraison.toString()); // Date

    // For the comboBox, find and set the status
    // First, find the index of the status in the comboBox
    int statusIndex = ui->comboBox->findText(status.toString());
    if (statusIndex != -1) {
        ui->comboBox->setCurrentIndex(statusIndex);
        qDebug() << "Status set in comboBox at index:" << statusIndex;
    } else {
        qDebug() << "Status not found in comboBox:" << status.toString();
        // Optionally, you could add the status to the comboBox if it's not there
        // ui->comboBox->addItem(status.toString());
        // ui->comboBox->setCurrentText(status.toString());
    }

    qDebug() << "Successfully populated line edits with row data";
}

