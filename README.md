# C++ Event Driven State Machine Framework

In this model, the states are implemented as functions with the State machine being a class that inherits from the `FStateMachine` class. This makes it easy to handle states independently and live to the principle of mutual exclusion. `A state should not care about how you got there, all that matters is that you are in that state and it should perform the actions required when in that state`.

## Creating a State machine

In this framework a state machine is implemented as a class with functions making up the specific states. To create a state machine create a class that inherits from the `FStateMachine` class. In this example we’ll use a `MotorController` which is a state machine class that handles control of a motor.

```jsx
class MotorController : public FStateMachine {

    private:
        MotorController();

    public:
        ~MotorController();

};
```

Let us now add states to our state machine. First, we’ll have to create an `enum` that contains all our expected states. We’ll create 4 states for our motor :

- Idle
- Start
- Running
- Stop

```jsx
typedef enum motor_controller_states{
    MOTOR_CONTROLLER_IDLE,
    MOTOR_CONTROLLER_START,
    MOTOR_CONTROLLER_RUNNING,
    MOTOR_CONTROLLER_STOP,
    MOTOR_CONTROLLER_MAX_STATE
}motor_controller_states_t;
```

We add the `MOTOR_CONTROLLER_MAX_STATE` at the end since it will be used to tell our state machine the number of states implemented.

Now lets add the states into our state machine.

```jsx
class MotorController : public FStateMachine {

    private:
    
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
         * @brief Destroy the Motor Controller object
         * 
         */
        ~MotorController();

};
```

The `STATE_DECLARE` is a macro implemeted in the `fsm.h` file. It helps in the declaration of a state function for your specific state machine. It is advisable to study the file to get a better understanding of have the macro helps automate the state declaration. the `STATE_MAP_ENTRY` helps in creating a state map that will help in creating state guards if needed.

Lastly we need to implement methods to initialize and run our state machine.

```jsx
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

```

The full class now looks as below. We have also added a function to help us get only one instance of the state machine whenever we call it.

```jsx
typedef enum motor_controller_states{
    MOTOR_CONTROLLER_IDLE,
    MOTOR_CONTROLLER_START,
    MOTOR_CONTROLLER_RUNNING,
    MOTOR_CONTROLLER_STOP,
    MOTOR_CONTROLLER_MAX_STATE
}motor_controller_states_t;

class MotorController : public FStateMachine {

    private:
    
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
```

## Implementing states

[TO DO]