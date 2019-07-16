#include "Handler.h"

Handler::Handler()
{
	
}

Handler::~Handler()
{
	
}

void Handler::Add(Entity& Component)
{
    Components.push_back(&Component);
}

void Handler::Add(Entity& Component, uint8_t level)
{
    if(level == 0) Level1.push_back(&Component);
    else if(level == 1) Level2.push_back(&Component);
    else if(level == 2) Level3.push_back(&Component); 
}

void Handler::Init()
{
    uint16_t elements = uint16_t(Components.size());
    for(uint16_t iter = 0; iter < elements; iter++)
    {
        Components.at(iter)->Init();
    }
}

void Handler::Maintain()
{
    uint16_t elements = uint16_t(Components.size());
    for(uint16_t iter = 0; iter < elements; iter++)
    {
        Components.at(iter)->Maintain();
    }
}

void Handler::Update()
{
    uint16_t elements = uint16_t(Components.size());
    for(uint16_t iter = 0; iter < elements; iter++)
    {
        Components.at(iter)->Update();
    }
}

void Handler::Errors()
{
    uint16_t elements = uint16_t(Components.size());
    for(uint16_t iter = 0; iter < elements; iter++)
    {
        BMS_ERROR error = Components.at(iter)->GetError();
        if(error != ERR_NO_BMS_ERROR)
        {
            // Error has occured
        }

    }
}

void Handler::Errors(Print& errout)
{
    uint16_t elements = uint16_t(Components.size());
    for(uint16_t iter = 0; iter < elements; iter++)
    {
        BMS_ERROR error = Components.at(iter)->GetError();
        if(error != ERR_NO_BMS_ERROR)
        {
            const char PROGMEM ErrorString[] = "Error occurred: ";
            errout.print(ErrorString);
            errout.println(error);
        }
    }
}

void Handler::Set()
{
    uint16_t elements = uint16_t(Components.size());
    for(uint16_t iter = 0; iter < elements; iter++)
    {
        Components.at(iter)->SetValue();
    }
}

void Handler::Get()
{
    uint16_t elements = uint16_t(Components.size());
    for(uint16_t iter = 0; iter < elements; iter++)
    {
        Components.at(iter)->GetValue();
    }
}