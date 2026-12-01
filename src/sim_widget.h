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
#ifndef SIM_WIDGET_H
#define SIM_WIDGET_H

#include <QImage>
#include <QWidget>

#include "soa_sim.h"

/// Shows the persons walking around and their interactions
class SimWidget : public QWidget
{
  Q_OBJECT
public:
  explicit SimWidget(SoaSim& sim, QWidget* parent = nullptr);
  QSize sizeHint() const override { return QSize(560, 600); }

protected:
  void paintEvent(QPaintEvent* event) override;
  void resizeEvent(QResizeEvent* event) override;

private:
  SoaSim& m_sim;
  QImage m_bad_boy;
  QImage m_party_animal;
  QImage m_wise_guy;
  QImage m_custom;
  QImage m_shadow;
  QImage m_bla_left;
  QImage m_bla_right;
  QImage m_no;
  QImage m_yes;
  QImage m_propose_safe;
  QImage m_propose_unsafe;
  QImage m_safe_sex;
  QImage m_unsafe_sex;

  const QImage& get_image(PersonType type) const;
};

/// A globe that is darkest in the center, transparent outside
QImage create_globe(int r_max, int g_max, int b_max);

#endif // SIM_WIDGET_H
