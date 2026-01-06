#include <iostream>
#include "test_controller/test_controller.h"
#include "event_dispatcher.h"

int main() {
    MotorController* motor_controller = MotorController::get_instance();

    motor_controller->init();

    FSMEventDispatcher::get_instance()->dispatch(std::make_shared<FSMEvent>(MOTOR_SPEED_SIGNAL));


    while (1) {
        motor_controller->run();
    }
}