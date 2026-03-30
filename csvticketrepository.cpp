#include "csvticketrepository.h"
#include <QFile>
#include <QSaveFile>
#include <QTextStream>
#include <QDateTime>

CsvTicketRepository::CsvTicketRepository(const QString &filePath)
    : m_filePath(filePath)
{
}

QList<Ticket> CsvTicketRepository::loadAll() const
{
    QList<Ticket> tickets;
    QFile file(m_filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return tickets;
    }

    QTextStream in(&file);
    if (in.atEnd()) return tickets;
    in.readLine();

    while (!in.atEnd()) {
        QString line = in.readLine();
        if (line.trimmed().isEmpty()) continue;
        Ticket t = parseRow(line);
        tickets.append(t);
    }
    return tickets;
}

bool CsvTicketRepository::saveAll(const QList<Ticket> &tickets) const
{
    QSaveFile file(m_filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    out << "Id,Title,Priority,Status,CreatedAt\n";
    for (const Ticket &t : tickets) {
        out << toCsvRow(t) << "\n";
    }
    return file.commit();
}

Ticket CsvTicketRepository::parseRow(const QString &line) const
{
    QStringList parts = line.split(',');
    if (parts.size() < 5) return Ticket();

    Ticket t;
    t.id = parts[0].toInt();
    t.title = parts[1];
    t.priority = parts[2];
    t.status = parts[3];
    t.createdAt = QDateTime::fromString(parts[4], Qt::ISODate);
    return t;
}

QString CsvTicketRepository::toCsvRow(const Ticket &ticket) const
{
    return QString("%1,%2,%3,%4,%5")
    .arg(ticket.id)
        .arg(ticket.title)
        .arg(ticket.priority)
        .arg(ticket.status)
        .arg(ticket.createdAt.toString(Qt::ISODate));
}
