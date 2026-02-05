#define MAINFUNCTION_SCHMSERVICE_C
#include "MainFunction_SchMService.h"
#include "Share_Function.h"
//test start: just for TimingEvent test//
FUNC(void, AUTOMATIC) TestTimingEv(){
    PrintText(">>> TestTimingEv\r\n\0") ;
    return;
}
//test end//


//To do:
//SchM_Call_<entity>_<operation>() for Module Main Function to call