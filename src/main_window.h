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
#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QWidget>

#include "soa_sim.h"

class ChartWidget;
class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QTabWidget;
class SimWidget;

/// The main window: the simulation, with the controls,
/// the 'Add person' panel and the chart next to it
class MainWindow : public QWidget
{
  Q_OBJECT
public:
  explicit MainWindow(QWidget* parent = nullptr);

private slots:
  void on_about();
  void on_add_custom();
  void on_add_standard();
  void on_clear_all();
  void on_interact();
  void on_measure();
  void on_move();

private:
  SoaSim m_sim;
  SimWidget* m_sim_widget;
  ChartWidget* m_chart;
  QCheckBox* m_show_add_person;
  QCheckBox* m_show_chart;
  QTabWidget* m_add_person;
  QComboBox* m_standard_type;
  QComboBox* m_standard_infected;
  QDoubleSpinBox* m_p_propose_safe;
  QDoubleSpinBox* m_p_agree_safe;
  QDoubleSpinBox* m_p_agree_unsafe;
  QComboBox* m_custom_infected;

  QWidget* create_add_person_panel();
};

#endif // MAIN_WINDOW_H
