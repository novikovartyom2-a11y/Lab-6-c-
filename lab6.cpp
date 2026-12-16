#include "lab6_tasks.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {

bool isPositiveFinite(double value) {
  return std::isfinite(value) && value > 0.0;
}

bool readNonEmptyString(const std::string& prompt, std::string* result) {
  while (true) {
    std::cout << prompt;
    if (!std::getline(std::cin, *result)) {
      return false;
    }
    if (!result->empty()) {
      return true;
    }
    std::cout << "Invalid input\n";
  }
}

bool readPositiveDouble(const std::string& prompt, double* result) {
  std::string line;
  while (true) {
    std::cout << prompt;
    if (!std::getline(std::cin, line)) {
      return false;
    }
    std::istringstream stream(line);
    std::string extra;
    if ((stream >> *result) && !(stream >> extra) && std::isfinite(*result) &&
        *result > 0.0) {
      return true;
    }
    std::cout << "Invalid input\n";
  }
}

bool readDoubleInRange(const std::string& prompt, double min_val,
                       double max_val, double* result) {
  std::string line;
  while (true) {
    std::cout << prompt;
    if (!std::getline(std::cin, line)) {
      return false;
    }
    std::istringstream stream(line);
    std::string extra;
    if ((stream >> *result) && !(stream >> extra) && std::isfinite(*result) &&
        *result >= min_val && *result <= max_val) {
      return true;
    }
    std::cout << "Invalid input\n";
  }
}

bool readNonNegativeInt(const std::string& prompt, int* result) {
  std::string line;
  while (true) {
    std::cout << prompt;
    if (!std::getline(std::cin, line)) {
      return false;
    }
    std::istringstream stream(line);
    std::string extra;
    if ((stream >> *result) && !(stream >> extra) && *result >= 0) {
      return true;
    }
    std::cout << "Invalid input\n";
  }
}

template <typename T>
void printVector(const std::vector<T>& items) {
  std::cout << "[";
  for (std::size_t i = 0; i < items.size(); i++) {
    if (i > 0) {
      std::cout << ", ";
    }
    std::cout << items[i];
  }
  std::cout << "]";
}

}

Appliance::Appliance(const std::string& name) : name_(name) {
  if (name_.empty()) {
    throw std::invalid_argument("Name must not be empty");
  }
}

const std::string& Appliance::getName() const { return name_; }

void Appliance::print() const {
  printBaseInfo();
  std::cout << "\n";
}

void Appliance::printBaseInfo() const { std::cout << "Name: " << name_; }

Heater::Heater(const std::string& name, double power, double hours)
    : Appliance(name), power_(power), hours_(hours) {
  if (!isPositiveFinite(power_) || !isPositiveFinite(hours_)) {
    throw std::invalid_argument("Invalid heater parameters");
  }
}

double Heater::value() const { return power_ * hours_; }

void Heater::print() const {
  std::cout << "[Heater] ";
  printBaseInfo();
  std::cout << std::fixed << std::setprecision(2) << ", p = " << power_
            << " kW, t = " << hours_ << " h, energy = " << value() << " kWh\n";
}

Lamp::Lamp(const std::string& name, double power, double hours, int count)
    : Appliance(name), power_(power), hours_(hours), count_(count) {
  if (!isPositiveFinite(power_) || !isPositiveFinite(hours_) || count_ < 0) {
    throw std::invalid_argument("Invalid lamp parameters");
  }
}

double Lamp::value() const { return power_ * hours_ * count_; }

void Lamp::print() const {
  std::cout << "[Lamp] ";
  printBaseInfo();
  std::cout << std::fixed << std::setprecision(2) << ", p = " << power_
            << " kW, t = " << hours_ << " h, n = " << count_
            << ", energy = " << value() << " kWh\n";
}

AirConditioner::AirConditioner(const std::string& name, double power,
                               double hours, double duty_cycle)
    : Appliance(name),
      power_(power),
      hours_(hours),
      duty_cycle_(duty_cycle) {
  if (!isPositiveFinite(power_) || !isPositiveFinite(hours_) ||
      !std::isfinite(duty_cycle_) || duty_cycle_ < 0.0 ||
      duty_cycle_ > 100.0) {
    throw std::invalid_argument("Invalid air conditioner parameters");
  }
}

double AirConditioner::value() const {
  return power_ * hours_ * duty_cycle_ / 100.0;
}

void AirConditioner::print() const {
  std::cout << "[AirConditioner] ";
  printBaseInfo();
  std::cout << std::fixed << std::setprecision(2) << ", p = " << power_
            << " kW, t = " << hours_ << " h, k = " << duty_cycle_
            << "%, energy = " << value() << " kWh\n";
}

