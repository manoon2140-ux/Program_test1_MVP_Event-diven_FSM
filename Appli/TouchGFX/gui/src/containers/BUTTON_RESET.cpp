#include <gui/containers/BUTTON_RESET.hpp>
#include <gui/screen1_screen/Screen1View.hpp>

BUTTON_RESET::BUTTON_RESET() : view(0)
{

}

void BUTTON_RESET::initialize()
{
    BUTTON_RESETBase::initialize();
}

void BUTTON_RESET::SetView(Screen1View* v){
	view = v;
}

void BUTTON_RESET::Button_Reset()
{
    if(view)
        view->ButtonReset();
}
