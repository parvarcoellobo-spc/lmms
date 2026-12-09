/*
 * TrackTest.cpp
 *
 * This file is part of LMMS - https://lmms.io
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program (see COPYING); if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301 USA.
 *
 */

#include <cstring>
#include <memory>
#include <vector>

#include <QDomDocument>
#include <QtTest>

#include "AutomationTrack.h"
#include "Engine.h"
#include "Song.h"
#include "Track.h"

class TrackTest : public QObject
{
	Q_OBJECT
private slots:
	void initTestCase()
	{
		using namespace lmms;
		Engine::init(true);
	}

	void cleanupTestCase()
	{
		using namespace lmms;
		Engine::destroy();
	}

	//! A new track was never muted before a solo, and saves it that way
	void NewTrackSavesNotMutedBeforeSolo()
	{
		using namespace lmms;

		constexpr int count = 100;
		int notMuted = 0;
		for (int i = 0; i < count; ++i)
		{
			// Leave non-zero bytes in memory of the track's size, so an uninitialized member is likely to see them
			{
				std::vector<std::unique_ptr<unsigned char[]>> junk;
				for (int j = 0; j < 16; ++j)
				{
					junk.emplace_back(new unsigned char[sizeof(AutomationTrack)]);
					std::memset(junk.back().get(), 0xA5, sizeof(AutomationTrack));
				}
			}

			Track* track = Track::create(Track::Type::Automation, Engine::getSong());
			QDomDocument doc;
			QDomElement parent = doc.createElement("song");
			doc.appendChild(parent);
			const QDomElement saved = track->saveState(doc, parent);
			if (saved.attribute("mutedBeforeSolo") == "0") { ++notMuted; }
			delete track;
		}
		QCOMPARE(notMuted, count);
	}
};

QTEST_GUILESS_MAIN(TrackTest)
#include "TrackTest.moc"
