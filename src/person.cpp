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
#include "person.h"

#include <cassert>

Person::Person(
  const double any_x,
  const double any_y,
  const double any_direction,
  const PersonType any_type,
  const double any_p_propose_safe,
  const double any_p_agree_safe,
  const double any_p_agree_unsafe,
  const bool any_is_infected
)
  : x{any_x},
    y{any_y},
    direction{any_direction},
    type{any_type},
    p_propose_safe{any_p_propose_safe},
    p_agree_safe{any_p_agree_safe},
    p_agree_unsafe{any_p_agree_unsafe},
    is_infected{any_is_infected}
{
}

Person create_person(
  const PersonType type,
  const double x,
  const double y,
  const double direction,
  const bool is_infected)
{
  switch (type)
  {
    case PersonType::bad_boy:
      return Person(x, y, direction, type, 0.0, 0.1, 1.0, is_infected);
    case PersonType::party_animal:
      return Person(x, y, direction, type, 0.5, 1.0, 1.0, is_infected);
    case PersonType::wise_guy:
      return Person(x, y, direction, type, 1.0, 1.0, 0.1, is_infected);
    case PersonType::custom:
      break;
  }
  assert(!"Custom persons need their probabilities set"); // !OCLINT
  return Person(x, y, direction, type, 0.5, 0.5, 0.5, is_infected);
}
