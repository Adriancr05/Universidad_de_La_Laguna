#if !defined(ROBOT_SIMULATOR_H)
#define ROBOT_SIMULATOR_H

#include <utility>
#include <string>

namespace robot_simulator {
  enum Bearing {
    NORTH,
    EAST,
    SOUTH,
    WEST
  };

  class Robot {
   public:
    Robot() : Robot(std::make_pair(0, 0), Bearing::NORTH) {}
    Robot(std::pair<int, int> position, Bearing facing_direction) :
                                          position_x_(position.first),
                                          position_y_(position.second),
                                          facing_direction_(facing_direction) {}
    std::pair<int, int> get_position() const {
      return std::make_pair(position_x_, position_y_);
    }
    Bearing get_bearing() const { return facing_direction_; }
    void turn_right();
    void turn_left();
    void advance();
    void execute_sequence(const std::string& sequence);
   private:
    int position_x_;
    int position_y_;
    Bearing facing_direction_;
  };
}  // namespace robot_simulator

#endif // ROBOT_SIMULATOR_H