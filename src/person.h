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
#ifndef PERSON_H
#define PERSON_H

/// The kind of person, which determines the behavior and the color
enum class PersonType
{
  bad_boy,      ///< Red: never proposes safe sex, always agrees to unsafe sex
  party_animal, ///< Green: sometimes proposes safe sex, agrees to anything
  wise_guy,     ///< Blue: always proposes safe sex, rarely agrees to unsafe sex
  custom        ///< White: behavior set by the user
};

/// A person walking around
struct Person
{
  Person(
    double any_x,
    double any_y,
    double any_direction,
    PersonType any_type,
    double any_p_propose_safe,
    double any_p_agree_safe,
    double any_p_agree_unsafe,
    bool any_is_infected
  );

  double x;
  double y;
  /// Direction in radians, zero is up
  double direction;
  PersonType type;
  /// Chance to propose safe sex, else unsafe sex is proposed
  double p_propose_safe;
  /// Chance to agree to a proposal of safe sex
  double p_agree_safe;
  /// Chance to agree to a proposal of unsafe sex
  double p_agree_unsafe;
  bool is_infected;
};

/// Create a person of a standard type
Person create_person(
  PersonType type, double x, double y, double direction, bool is_infected);

#endif // PERSON_H
