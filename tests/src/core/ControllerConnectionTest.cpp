/*
 * ControllerConnectionTest.cpp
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

#include <QPointer>
#include <QtTest>

#include "AutomatableModel.h"
#include "ControllerConnection.h"
#include "Engine.h"
#include "LfoController.h"
#include "Song.h"

class ControllerConnectionTest : public QObject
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

	//! A connection moved from controller A to controller B is not deleted when A is deleted
	void ConnectionMovedToAnotherControllerSurvivesTheOldOne()
	{
		using namespace lmms;

		Song* song = Engine::getSong();
		auto a = new LfoController(song);
		auto b = new LfoController(song);
		song->addController(a);
		song->addController(b);

		FloatModel knob(0.f, 0.f, 1.f, 0.01f);
		knob.setControllerConnection(new ControllerConnection(a));
		QPointer<ControllerConnection> connection = knob.controllerConnection();

		// What choosing another controller in the connection dialog does
		connection->setController(b);
		QCOMPARE(connection->getController(), b);

		song->removeController(a);
		QVERIFY(!connection.isNull());
		QCOMPARE(knob.controllerConnection(), connection.data());
		QCOMPARE(connection->getController(), b);

		song->removeController(b);
	}
};

QTEST_GUILESS_MAIN(ControllerConnectionTest)
#include "ControllerConnectionTest.moc"
