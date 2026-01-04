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

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "qstlseries.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

signals:
    void changeConfig(StlseriesZone zone, StlseriesColor color, StlseriesSaturation saturation);

private slots:
    void onError(StlseriesStatus status);
    void on_actionE_xit_triggered();
    void onZoneConfigChange(int index);

private:
    Ui::MainWindow *ui;
    StlSeries *m_stlseries;
};
#endif // MAINWINDOW_H
