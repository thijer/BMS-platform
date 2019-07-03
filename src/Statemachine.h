#ifndef STATEMACHINE_H
#define STATEMACHINE_H


// enumeration with all the states the BMS can be in in the Finite State Machine implementation
enum SystemState
{
    Start = 0,
    Idle,
    Error,
    ToCharge,
    Charge,
    ToIdle,
    ToREC,
    REC
};

void StateTransitions(SystemState* CurrentState)
{
    switch(*CurrentState)
    {
        case Idle:
        // check state transition conditions here
        
        break;
        case Error:
        // check state transition conditions here
        
        break;
        case ToCharge:
        // check state transition conditions here
        
        break;
        case Charge:
        // check state transition conditions here
        
        break;
        case ToIdle:
        // check state transition conditions here
        
        break;
        case ToREC:
        // check state transition conditions here
        
        break;
        case REC:
        // check state transition conditions here
        
        break;
    }
}

#endif