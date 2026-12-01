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
#include "main_window.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QTabWidget>
#include <QTimer>
#include <QVBoxLayout>

#include <random>

#include "chart_widget.h"
#include "sim_widget.h"

namespace {

QComboBox* create_infected_combo_box()
{
  auto* combo_box = new QComboBox;
  combo_box->addItems({QObject::tr("Yes"), QObject::tr("No")});
  combo_box->setCurrentIndex(1);
  return combo_box;
}

QDoubleSpinBox* create_probability_spin_box()
{
  auto* spin_box = new QDoubleSpinBox;
  spin_box->setRange(0.0, 1.0);
  spin_box->setSingleStep(0.1);
  spin_box->setDecimals(2);
  spin_box->setValue(0.5);
  return spin_box;
}

} // namespace

MainWindow::MainWindow(QWidget* parent)
  : QWidget(parent),
    m_sim(560, 600, std::random_device{}()),
    m_sim_widget{new SimWidget(m_sim)},
    m_chart{new ChartWidget},
    m_show_add_person{new QCheckBox(tr("Add person"))},
    m_show_chart{new QCheckBox(tr("Show chart"))},
    m_add_person{nullptr},
    m_standard_type{nullptr},
    m_standard_infected{nullptr},
    m_p_propose_safe{nullptr},
    m_p_agree_safe{nullptr},
    m_p_agree_unsafe{nullptr},
    m_custom_infected{nullptr}
{
  setWindowTitle(tr("SoaSim (C) 2007 Richel Bilderbeek"));

  // Controls at the top
  auto* clear_all = new QPushButton(tr("Clear all"));
  auto* about = new QPushButton(tr("About"));
  auto* controls = new QHBoxLayout;
  controls->addWidget(clear_all);
  controls->addWidget(m_show_add_person);
  controls->addWidget(m_show_chart);
  controls->addStretch();
  controls->addWidget(about);

  // Panels at the right
  auto* panel = create_add_person_panel();
  auto* chart_title = new QLabel(tr("Infected persons in time"));
  auto* side = new QVBoxLayout;
  side->addWidget(panel);
  side->addWidget(chart_title);
  side->addWidget(m_chart);
  side->addStretch();
  auto* side_widget = new QWidget;
  side_widget->setLayout(side);
  side_widget->setFixedWidth(280);
  side->setContentsMargins(0, 0, 0, 0);

  auto* center = new QHBoxLayout;
  center->addWidget(m_sim_widget, 1);
  center->addWidget(side_widget);

  auto* layout = new QVBoxLayout(this);
  layout->addLayout(controls);
  layout->addLayout(center, 1);

  // Panels are hidden at the start, as in the original
  panel->setVisible(false);
  chart_title->setVisible(false);
  m_chart->setVisible(false);
  side_widget->setVisible(false);
  const auto update_side = [=]()
  {
    panel->setVisible(m_show_add_person->isChecked());
    chart_title->setVisible(m_show_chart->isChecked());
    m_chart->setVisible(m_show_chart->isChecked());
    side_widget->setVisible(
      m_show_add_person->isChecked() || m_show_chart->isChecked());
  };
  connect(m_show_add_person, &QCheckBox::toggled, this, update_side);
  connect(m_show_chart, &QCheckBox::toggled, this, update_side);
  connect(clear_all, &QPushButton::clicked, this, &MainWindow::on_clear_all);
  connect(about, &QPushButton::clicked, this, &MainWindow::on_about);

  m_sim.add_start_population();

  auto* move_timer = new QTimer(this);
  connect(move_timer, &QTimer::timeout, this, &MainWindow::on_move);
  move_timer->start(16);
  auto* interact_timer = new QTimer(this);
  connect(interact_timer, &QTimer::timeout, this, &MainWindow::on_interact);
  interact_timer->start(1000);
  auto* measure_timer = new QTimer(this);
  connect(measure_timer, &QTimer::timeout, this, &MainWindow::on_measure);
  measure_timer->start(10000);
  on_measure();

  resize(860, 680);
}

QWidget* MainWindow::create_add_person_panel()
{
  m_add_person = new QTabWidget;

  // Standard person
  m_standard_type = new QComboBox;
  m_standard_type->addItems({tr("Bad Boy"), tr("Party Animal"), tr("Wise Guy")});
  m_standard_infected = create_infected_combo_box();
  auto* add_standard = new QPushButton(tr("Add"));
  auto* standard = new QWidget;
  auto* standard_layout = new QFormLayout(standard);
  standard_layout->addRow(tr("Type"), m_standard_type);
  standard_layout->addRow(tr("Infected"), m_standard_infected);
  standard_layout->addRow(add_standard);
  m_add_person->addTab(standard, tr("Standard"));
  connect(add_standard, &QPushButton::clicked, this, &MainWindow::on_add_standard);

  // Custom person
  m_p_propose_safe = create_probability_spin_box();
  m_p_agree_safe = create_probability_spin_box();
  m_p_agree_unsafe = create_probability_spin_box();
  m_custom_infected = create_infected_combo_box();
  auto* add_custom = new QPushButton(tr("Add"));
  auto* custom = new QWidget;
  auto* custom_layout = new QFormLayout(custom);
  custom_layout->addRow(tr("pProposeSafe"), m_p_propose_safe);
  custom_layout->addRow(tr("pAgreeSafe"), m_p_agree_safe);
  custom_layout->addRow(tr("pAgreeUnsafe"), m_p_agree_unsafe);
  custom_layout->addRow(tr("Infected"), m_custom_infected);
  custom_layout->addRow(add_custom);
  m_add_person->addTab(custom, tr("Custom"));
  connect(add_custom, &QPushButton::clicked, this, &MainWindow::on_add_custom);

  return m_add_person;
}

void MainWindow::on_about()
{
  // Not using QMessageBox::exec, as a blocking event loop
  // does not work in a web browser
  auto* box = new QMessageBox(
    QMessageBox::Information,
    tr("About"),
    tr(
      "<h2>SoaSim</h2>"
      "<p>A simulator of sexually transmitted diseases</p>"
      "<p>(C) 2007 Rich&egrave;l Bilderbeek<br>"
      "Programmed at the 16th of December 2007</p>"
      "<p>Licenced under GPL 3.0</p>"
      "<p><a href='https://github.com/richelbilderbeek/SoaSim'>"
      "https://github.com/richelbilderbeek/SoaSim</a></p>"
    ),
    QMessageBox::Ok,
    this
  );
  box->setAttribute(Qt::WA_DeleteOnClose);
  box->open();
}

void MainWindow::on_add_custom()
{
  m_sim.add_custom_person(
    m_p_propose_safe->value(),
    m_p_agree_safe->value(),
    m_p_agree_unsafe->value(),
    m_custom_infected->currentIndex() == 0
  );
}

void MainWindow::on_add_standard()
{
  const bool is_infected{m_standard_infected->currentIndex() == 0};
  switch (m_standard_type->currentIndex())
  {
    case 0: m_sim.add_person(PersonType::bad_boy, is_infected); break;
    case 1: m_sim.add_person(PersonType::party_animal, is_infected); break;
    default: m_sim.add_person(PersonType::wise_guy, is_infected); break;
  }
}

void MainWindow::on_clear_all()
{
  m_chart->clear();
  m_sim.clear();
  m_sim_widget->update();
}

void MainWindow::on_interact()
{
  m_sim.interact();
}

void MainWindow::on_measure()
{
  m_chart->add(m_sim.get_percentage_infected());
}

void MainWindow::on_move()
{
  m_sim.move();
  m_sim_widget->update();
}