PolyAppliance::PolyAppliance(const std::string& name) : name_(name) {
  if (name_.empty()) {
    throw std::invalid_argument("Name must not be empty");
  }
}

const std::string& PolyAppliance::getName() const { return name_; }

void PolyAppliance::printName() const { std::cout << "Name: " << name_; }

PolyHeater::PolyHeater(const std::string& name, double power, double hours)
    : PolyAppliance(name), power_(power), hours_(hours) {
  if (!isPositiveFinite(power_) || !isPositiveFinite(hours_)) {
    throw std::invalid_argument("Invalid heater parameters");
  }
}

double PolyHeater::value() const { return power_ * hours_; }

void PolyHeater::print() const {
  std::cout << "[Heater] ";
  printName();
  std::cout << std::fixed << std::setprecision(2) << ", p = " << power_
            << " kW, t = " << hours_ << " h, energy = " << value() << " kWh\n";
}

PolyLamp::PolyLamp(const std::string& name, double power, double hours,
                   int count)
    : PolyAppliance(name), power_(power), hours_(hours), count_(count) {
  if (!isPositiveFinite(power_) || !isPositiveFinite(hours_) || count_ < 0) {
    throw std::invalid_argument("Invalid lamp parameters");
  }
}

double PolyLamp::value() const { return power_ * hours_ * count_; }

void PolyLamp::print() const {
  std::cout << "[Lamp] ";
  printName();
  std::cout << std::fixed << std::setprecision(2) << ", p = " << power_
            << " kW, t = " << hours_ << " h, n = " << count_
            << ", energy = " << value() << " kWh\n";
}

PolyAirConditioner::PolyAirConditioner(const std::string& name, double power,
                                       double hours, double duty_cycle)
    : PolyAppliance(name),
      power_(power),
      hours_(hours),
      duty_cycle_(duty_cycle) {
  if (!isPositiveFinite(power_) || !isPositiveFinite(hours_) ||
      !std::isfinite(duty_cycle_) || duty_cycle_ < 0.0 ||
      duty_cycle_ > 100.0) {
    throw std::invalid_argument("Invalid air conditioner parameters");
  }
}

double PolyAirConditioner::value() const {
  return power_ * hours_ * duty_cycle_ / 100.0;
}

void PolyAirConditioner::print() const {
  std::cout << "[AirConditioner] ";
  printName();
  std::cout << std::fixed << std::setprecision(2) << ", p = " << power_
            << " kW, t = " << hours_ << " h, k = " << duty_cycle_
            << "%, energy = " << value() << " kWh\n";
}

void Lab6Tasks::processAppliances(
    const std::vector<std::unique_ptr<PolyAppliance>>& items) {
  if (items.empty()) {
    std::cout << "Collection is empty. Sum = 0.00 kWh\n";
    return;
  }

  double sum = 0.0;
  std::size_t max_index = 0;
  double max_value = items[0]->value();

  for (std::size_t i = 0; i < items.size(); i++) {
    items[i]->print();
    double current = items[i]->value();
    sum += current;
    if (current > max_value) {
      max_value = current;
      max_index = i;
    }
  }

  double avg = sum / static_cast<double>(items.size());
  std::cout << std::fixed << std::setprecision(2);
  std::cout << "Sum: " << sum << " kWh\n";
  std::cout << "Average: " << avg << " kWh\n";
  std::cout << "Max object: " << items[max_index]->getName() << " ("
            << max_value << " kWh)\n";
}

void Lab6Tasks::runTask1() {
  std::cout << "Task 1.9\n";
  std::string name;
  double power = 0.0;
  double hours = 0.0;
  int count = 0;
  double duty_cycle = 0.0;

  if (!readNonEmptyString("Enter heater name:", &name) ||
      !readPositiveDouble("Enter power p (kW):", &power) ||
      !readPositiveDouble("Enter hours t (h):", &hours)) {
    return;
  }
  Heater heater(name, power, hours);

  if (!readNonEmptyString("Enter lamp name:", &name) ||
      !readPositiveDouble("Enter power p (kW):", &power) ||
      !readPositiveDouble("Enter hours t (h):", &hours) ||
      !readNonNegativeInt("Enter count n:", &count)) {
    return;
  }
  Lamp lamp(name, power, hours, count);

  if (!readNonEmptyString("Enter air conditioner name:", &name) ||
      !readPositiveDouble("Enter power p (kW):", &power) ||
      !readPositiveDouble("Enter hours t (h):", &hours) ||
      !readDoubleInRange("Enter duty cycle k (0-100):", 0.0, 100.0, &duty_cycle)) {
    return;
  }
  AirConditioner ac(name, power, hours, duty_cycle);

  heater.print();
  lamp.print();
  ac.print();
}

