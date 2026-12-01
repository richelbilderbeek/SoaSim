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
#include "soa_sim.h"

#include <algorithm>
#include <cassert>
#include <cmath>

namespace {

constexpr double pi{3.14159265358979323846};

double get_distance(const Person& a, const Person& b)
{
  return std::hypot(a.x - b.x, a.y - b.y);
}

} // namespace

SoaSim::SoaSim(const int width, const int height, const unsigned seed)
  : m_width{std::max(width, 2 * person_size)},
    m_height{std::max(height, 2 * person_size)},
    m_rng(seed)
{
}

void SoaSim::add_person(const PersonType type, const bool is_infected)
{
  assert(type != PersonType::custom);
  m_singles.push_back(std::make_shared<Person>(create_person(
    type,
    get_random_x(),
    get_random_y(),
    2.0 * pi * get_random_uniform(),
    is_infected
  )));
}

void SoaSim::add_custom_person(
  const double p_propose_safe,
  const double p_agree_safe,
  const double p_agree_unsafe,
  const bool is_infected)
{
  m_singles.push_back(std::make_shared<Person>(
    get_random_x(),
    get_random_y(),
    2.0 * pi * get_random_uniform(),
    PersonType::custom,
    p_propose_safe,
    p_agree_safe,
    p_agree_unsafe,
    is_infected
  ));
}

void SoaSim::add_start_population(const int n_persons)
{
  // First add an infected Bad Boy
  add_person(PersonType::bad_boy, true);
  std::uniform_int_distribution<int> d(0, 2);
  for (int i = 1; i < n_persons; ++i)
  {
    switch (d(m_rng))
    {
      case 0: add_person(PersonType::bad_boy, false); break;
      case 1: add_person(PersonType::party_animal, false); break;
      default: add_person(PersonType::wise_guy, false); break;
    }
  }
}

void SoaSim::clear()
{
  m_singles.clear();
  m_interactions.clear();
}

void SoaSim::do_interaction(Interaction& i)
{
  using S = InteractionState;
  switch (i.state)
  {
    case S::a_talks_b_listens:
      // Conversation
      if (get_random_bool()) { i.state = S::b_talks_a_listens; return; }
      // Propose sex
      if (get_random_bool())
      {
        i.state = get_random_uniform() < i.a->p_propose_safe
          ? S::a_proposes_safe : S::a_proposes_unsafe;
      }
      return;
    case S::b_talks_a_listens:
      if (get_random_bool()) i.state = S::a_talks_b_listens;
      return;
    case S::a_proposes_safe:
      i.state = get_random_uniform() < i.b->p_agree_safe
        ? S::b_agrees_safe : S::b_disagrees_safe;
      return;
    case S::b_agrees_safe:
      i.state = S::a_and_b_have_safe_sex;
      return;
    case S::a_proposes_unsafe:
      i.state = get_random_uniform() < i.b->p_agree_unsafe
        ? S::b_agrees_unsafe : S::b_disagrees_unsafe;
      return;
    case S::b_agrees_unsafe:
      i.state = S::a_and_b_have_unsafe_sex;
      return;
    case S::a_and_b_have_unsafe_sex:
      // If one is infected, both become infected
      if (i.a->is_infected || i.b->is_infected)
      {
        i.a->is_infected = true;
        i.b->is_infected = true;
      }
      i.state = S::a_and_b_leave;
      return;
    case S::a_and_b_have_safe_sex:
    case S::b_disagrees_safe:
    case S::b_disagrees_unsafe:
      i.state = S::a_and_b_leave;
      return;
    case S::a_and_b_leave:
      assert(!"Couples that left should have been removed"); // !OCLINT
      return;
  }
}

double SoaSim::get_percentage_infected() const
{
  int n_infected{0};
  int n_persons{0};
  for (const auto& p : m_singles)
  {
    ++n_persons;
    if (p->is_infected) ++n_infected;
  }
  for (const auto& i : m_interactions)
  {
    n_persons += 2;
    if (i.a->is_infected) ++n_infected;
    if (i.b->is_infected) ++n_infected;
  }
  if (n_persons == 0) return 0.0;
  return 100.0 * static_cast<double>(n_infected)
    / static_cast<double>(n_persons);
}

bool SoaSim::get_random_bool()
{
  return std::bernoulli_distribution(0.5)(m_rng);
}

double SoaSim::get_random_uniform()
{
  return std::uniform_real_distribution<double>(0.0, 1.0)(m_rng);
}

int SoaSim::get_random_x()
{
  return std::uniform_int_distribution<int>(0, m_width - person_size - 1)(m_rng);
}

int SoaSim::get_random_y()
{
  return std::uniform_int_distribution<int>(0, m_height - person_size - 1)(m_rng);
}

void SoaSim::interact()
{
  // Detect new couples
  for (std::size_t i = 0; i < m_singles.size(); ++i)
  {
    for (std::size_t j = i + 1; j < m_singles.size(); ++j)
    {
      if (get_distance(*m_singles[i], *m_singles[j]) < person_size)
      {
        m_interactions.push_back(Interaction{m_singles[i], m_singles[j]});
        // Remove j first, as it has the higher index
        m_singles.erase(m_singles.begin() + static_cast<long>(j));
        m_singles.erase(m_singles.begin() + static_cast<long>(i));
        --i; // Index i now holds the next single
        break;
      }
    }
  }

  // Couples that ended their interaction walk away from each other
  for (auto& i : m_interactions)
  {
    if (i.state != InteractionState::a_and_b_leave) continue;
    i.a->direction -= pi;
    i.b->direction += pi;
    m_singles.push_back(i.b);
    m_singles.push_back(i.a);
  }
  m_interactions.erase(
    std::remove_if(
      m_interactions.begin(), m_interactions.end(),
      [](const Interaction& i)
      {
        return i.state == InteractionState::a_and_b_leave;
      }),
    m_interactions.end()
  );

  // Progress the interactions
  for (auto& i : m_interactions) do_interaction(i);
}

void SoaSim::move()
{
  const double speed{5.0};
  for (auto& p : m_singles)
  {
    p->direction += (get_random_uniform() * pi * 2.0 * 0.05) - (0.025 * pi * 2.0);
    p->x += std::sin(p->direction) * speed;
    p->y -= std::cos(p->direction) * speed;
    // Stay in the world, leaving room at the top-left for speech balloons
    if (p->x + person_size > m_width)
    {
      p->x = m_width - person_size;
      p->direction += pi;
    }
    else if (p->x < person_size)
    {
      p->x = person_size;
      p->direction -= pi;
    }
    if (p->y + person_size > m_height)
    {
      p->y = m_height - person_size;
      p->direction += pi;
    }
    else if (p->y < person_size)
    {
      p->y = person_size;
      p->direction -= pi;
    }
  }
}

void SoaSim::set_size(const int width, const int height)
{
  m_width = std::max(width, 2 * person_size);
  m_height = std::max(height, 2 * person_size);
}
