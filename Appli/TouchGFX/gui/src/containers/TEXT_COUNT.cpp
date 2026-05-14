#include <gui/containers/TEXT_COUNT.hpp>

TEXT_COUNT::TEXT_COUNT()
{

}

void TEXT_COUNT::initialize()
{
    TEXT_COUNTBase::initialize();
}

void TEXT_COUNT::SettextCount(int value){
	touchgfx::Unicode::snprintf(textArea1Buffer, TEXTAREA1_SIZE, "%d", value);
	textArea1.invalidate();
}
