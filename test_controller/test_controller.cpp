#include "test_controller.h"

#define IDLE_STATE_TIMEOUT_MS 10000
#define RUNNING_STATE_TIMEOUT_MS 30000

MotorController::MotorController():
        FStateMachine(motor_controller_states::MOTOR_CONTROLLER_MAX_STATE, motor_controller_states::MOTOR_CONTROLLER_IDLE, "MOTOR_CONTROLLER_FSM")
{

}

fsm_error_t MotorController::init(){

    fsm_error_t err = FStateMachine::init();

    subscribe_signal(motor_controller_signals::MOTOR_SPEED_SIGNAL);

    return err;
}

fsm_error_t MotorController::run(){

    return FStateMachine::run();
}

STATE_DEFINE(MotorController, Idle, FSMEvent){

    switch(ev->sig){
        case FSM_ENTRY_SIGNAL:
            break;

        case FSM_EXIT_SIGNAL:
            break;

        case MOTOR_SPEED_SIGNAL:
            printf("Speed signal received \n");

        case FSM_RUN_SIGNAL:
            if(GetStateElapsedTime().time_since_epoch().count() > IDLE_STATE_TIMEOUT_MS){
                FSM_TRANS(motor_controller_states::MOTOR_CONTROLLER_START);
                return;
            }

            break;
    };
}

STATE_DEFINE(MotorController, Start, FSMEvent){

    switch(ev->sig){
        case FSM_ENTRY_SIGNAL:
            break;

        case FSM_EXIT_SIGNAL:
            break;
            
        case FSM_RUN_SIGNAL:
            FSM_TRANS(motor_controller_states::MOTOR_CONTROLLER_RUNNING);
            break;
    };
}

STATE_DEFINE(MotorController, Running, FSMEvent){

    switch(ev->sig){
        case FSM_ENTRY_SIGNAL:
            break;

        case FSM_EXIT_SIGNAL:
            break;
            
        case FSM_RUN_SIGNAL:

            if(GetStateElapsedTime().time_since_epoch().count() > RUNNING_STATE_TIMEOUT_MS){    
                FSM_TRANS(motor_controller_states::MOTOR_CONTROLLER_STOP);
                return;
            }   
            break;
    };
}

STATE_DEFINE(MotorController, Stop, FSMEvent){

    switch(ev->sig){
        case FSM_ENTRY_SIGNAL:
            break;

        case FSM_EXIT_SIGNAL:
            break;
            
        case FSM_RUN_SIGNAL:
            FSM_TRANS(motor_controller_states::MOTOR_CONTROLLER_IDLE);
            break;
    };
}


MotorController* MotorController::get_instance(){

    static MotorController motor_controller_instance;

    return &motor_controller_instance;
}

MotorController::~MotorController(){
    
    unsubscribe_signal(motor_controller_signals::MOTOR_SPEED_SIGNAL);
}