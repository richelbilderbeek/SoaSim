/*
  SoaSim, a simulator of sexually transmitted diseases
  Copyright (C) 2007-2026  Richel Bilderbeek

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
#ifndef CHART_WIDGET_H
#define CHART_WIDGET_H

#include <QWidget>
#include <vector>

/// Line chart of the percentage of infected persons in time
class ChartWidget : public QWidget
{
  Q_OBJECT
public:
  explicit ChartWidget(QWidget* parent = nullptr);
  void add(double percentage_infected);
  void clear();
  QSize sizeHint() const override { return QSize(280, 220); }

protected:
  void paintEvent(QPaintEvent* event) override;

private:
  std::vector<double> m_values;
};

#endif // CHART_WIDGET_H
