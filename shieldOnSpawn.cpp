/*
 * Copyright (C) 2026 Loymdayddaud
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#include "bzfsAPI.h"
#include "plugin_utils.h"

class shieldOnSpawn : public bz_Plugin
{
public:
	virtual const char* Name();
	virtual void Init(const char*);
	virtual void Cleanup();
	virtual void Event(bz_EventData* eventData);
};

BZ_PLUGIN(shieldOnSpawn)

const char* shieldOnSpawn::Name()
{
	return "Shield On Spawn";
}

void shieldOnSpawn::Init(const char*)
{
	Register(bz_ePlayerSpawnEvent);
}

void shieldOnSpawn::Cleanup()
{
	Flush();
}

void shieldOnSpawn::Event(bz_EventData* eventData)
{
	switch (eventData->eventType)
	{
		case bz_ePlayerSpawnEvent:
		{
			// This event is called each time a playing tank is being spawned into the world
			bz_PlayerSpawnEventData_V1* data = (bz_PlayerSpawnEventData_V1*)eventData;

			bz_givePlayerFlag(data->playerID, "SH", true);

			// Data
			// ----
			// (int)                  playerID  - ID of the player who was added to the world.
			// (bz_eTeamType)         team      - The team the player is a member of.
			// (bz_PlayerUpdateState) state     - The state record for the spawning player
			// (double)               eventTime - Time local server time for the event.
		}
		break;

		default:
			break;
	}
}
