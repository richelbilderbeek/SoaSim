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
#include "chart_widget.h"

#include <QPainter>
#include <QPainterPath>

#include <algorithm>

ChartWidget::ChartWidget(QWidget* parent)
  : QWidget(parent)
{
  setMinimumSize(200, 160);
}

void ChartWidget::add(const double percentage_infected)
{
  m_values.push_back(percentage_infected);
  update();
}

void ChartWidget::clear()
{
  m_values.clear();
  update();
}

void ChartWidget::paintEvent(QPaintEvent*)
{
  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing);
  painter.fillRect(rect(), Qt::white);

  const QFontMetrics fm(painter.font());
  const int left{fm.horizontalAdvance("100") + fm.height() + 8};
  const int bottom{height() - 2 * fm.height() - 4};
  const int top{fm.height() / 2 + 2};
  const int right{width() - 10};
  const QRect plot(QPoint(left, top), QPoint(right, bottom));

  // Axes, ticks and labels
  painter.setPen(QPen(Qt::lightGray, 1));
  for (int p = 0; p <= 100; p += 25)
  {
    const int y{plot.bottom() - p * plot.height() / 100};
    painter.drawLine(plot.left(), y, plot.right(), y);
  }
  painter.setPen(Qt::black);
  for (int p = 0; p <= 100; p += 25)
  {
    const int y{plot.bottom() - p * plot.height() / 100};
    painter.drawText(
      QRect(fm.height(), y - fm.height() / 2, left - fm.height() - 4, fm.height()),
      Qt::AlignRight | Qt::AlignVCenter, QString::number(p));
  }
  painter.drawLine(plot.bottomLeft(), plot.bottomRight());
  painter.drawLine(plot.bottomLeft(), plot.topLeft());
  painter.drawText(
    QRect(left, height() - fm.height() - 2, plot.width(), fm.height()),
    Qt::AlignCenter, tr("Time"));
  painter.save();
  painter.translate(fm.height() - 2, plot.center().y());
  painter.rotate(-90);
  painter.drawText(
    QRect(-plot.height() / 2, -fm.height(), plot.height(), fm.height()),
    Qt::AlignCenter, tr("Percentage infected"));
  painter.restore();

  if (m_values.empty()) return;

  // The data, stretched over the width of the plot
  const double n{static_cast<double>(std::max<std::size_t>(m_values.size() - 1, 1))};
  QPainterPath path;
  for (std::size_t i = 0; i != m_values.size(); ++i)
  {
    const QPointF point(
      plot.left() + plot.width() * static_cast<double>(i) / n,
      plot.bottom() - plot.height() * m_values[i] / 100.0);
    if (i == 0) path.moveTo(point);
    else path.lineTo(point);
  }
  painter.setPen(QPen(Qt::red, 2));
  painter.drawPath(path);
  if (m_values.size() == 1)
  {
    painter.setBrush(Qt::red);
    painter.drawEllipse(path.currentPosition(), 2.0, 2.0);
  }
}
