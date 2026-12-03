#include "control/PromotionController.h"
#include "control/SessionContext.h"

#include <QRandomGenerator>
#include <QDebug>

void PromotionController::selectMonthlyPromotion(const QDate &today)
{
    if (!today.isValid())
        return;

    QString yearMonth = today.toString("yyyy-MM");

    bool found = false;
    promotionRepository_.findForMonth(yearMonth, found);
    if (found)
        return;

    std::vector<Promotion> promotions = promotionRepository_.findAll();
    if (promotions.empty())
        return;

    int index = QRandomGenerator::global()->bounded(static_cast<int>(promotions.size()));
    if (!promotionRepository_.saveForMonth(yearMonth, promotions[index].id()))
        qWarning() << "Could not save monthly promotion" << yearMonth;
}

bool PromotionController::promotionForCustomer(int customerId, const QDate &today,
                                               Promotion &promotion)
{
    if (!today.isValid() || today.day() != 1 || !SessionContext::ownsCustomer(customerId))
        return false;
    selectMonthlyPromotion(today);
    QString yearMonth = today.toString("yyyy-MM");

    if (promotionRepository_.hasSeen(customerId, yearMonth))
        return false;

    bool found = false;
    promotion = promotionRepository_.findForMonth(yearMonth, found);
    if (!found)
        return false;

    if (!promotionRepository_.markSeen(customerId, yearMonth)) {
        qWarning() << "Could not record promotion view" << yearMonth;
        return false;
    }
    return true;
}
