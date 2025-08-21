// Copyright
#ifndef SOURCE_PIVOT_HPP_
#define SOURCE_PIVOT_HPP_

#include <cstdint>
#include <ostream>

class Pivot {
 public:
  Pivot() = default;

  Pivot(uint32_t first, uint32_t second) : _first(first), _second(second) {}

  Pivot(const Pivot &other) = default;

  Pivot(Pivot &&other) = default;
  Pivot &operator=(const Pivot &other) = default;
  Pivot &operator=(Pivot &&other) = default;

  inline bool empty() const { return (back() - front()) == 0; }
  inline uint32_t size() const { return back() - front(); }

  inline uint32_t front() const { return _first; }
  inline uint32_t back() const { return _second; }

  inline void front(uint32_t value) { _first = value; }
  inline void back(uint32_t value) { _second = value; }

  inline bool operator==(const Pivot &other) const {
    return front() == other.front() && back() == other.back();
  }
  inline bool operator<(const Pivot &other) const {
    return front() < other.front();
  }

  inline bool ends_before(const Pivot &other) const {
    return back() <= other.front();
  }
  inline bool begins_after(const Pivot &other) const {
    return front() >= other.back();
  }

  friend std::ostream &operator<<(std::ostream &stream, const Pivot &pivot) {
    stream << "[" << pivot.front() << "," << pivot.back() << "]";
    return stream;
  }

  static inline bool is_sequence(const Pivot &lhs, const Pivot &rhs) {
    return lhs.back() == rhs.front();
  }
  static inline bool lower_bound_comp(const Pivot &lhs, const Pivot &rhs) {
    return lhs.front() < rhs.front();
  }
  static inline bool upper_bound_comp(const Pivot &lhs, const Pivot &rhs) {
    return lhs.back() <= rhs.front();
  }

  inline void append(const Pivot &rhs) {
    // append sequence
    back(rhs.back());
  }

 protected:
  uint32_t _first, _second;
};

struct bined_pivot_t {
 public:

  uint64_t value;
  stde::dynarray<Pivot> *pivots;

  inline stde::dynarray<Pivot> &ptr() const { return *pivots; }

  // Temporal.h -> struct TemporalElement

  bool operator!=(const bined_pivot_t &rhs) const {
    return value != rhs.value;
  }
  bool operator==(const bined_pivot_t &rhs) const {
    return value == rhs.value;
  }
  bool operator<(const uint32_t &rhs) const {    // cambiar uint32_t por temporal_t
    return (uint32_t)(value) < rhs;
  }
  bool operator<(const bined_pivot_t &rhs) const {
    return value < rhs.value;
  }

};


#endif  // SOURCE_PIVOT_HPP_
