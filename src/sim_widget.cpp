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
#include "sim_widget.h"

#include <QPainter>
#include <QResizeEvent>

#include <algorithm>
#include <cmath>

QImage create_globe(const int r_max, const int g_max, const int b_max)
{
  const int size{SoaSim::person_size};
  QImage image(size, size, QImage::Format_ARGB32);
  const double mid{static_cast<double>(size) / 2.0};
  for (int y = 0; y != size; ++y)
  {
    for (int x = 0; x != size; ++x)
    {
      const double dist{std::hypot(x - mid, y - mid)};
      if (dist > mid)
      {
        image.setPixel(x, y, qRgba(0, 0, 0, 0));
        continue;
      }
      const double f{dist / mid};
      // Never use a zero, as black was the transparent color
      image.setPixel(x, y, qRgb(
        std::max(1, static_cast<int>(f * r_max)),
        std::max(1, static_cast<int>(f * g_max)),
        std::max(1, static_cast<int>(f * b_max))
      ));
    }
  }
  return image;
}

SimWidget::SimWidget(SoaSim& sim, QWidget* parent)
  : QWidget(parent),
    m_sim{sim},
    m_bad_boy{create_globe(255, 0, 0)},
    m_party_animal{create_globe(0, 255, 0)},
    m_wise_guy{create_globe(0, 0, 255)},
    m_custom{create_globe(255, 255, 255)},
    m_shadow{create_globe(64, 64, 64)},
    m_bla_left(":/resources/bla_left.png"),
    m_bla_right(":/resources/bla_right.png"),
    m_no(":/resources/no.png"),
    m_yes(":/resources/yes.png"),
    m_propose_safe(":/resources/propose_safe.png"),
    m_propose_unsafe(":/resources/propose_unsafe.png"),
    m_safe_sex(":/resources/safe_sex.png"),
    m_unsafe_sex(":/resources/unsafe_sex.png")
{
  setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
  setAttribute(Qt::WA_OpaquePaintEvent);
}

const QImage& SimWidget::get_image(const PersonType type) const
{
  switch (type)
  {
    case PersonType::bad_boy: return m_bad_boy;
    case PersonType::party_animal: return m_party_animal;
    case PersonType::wise_guy: return m_wise_guy;
    case PersonType::custom: break;
  }
  return m_custom;
}

void SimWidget::paintEvent(QPaintEvent*)
{
  QPainter painter(this);
  painter.fillRect(rect(), Qt::white);

  const auto draw = [&painter](const double x, const double y, const QImage& image)
  {
    painter.drawImage(static_cast<int>(x), static_cast<int>(y), image);
  };

  // Infected persons cast a shadow
  for (const auto& p : m_sim.get_singles())
  {
    if (p->is_infected) draw(p->x + 4, p->y + 4, m_shadow);
  }
  for (const auto& i : m_sim.get_interactions())
  {
    if (i.a->is_infected) draw(i.a->x + 4, i.a->y + 4, m_shadow);
    if (i.b->is_infected) draw(i.b->x + 4, i.b->y + 4, m_shadow);
  }

  for (const auto& p : m_sim.get_singles())
  {
    draw(p->x, p->y, get_image(p->type));
  }

  const int s{SoaSim::person_size};
  for (const auto& i : m_sim.get_interactions())
  {
    const Person& a{*i.a};
    const Person& b{*i.b};
    draw(a.x, a.y, get_image(a.type));
    draw(b.x, b.y, get_image(b.type));
    using S = InteractionState;
    switch (i.state)
    {
      case S::a_talks_b_listens: draw(a.x + s, a.y - s, m_bla_left); break;
      case S::b_talks_a_listens: draw(b.x - s, b.y - s, m_bla_right); break;
      case S::a_proposes_safe: draw(a.x + s, a.y - s, m_propose_safe); break;
      case S::a_proposes_unsafe: draw(a.x + s, a.y - s, m_propose_unsafe); break;
      case S::b_agrees_safe:
      case S::b_agrees_unsafe: draw(b.x - s, b.y - s, m_yes); break;
      case S::b_disagrees_safe:
      case S::b_disagrees_unsafe: draw(b.x - s, b.y - s, m_no); break;
      case S::a_and_b_have_safe_sex: draw(a.x, a.y, m_safe_sex); break;
      case S::a_and_b_have_unsafe_sex: draw(a.x, a.y, m_unsafe_sex); break;
      case S::a_and_b_leave: break;
    }
  }
}

void SimWidget::resizeEvent(QResizeEvent* event)
{
  m_sim.set_size(event->size().width(), event->size().height());
  QWidget::resizeEvent(event);
}
