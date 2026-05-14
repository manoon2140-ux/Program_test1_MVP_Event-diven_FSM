#ifndef BUTTON_RESET_HPP
#define BUTTON_RESET_HPP

class Screen1View;

#include <gui_generated/containers/BUTTON_RESETBase.hpp>

class BUTTON_RESET : public BUTTON_RESETBase
{
public:
    BUTTON_RESET();
    virtual ~BUTTON_RESET() {}
    virtual void initialize();
    virtual void Button_Reset();
    void SetView(Screen1View* v);
protected:
    Screen1View* view;
};

#endif // BUTTON_RESET_HPP
