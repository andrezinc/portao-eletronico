#include <iostream>

#include "alarm.h"

int main()
{
    Gate gate;
	gate.atRemoteStatus->SetValue(true);
	gate.atGateState->SetValue(FECHADO);
	for(int i=30; i>=0; i--){
//		gate.atTimer->SetValue(gate.atTimer->GetValue() - i );	
//		valores impossiveis de funcionamento
		gate.atTimer->SetValue(i);	
		std::cout << i << std::endl;
	}
}
