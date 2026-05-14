#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>

#include "cmsis_os2.h"
#include "../../../../../../STM32CubeIDE/Appli/Application/User/Event/Inc/GUI_Event.h"


Model::Model() : modelListener(0)
{

}

void Model::tick()
{
	GUI_EVENT_t Event;
	if(myQueue01Handle != NULL && modelListener != 0){
		while(osMessageQueueGet(myQueue01Handle, &Event, 0, 0) == osOK){
			switch (Event.ID) {
				case UPDATE_COUNT:
						modelListener->SettextCount(Event.Data.Count_tigger.Count_data);
					break;
				case RESET_COUNT:
						modelListener->SettextCount(Event.Data.Count_tigger.Count_data);
					break;
				default:
					break;
			}
		}
	}
}

void Model::ButtonReset(){
	GUI_EVENT_RESET_t event_UI;
	if(myQueue02Handle != NULL){
		event_UI = READ_STATE_RESET_UI;
		if(osMessageQueuePut(myQueue02Handle, &event_UI, 0, 0) != osOK){
			GUI_EVENT_RESET_t droppedEvent;

			(void)osMessageQueueGet(myQueue02Handle, &droppedEvent, 0, 0);
			(void)osMessageQueuePut(myQueue02Handle, &event_UI, 0, 0);
		}
	}
}
