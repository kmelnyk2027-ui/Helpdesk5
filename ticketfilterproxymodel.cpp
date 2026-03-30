#include "ticketfilterproxymodel.h"
#include "ticketmodel.h"

TicketFilterProxyModel::TicketFilterProxyModel(QObject *parent)
    : QSortFilterProxyModel(parent)
{
}

void TicketFilterProxyModel::setSearchText(const QString &text)
{
    m_searchText = text;
    invalidateFilter();
}

void TicketFilterProxyModel::setStatusFilter(const QString &status)
{
    m_statusFilter = status;
    invalidateFilter();
}

void TicketFilterProxyModel::setPriorityFilter(const QString &priority)
{
    m_priorityFilter = priority;
    invalidateFilter();
}

bool TicketFilterProxyModel::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const
{
    QModelIndex titleIndex = sourceModel()->index(sourceRow, TicketTableModel::TitleColumn, sourceParent);
    QModelIndex statusIndex = sourceModel()->index(sourceRow, TicketTableModel::StatusColumn, sourceParent);
    QModelIndex priorityIndex = sourceModel()->index(sourceRow, TicketTableModel::PriorityColumn, sourceParent);

    QString title = sourceModel()->data(titleIndex).toString();
    QString status = sourceModel()->data(statusIndex).toString();
    QString priority = sourceModel()->data(priorityIndex).toString();

    bool titleOk = m_searchText.isEmpty() || title.contains(m_searchText, Qt::CaseInsensitive);
    bool statusOk = m_statusFilter.isEmpty() || status == m_statusFilter;
    bool priorityOk = m_priorityFilter.isEmpty() || priority == m_priorityFilter;

    return titleOk && statusOk && priorityOk;
}
