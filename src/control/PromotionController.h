#ifndef PROMOTIONCONTROLLER_H
#define PROMOTIONCONTROLLER_H

#include <QDate>

#include "data/PromotionRepository.h"
#include "domain/Promotion.h"

class PromotionController {
public:
    void selectMonthlyPromotion(const QDate &today);

    bool promotionForCustomer(int customerId, const QDate &today, Promotion &promotion);

private:
    PromotionRepository promotionRepository_;
};

#endif
