#pragma once

class BranchProgress;
struct CVector;

namespace EndOfTheLine
{
	void install(const BranchProgress& t_progress);
	void setCountsReceived(bool t_countsReceived);
	void setMissionsRequired(int t_count);
	void update();

	bool markerAt(const CVector& t_position);
	// Missions completed or Progressive items received
	int progressCount();
	// Enough missions for the marker to start End of the Line
	bool unlocked();
}
