#include "EAMotoAcuatica.h"

AEAMotoAcuatica::AEAMotoAcuatica() {}

void AEAMotoAcuatica::IniciarComportamiento()
{
	Super::IniciarComportamiento();
	UE_LOG(LogTemp, Log, TEXT("AEAMotoAcuatica"));
}
