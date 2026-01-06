#ifndef _TEST_CONTROLLER_H
#define _TEST_CONTROLLER_H

#include "fsm.h"


typedef enum motor_controller_states{
    MOTOR_CONTROLLER_IDLE,
    MOTOR_CONTROLLER_START,
    MOTOR_CONTROLLER_RUNNING,
    MOTOR_CONTROLLER_STOP,
    MOTOR_CONTROLLER_MAX_STATE
}motor_controller_states_t;


enum  motor_controller_signals : unsigned int {
    MOTOR_START_SIGNAL = FSM_USER_SIGNAL,
    MOTOR_STOP_SIGNAL,
    MOTOR_SPEED_SIGNAL
};

class MotorController : public FStateMachine {

    private:
        /* Timer for tracking state duration */
        unsigned long long state_timer = 0;

        /* Maximum number of states of the State Machine */
        unsigned int ST_MAX_STATES = MOTOR_CONTROLLER_MAX_STATE;

        STATE_DECLARE(MotorController, Idle, FSMEvent)
        STATE_DECLARE(MotorController, Start, FSMEvent)
        STATE_DECLARE(MotorController, Running, FSMEvent)
        STATE_DECLARE(MotorController, Stop, FSMEvent)

        BEGIN_STATE_MAP
        STATE_MAP_ENTRY(&Idle)
        STATE_MAP_ENTRY(&Start)
        STATE_MAP_ENTRY(&Running)
        STATE_MAP_ENTRY(&Stop)
        END_STATE_MAP

        /**
         * @brief Construct a new Motor Controller object
         * 
         */
        MotorController();


    public:

        /**
         * @brief Initialize State Machine
         * 
         * @return fsm_error_t init return status
         */
        fsm_error_t init();

        /**
         * @brief Run the state machine
         * 
         * @return fsm_error_t  run return status
         */
        fsm_error_t run();

        /**
         * @brief Get the default instance of MotorController
         * 
         * @return MotorController* default instance of motor controller
         */
        static MotorController* get_instance();

        /**
         * @brief Destroy the Motor Controller object
         * 
         */
        ~MotorController();

};


#endif //_TEST_CONTROLLER_H