#include "ticketmodel.h"

TicketTableModel::TicketTableModel(QObject *parent)
    : QAbstractTableModel(parent), m_nextId(1)
{
}

int TicketTableModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_tickets.size();
}

int TicketTableModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return ColumnCount;
}

QVariant TicketTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid()) return QVariant();
    if (role != Qt::DisplayRole) return QVariant();
    int row = index.row();
    int col = index.column();
    if (row < 0 || row >= m_tickets.size()) return QVariant();
    const Ticket &t = m_tickets.at(row);
    switch (col) {
    case IdColumn: return t.id;
    case TitleColumn: return t.title;
    case PriorityColumn: return t.priority;
    case StatusColumn: return t.status;
    case CreatedAtColumn: return t.createdAt.toString("yyyy-MM-dd hh:mm");
    default: return QVariant();
    }
}

QVariant TicketTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation != Qt::Horizontal) return QVariant();
    if (role != Qt::DisplayRole) return QVariant();
    switch (section) {
    case IdColumn: return "ID";
    case TitleColumn: return "Title";
    case PriorityColumn: return "Priority";
    case StatusColumn: return "Status";
    case CreatedAtColumn: return "Created At";
    default: return QVariant();
    }
}

void TicketTableModel::setTickets(const QList<Ticket> &tickets)
{
    beginResetModel();
    m_tickets = tickets;
    updateNextId();
    endResetModel();
}

void TicketTableModel::addTicket(const Ticket &ticket)
{
    beginInsertRows(QModelIndex(), m_tickets.size(), m_tickets.size());
    Ticket newTicket = ticket;
    newTicket.id = m_nextId++;
    m_tickets.append(newTicket);
    endInsertRows();
}

void TicketTableModel::updateTicket(int row, const Ticket &ticket)
{
    if (row < 0 || row >= m_tickets.size()) return;
    m_tickets[row] = ticket;
    emit dataChanged(index(row, 0), index(row, ColumnCount - 1));
}

void TicketTableModel::removeTicket(int row)
{
    if (row < 0 || row >= m_tickets.size()) return;
    beginRemoveRows(QModelIndex(), row, row);
    m_tickets.removeAt(row);
    endRemoveRows();
}

const Ticket &TicketTableModel::ticketAt(int row) const
{
    static Ticket empty;
    if (row < 0 || row >= m_tickets.size()) return empty;
    return m_tickets.at(row);
}

void TicketTableModel::updateNextId()
{
    int maxId = 0;
    for (const Ticket &t : m_tickets) {
        if (t.id > maxId) maxId = t.id;
    }
    m_nextId = maxId + 1;
}
