#include "data/PromotionRepository.h"

#include <QSqlQuery>
#include <QVariant>

#include "data/Database.h"

std::vector<Promotion> PromotionRepository::findAll()
{
    std::vector<Promotion> list;
    QSqlQuery q(Database::instance().connection());
    q.exec("SELECT id, title, description FROM promotions ORDER BY id");
    while (q.next())
        list.push_back(Promotion(q.value(0).toInt(), q.value(1).toString(), q.value(2).toString()));
    return list;
}

Promotion PromotionRepository::findForMonth(const QString &yearMonth, bool &found)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("SELECT p.id, p.title, p.description FROM monthly_promotion m "
              "JOIN promotions p ON p.id = m.promotion_id WHERE m.year_month = ?");
    q.addBindValue(yearMonth);
    found = q.exec() && q.next();
    if (!found)
        return Promotion();
    return Promotion(q.value(0).toInt(), q.value(1).toString(), q.value(2).toString());
}

bool PromotionRepository::saveForMonth(const QString &yearMonth, int promotionId)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("INSERT INTO monthly_promotion (year_month, promotion_id) VALUES (?, ?) "
              "ON CONFLICT(year_month) DO NOTHING");
    q.addBindValue(yearMonth);
    q.addBindValue(promotionId);
    return q.exec();
}

bool PromotionRepository::hasSeen(int customerId, const QString &yearMonth)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("SELECT 1 FROM promotion_views WHERE customer_id = ? AND year_month = ?");
    q.addBindValue(customerId);
    q.addBindValue(yearMonth);
    return q.exec() && q.next();
}

bool PromotionRepository::markSeen(int customerId, const QString &yearMonth)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("INSERT INTO promotion_views (customer_id, year_month) VALUES (?, ?)");
    q.addBindValue(customerId);
    q.addBindValue(yearMonth);
    return q.exec();
}
