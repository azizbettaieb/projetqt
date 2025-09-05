#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "commande.h"
#include <QMainWindow>
#include <qbuttongroup.h>
#include <qradiobutton.h>
#include "arduino.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void on_radioButton_toggled(bool checked);
    void on_radioButton_order_toggled(bool checked);
    void removeChart();
    void on_radioButton_chart_order_toggled();
    void updateChart(QMapIterator<QString, double> i);
    void exportListViewToPDF();
private slots:
    void loadCommandes();
    void ClearLinesView();

    void on_Search_LineEdit_textChanged(const QString &arg1);

    void on_groupBox_3_clicked();

    void on_pushButton_5_clicked();

    void update_label();

    void on_Ajouter_Commande_clicked();

    void on_mettre_a_jour_commande_clicked();

    void on_supprimer_commande_clicked();

    void on_pushButton_stat_commande_clicked();

    void on_pushButton_pdf_commande_clicked();

    void on_tableView_commande_doubleClicked(const QModelIndex &index);

private:
    Ui::MainWindow *ui;
    Commande C;
    QButtonGroup* buttonGroup = new QButtonGroup(this);
    QByteArray data; // variable contenant les données reçues
    Arduino A; // objet temporaire
    int receivedCode;
};
#endif // MAINWINDOW_H
