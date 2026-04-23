#include "unit.h"

UnitAttributes GetUnitAttributes(UnitType type)
{
    switch (type)
    {
        case UNIT_SWORD:  return (UnitAttributes){.health = 10};
        case UNIT_ARCHER: return (UnitAttributes){.health = 10};
        case UNIT_NONE:
        default:          return (UnitAttributes){.health = 0};
    }
}
