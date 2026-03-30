#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "ticketmodel.h"
#include "csvticketrepository.h"
#include "ticketfilterproxymodel.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onNewTicket();
    void onViewTicket();
    void onEditTicket();
    void onDeleteTicket();
    void onExit();
    void onAbout();
    void onTableSelectionChanged();
    void onSearchTextChanged(const QString &text);
    void onStatusFilterChanged(const QString &status);
    void onPriorityFilterChanged(const QString &priority);
    void onDoubleClicked(const QModelIndex &index);

private:
    Ui::MainWindow *ui;
    TicketTableModel *sourceModel;
    TicketFilterProxyModel *proxyModel;
    CsvTicketRepository *repository;
    int currentSelectedRow() const;
    void loadData();
    void saveData();
    void createSampleData();
    void updateEmptyState();
};

#endif
