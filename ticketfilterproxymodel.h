#ifndef TICKETFILTERPROXYMODEL_H
#define TICKETFILTERPROXYMODEL_H

#include <QSortFilterProxyModel>

class TicketFilterProxyModel : public QSortFilterProxyModel
{
    Q_OBJECT

public:
    explicit TicketFilterProxyModel(QObject *parent = nullptr);

    void setSearchText(const QString &text);
    void setStatusFilter(const QString &status);
    void setPriorityFilter(const QString &priority);

protected:
    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;

private:
    QString m_searchText;
    QString m_statusFilter;
    QString m_priorityFilter;
};

#endif
