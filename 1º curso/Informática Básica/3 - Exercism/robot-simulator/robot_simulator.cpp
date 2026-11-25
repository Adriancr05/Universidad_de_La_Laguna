#include "robot_simulator.h"

namespace robot_simulator {
  void Robot::turn_right() {
    facing_direction_ = (Bearing)((facing_direction_ + 1) % 4);
  }

  void Robot::turn_left() {
    facing_direction_ = (Bearing)((facing_direction_ + 3) % 4);
  }

  void Robot::advance() {
    switch (facing_direction_) {
      case NORTH:
        position_y_++;
        break;
      case EAST:
        position_x_++;
        break;
      case SOUTH:
        position_y_--;
        break;
      case WEST:
        position_x_--;
        break;
    }
  }

  void Robot::execute_sequence(const std::string& sequence) {
    for (const auto& command : sequence) {
      switch (command) {
        case 'R':
          turn_right();
          break;
        case 'L':
          turn_left();
          break;
        case 'A':
          advance();
          break;
      }
    }
  }
}  // namespace robot_simulator
