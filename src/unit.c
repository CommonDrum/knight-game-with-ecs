#include "unit.h"

UnitAttributes GetAttributes(UnitType type)
{
    switch (type)
    {
    case SWORD:
            return (UnitAttributes){10};
        break;

    case ARCHER:
            return (UnitAttributes){10};
        break;
    
    default:
        break;
    }
}
