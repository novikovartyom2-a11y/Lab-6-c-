#ifndef LAB6_TASKS_H_
#define LAB6_TASKS_H_

#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

// Task 1: Наследование
class Appliance {
 public:
  explicit Appliance(const std::string& name);
  virtual ~Appliance() = default;

  const std::string& getName() const;
  void print() const;

 protected:
  void printBaseInfo() const;

 private:
  std::string name_;
};

class Heater : public Appliance {
 public:
  Heater(const std::string& name, double power, double hours);

  double value() const;
  void print() const;

 private:
  double power_;
  double hours_;
};

class Lamp : public Appliance {
 public:
  Lamp(const std::string& name, double power, double hours, int count);

  double value() const;
  void print() const;

 private:
  double power_;
  double hours_;
  int count_;
};

class AirConditioner : public Appliance {
 public:
  AirConditioner(const std::string& name, double power, double hours,
                 double duty_cycle);

  double value() const;
  void print() const;

 private:
  double power_;
  double hours_;
  double duty_cycle_;
};

// Task 2: Абстрактные классы и полиморфизм
class PolyAppliance {
 public:
  explicit PolyAppliance(const std::string& name);
  virtual ~PolyAppliance() = default;

  const std::string& getName() const;
  virtual double value() const = 0;
  virtual void print() const = 0;

 protected:
  void printName() const;

 private:
  std::string name_;
};

class PolyHeater : public PolyAppliance {
 public:
  PolyHeater(const std::string& name, double power, double hours);

  double value() const override;
  void print() const override;

 private:
  double power_;
  double hours_;
};

class PolyLamp : public PolyAppliance {
 public:
  PolyLamp(const std::string& name, double power, double hours, int count);

  double value() const override;
  void print() const override;

 private:
  double power_;
  double hours_;
  int count_;
};

class PolyAirConditioner : public PolyAppliance {
 public:
  PolyAirConditioner(const std::string& name, double power, double hours,
                     double duty_cycle);

  double value() const override;
  void print() const override;

 private:
  double power_;
  double hours_;
  double duty_cycle_;
};

// Task 3: Шаблон функции
template <typename T>
std::vector<T> filterLess(const std::vector<T>& items, const T& threshold) {
  std::vector<T> filtered;
  for (std::size_t i = 0; i < items.size(); i++) {
    if (items[i] < threshold) {
      filtered.push_back(items[i]);
    }
  }
  return filtered;
}

// Task 4: Шаблон класса
struct Record {
  int id;
  std::string name;

  bool operator==(const Record& other) const { return id == other.id; }
  bool operator!=(const Record& other) const { return id != other.id; }
  bool operator<(const Record& other) const { return id < other.id; }
};

inline std::ostream& operator<<(std::ostream& os, const Record& record) {
  os << "{" << record.id << ": " << record.name << "}";
  return os;
}

template <typename T>
class Catalog {
 public:
  Catalog() = default;

  std::size_t size() const { return items_.size(); }
  bool empty() const { return items_.empty(); }
  void add(const T& value) { items_.push_back(value); }

  int find(const T& value) const {
    for (std::size_t i = 0; i < items_.size(); i++) {
      if (items_[i] == value) {
        return static_cast<int>(i);
      }
    }
    return -1;
  }

  void erase(std::size_t index) {
    if (index >= items_.size()) {
      throw std::out_of_range("Index out of range");
    }
    items_.erase(items_.begin() + static_cast<std::ptrdiff_t>(index));
  }

  void print() const {
    std::cout << "[";
    for (std::size_t i = 0; i < items_.size(); i++) {
      if (i > 0) {
        std::cout << ", ";
      }
      std::cout << items_[i];
    }
    std::cout << "]\n";
  }

 private:
  std::vector<T> items_;
};

class Lab6Tasks {
 public:
  static void processAppliances(
      const std::vector<std::unique_ptr<PolyAppliance>>& items);

  static void runTask1();
  static void runTask2();
  static void runTask3();
  static void runTask4();
};

#endif
