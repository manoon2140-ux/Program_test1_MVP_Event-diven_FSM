#include <gui/screen1_screen/Screen1View.hpp>

Screen1View::Screen1View()
{

}

void Screen1View::setupScreen()
{
    Screen1ViewBase::setupScreen();
    bUTTON_RESET1.SetView(this);
}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}

void Screen1View::SettextCount(int value){
	tEXT_COUNT1.SettextCount(value);
}

void Screen1View::ButtonReset(){
	presenter->ButtonReset();
}
