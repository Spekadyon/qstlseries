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

/*******************************************************************************
 *
 * Includes
 *
 ******************************************************************************/

#include "qstlseries.h"


/*******************************************************************************
 *
 * CTOR/DTOR
 *
 ******************************************************************************/

StlSeries::StlSeries(QObject *parent)
    : QObject{parent}
    , m_stlseries{nullptr}
{
}

StlSeries::~StlSeries()
{
    if (m_stlseries != nullptr) {
        stlseries_close(m_stlseries);
    }
}


/*******************************************************************************
 *
 * Public slots
 *
 ******************************************************************************/

void StlSeries::start()
{
    enum StlseriesStatus status;

    m_stlseries = stlseries_open(&status);

    if (m_stlseries == nullptr) {
        emit error(status);
    }
}

void StlSeries::stop()
{
    if (m_stlseries != nullptr) {
        auto status = stlseries_close(m_stlseries);
        if (status !=  STLSERIES_OK) {
            emit error(status);
        }
    }
}

void StlSeries::setZoneConfig(StlseriesZone zone, StlseriesColor color, StlseriesSaturation saturation)
{
    if (m_stlseries == nullptr) {
        emit error(STLSERIES_EINIT);
        return;
    }

    auto status = stlseries_setcolor_normal(m_stlseries, zone, color, saturation);
    if (status != STLSERIES_OK) {
        emit error(status);
    }
}
