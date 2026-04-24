#include "systems/systems.h"
#include "components/health.h"

void healthbar_system(int e)
{
  MASK_CHECK(e, MASK_HEALTH);
}