void Lab6Tasks::runTask2() {
  std::cout << "Task 2.9\n";

  std::vector<std::unique_ptr<PolyAppliance>> empty_items;
  processAppliances(empty_items);

  std::vector<std::unique_ptr<PolyAppliance>> items;
  items.push_back(std::make_unique<PolyHeater>("Heater 1", 1.5, 4.0));
  items.push_back(std::make_unique<PolyHeater>("Heater 2", 2.0, 3.0));
  items.push_back(std::make_unique<PolyLamp>("Lamp 1", 0.02, 5.0, 4));
  items.push_back(std::make_unique<PolyLamp>("Lamp 2", 0.05, 4.0, 3));
  items.push_back(std::make_unique<PolyAirConditioner>("AC 1", 1.2, 10.0, 50.0));
  items.push_back(std::make_unique<PolyAirConditioner>("AC 2", 1.8, 5.0, 80.0));

  processAppliances(items);
  items.clear();
  std::cout << "Cleared collection size: " << items.size() << "\n";
}

void Lab6Tasks::runTask3() {
  std::cout << "Task 3.9\n";

  std::vector<int> i_empty;
  std::vector<int> i_one = {5};
  std::vector<int> i_rep = {8, 2, 5, 2, 9, 1, 5};
  std::cout << "int empty (< 5): ";
  printVector(filterLess(i_empty, 5));
  std::cout << "\nint one [5] (< 5): ";
  printVector(filterLess(i_one, 5));
  std::cout << "\nint repeated [8, 2, 5, 2, 9, 1, 5] (< 5): ";
  printVector(filterLess(i_rep, 5));

  std::vector<double> d_empty;
  std::vector<double> d_one = {1.5};
  std::vector<double> d_rep = {3.5, 1.2, 2.5, 1.2, 4.0};
  std::cout << "\ndouble empty (< 2.5): ";
  printVector(filterLess(d_empty, 2.5));
  std::cout << "\ndouble one [1.5] (< 2.5): ";
  printVector(filterLess(d_one, 2.5));
  std::cout << "\ndouble repeated [3.5, 1.2, 2.5, 1.2, 4.0] (< 2.5): ";
  printVector(filterLess(d_rep, 2.5));

  std::vector<std::string> s_empty;
  std::vector<std::string> s_one = {"lamp"};
  std::vector<std::string> s_rep = {"heater", "ac", "lamp", "ac", "fan"};
  std::cout << "\nstring empty (< lamp): ";
  printVector(filterLess(s_empty, std::string("lamp")));
  std::cout << "\nstring one [lamp] (< lamp): ";
  printVector(filterLess(s_one, std::string("lamp")));
  std::cout << "\nstring repeated [heater, ac, lamp, ac, fan] (< lamp): ";
  printVector(filterLess(s_rep, std::string("lamp")));
  std::cout << "\n";
}

void Lab6Tasks::runTask4() {
  std::cout << "Task 4.9\n";

  Catalog<int> c_int;
  std::cout << "int empty: " << (c_int.empty() ? "true" : "false")
            << ", size: " << c_int.size() << "\n";
  try {
    c_int.erase(0);
  } catch (const std::out_of_range& e) {
    std::cout << "Exception: " << e.what() << "\n";
  }
  c_int.add(10);
  c_int.add(20);
  c_int.add(10);
  c_int.add(30);
  c_int.add(40);
  c_int.print();
  std::cout << "find(10) = " << c_int.find(10)
            << ", find(99) = " << c_int.find(99) << "\n";
  c_int.erase(1);
  c_int.print();
  try {
    c_int.erase(10);
  } catch (const std::out_of_range& e) {
    std::cout << "Exception: " << e.what() << "\n";
  }

  Catalog<std::string> c_str;
  c_str.add("Heater");
  c_str.add("Lamp");
  c_str.add("AC");
  c_str.add("Lamp");
  c_str.add("Fan");
  c_str.print();
  std::cout << "find(Lamp) = " << c_str.find("Lamp")
            << ", find(None) = " << c_str.find("None") << "\n";
  c_str.erase(0);
  c_str.print();

  Catalog<Record> c_rec;
  c_rec.add({1, "First"});
  c_rec.add({2, "Second"});
  c_rec.add({1, "DuplicateId"});
  c_rec.add({3, "Third"});
  c_rec.add({4, "Fourth"});
  c_rec.print();
  std::cout << "find({1, Any}) = " << c_rec.find({1, "Any"})
            << ", find({5, Missing}) = " << c_rec.find({5, "Missing"})
            << "\n";
  c_rec.erase(2);
  c_rec.print();
  try {
    c_rec.erase(5);
  } catch (const std::out_of_range& e) {
    std::cout << "Exception: " << e.what() << "\n";
  }
}
