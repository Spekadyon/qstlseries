/*
 * Copyright 2015-2026 - Geoffrey Brun <geoffrey+git@spekadyon.org>
 *
 * This file is part of qstlseries.
 *
 * qstlseries is free software: you can redistribute it and/or modify it under
 * the terms of the GNU Lesser General Public License as published by the Free
 * Software Foundation, either version 3 of the License, or (at your option)
 * any later version.
 *
 * qstlseries is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License
 * for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with qstlseries. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef QSTLSERIES_H
#define QSTLSERIES_H

#include <stlseries.h>

#include <QObject>



class StlSeries : public QObject
{
    Q_OBJECT
public:
    explicit StlSeries(QObject *parent = nullptr);
    ~StlSeries() override;

signals:
    void error(StlseriesStatus status);

public slots:
    void start();
    void stop();
    void setZoneConfig(StlseriesZone zone, StlseriesColor color, StlseriesSaturation saturation);

private slots:

private:
    STLSERIES m_stlseries;
};

#endif // QSTLSERIES_H
