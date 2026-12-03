#ifndef AIRCRAFTREPOSITORY_H
#define AIRCRAFTREPOSITORY_H

#include <vector>

#include "domain/Aircraft.h"

class AircraftRepository {
public:
    std::vector<Aircraft> findAll();

    int insert(const Aircraft &aircraft);

    bool remove(int aircraftId);
};

#endif
