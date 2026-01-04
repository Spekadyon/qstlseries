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

#include <QMessageBox>
#include <QDebug>

#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_stlseries(new StlSeries(this))
{
    ui->setupUi(this);

    connect(m_stlseries, &StlSeries::error, this, &MainWindow::onError);

    connect(ui->left_color, &QComboBox::currentIndexChanged, this, &MainWindow::onZoneConfigChange);
    connect(ui->left_saturation, &QComboBox::currentIndexChanged, this, &MainWindow::onZoneConfigChange);
    connect(ui->center_color, &QComboBox::currentIndexChanged, this, &MainWindow::onZoneConfigChange);
    connect(ui->center_saturation, &QComboBox::currentIndexChanged, this, &MainWindow::onZoneConfigChange);
    connect(ui->right_color, &QComboBox::currentIndexChanged, this, &MainWindow::onZoneConfigChange);
    connect(ui->right_saturation, &QComboBox::currentIndexChanged, this, &MainWindow::onZoneConfigChange);

    connect(this, &MainWindow::changeConfig, m_stlseries, &StlSeries::setZoneConfig);

    m_stlseries->start();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onError(StlseriesStatus status)
{
    QMessageBox::critical(this,
                          tr("QStlSeries error"),
                          tr("libstlseries returned an error: %1").arg(static_cast<int>(status)));
    ui->centralWidget->setDisabled(true);
}

void MainWindow::on_actionE_xit_triggered()
{
    QApplication::exit();
}

void MainWindow::onZoneConfigChange(int index)
{
    Q_UNUSED(index);

    if (sender() == ui->left_color || sender() == ui->left_saturation) {
        emit changeConfig(STLSERIES_ZONE_LEFT,
                          static_cast<StlseriesColor>(ui->left_color->currentIndex()),
                          static_cast<StlseriesSaturation>(ui->left_saturation->currentIndex()));

    } else if (sender() == ui->center_color || sender() == ui->center_saturation) {
        emit changeConfig(STLSERIES_ZONE_CENTER,
                          static_cast<StlseriesColor>(ui->center_color->currentIndex()),
                          static_cast<StlseriesSaturation>(ui->center_saturation->currentIndex()));

    } else if (sender() == ui->right_color || sender() == ui->right_saturation) {
        emit changeConfig(STLSERIES_ZONE_RIGHT,
                          static_cast<StlseriesColor>(ui->right_color->currentIndex()),
                          static_cast<StlseriesSaturation>(ui->right_saturation->currentIndex()));
    } else {
        qDebug() << Q_FUNC_INFO << "- Invalid sender: " << sender();
    }
}
