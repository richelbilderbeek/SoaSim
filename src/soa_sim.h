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
#ifndef SOA_SIM_H
#define SOA_SIM_H

#include <memory>
#include <random>
#include <vector>

#include "person.h"

/// The state of a couple
enum class InteractionState
{
  a_talks_b_listens,
  b_talks_a_listens,
  a_proposes_safe,
  b_agrees_safe,
  a_and_b_have_safe_sex,
  b_disagrees_safe,
  a_proposes_unsafe,
  b_agrees_unsafe,
  a_and_b_have_unsafe_sex,
  b_disagrees_unsafe,
  a_and_b_leave
};

/// Two persons that met
struct Interaction
{
  std::shared_ptr<Person> a;
  std::shared_ptr<Person> b;
  InteractionState state{InteractionState::a_talks_b_listens};
};

/// The simulation: persons walk around, meet, talk and may have sex.
/// Plain C++, no GUI dependencies
class SoaSim
{
public:
  /// Width and height of a person, in pixels
  static constexpr int person_size{32};

  SoaSim(int width, int height, unsigned seed);

  /// Add a person of a standard type at a random spot
  void add_person(PersonType type, bool is_infected);

  /// Add a person with custom behavior at a random spot
  void add_custom_person(
    double p_propose_safe,
    double p_agree_safe,
    double p_agree_unsafe,
    bool is_infected);

  /// Add the starting population: one infected Bad Boy and
  /// random others
  void add_start_population(int n_persons = 20);

  /// Remove everybody
  void clear();

  const std::vector<std::shared_ptr<Person>>& get_singles() const noexcept
  {
    return m_singles;
  }
  const std::vector<Interaction>& get_interactions() const noexcept
  {
    return m_interactions;
  }
  int get_width() const noexcept { return m_width; }
  int get_height() const noexcept { return m_height; }

  /// Percentage of persons that are infected, zero if there are no persons
  double get_percentage_infected() const;

  /// Let the singles meet and the couples progress their interaction
  void interact();

  /// Let the singles walk a bit
  void move();

  /// Set the size of the world
  void set_size(int width, int height);

private:
  int m_width;
  int m_height;
  std::mt19937 m_rng;
  std::vector<std::shared_ptr<Person>> m_singles;
  std::vector<Interaction> m_interactions;

  void do_interaction(Interaction& interaction);
  bool get_random_bool();
  double get_random_uniform();
  int get_random_x();
  int get_random_y();
};

#endif // SOA_SIM_H
