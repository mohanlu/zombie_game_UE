#include "ZombiePlayerController.h"

#include "GameFramework/Pawn.h"

void AZombiePlayerController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    UE_LOG(
        LogTemp,
        Display,
        TEXT("Controller [%s] now controls Pawn [%s]"),
        *GetName(),
        *GetNameSafe(GetPawn())
    );
}