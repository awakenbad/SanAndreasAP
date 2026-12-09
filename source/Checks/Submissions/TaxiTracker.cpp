#include "TaxiTracker.h"
#include "ScriptGlobals.h"
#include <eModelID.h>

namespace
{
	constexpr int TAXI_FARES_GLOBAL = 180;
}

TaxiTracker::TaxiTracker(int t_submissionID)
	: TieredSubmissionTracker(t_submissionID, TAXI_TIERS)
{
}

void TaxiTracker::enforceSubmissionReward()
{
	if (checkReceived)
	{
		CCheat::m_aCheatsActive[CHEAT_ALL_TAXIS_NITRO] = true;
	}
	else if (submissionCompleted)
	{
		CCheat::m_aCheatsActive[CHEAT_ALL_TAXIS_NITRO] = false;
	}
}

float TaxiTracker::getProgress() const
{
	return static_cast<float>(ScriptGlobals::read(TAXI_FARES_GLOBAL));
}

bool TaxiTracker::isVehicleValid(int t_modelId) const
{
	return t_modelId == MODEL_TAXI
		|| t_modelId == MODEL_CABBIE;
}
