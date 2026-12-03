#ifndef PROMOTIONREPOSITORY_H
#define PROMOTIONREPOSITORY_H

#include <vector>
#include <QString>

#include "domain/Promotion.h"

// A month is written as text like "2026-11".
class PromotionRepository {
public:
    std::vector<Promotion> findAll();

    Promotion findForMonth(const QString &yearMonth, bool &found);

    bool saveForMonth(const QString &yearMonth, int promotionId);

    bool hasSeen(int customerId, const QString &yearMonth);

    bool markSeen(int customerId, const QString &yearMonth);
};

#endif
