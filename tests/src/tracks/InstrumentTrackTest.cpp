/*
 * InstrumentTrackTest.cpp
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

#include <QDomDocument>
#include <QtTest>

#include "Engine.h"
#include "InstrumentTrack.h"
#include "ProjectJournal.h"
#include "Song.h"
#include "Track.h"

class InstrumentTrackTest : public QObject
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

	//! Saving an instrument track with an auto assigned MIDI device leaves no undo step behind
	void SavingLeavesNoUndoStep()
	{
		using namespace lmms;

		ProjectJournal* journal = Engine::projectJournal();
		journal->setJournalling(true);

		auto track = dynamic_cast<InstrumentTrack*>(Track::create(Track::Type::Instrument, Engine::getSong()));
		QVERIFY(track != nullptr);
		track->autoAssignMidiDevice(true);
		journal->clearJournal();

		QDomDocument doc;
		QDomElement parent = doc.createElement("song");
		doc.appendChild(parent);
		track->saveState(doc, parent);
		QVERIFY(!journal->canUndo());

		// The journal is on again: a change made by the user is still an undo step
		track->volumeModel()->setValue(30.f);
		QVERIFY(journal->canUndo());

		delete track;
	}
};

QTEST_GUILESS_MAIN(InstrumentTrackTest)
#include "InstrumentTrackTest.moc"
