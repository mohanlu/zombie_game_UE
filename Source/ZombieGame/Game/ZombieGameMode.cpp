#include "ZombieGameMode.h"

#include "ZombieGame/Characters/PlayerCharacter.h"
#include "ZombieGame/Controllers/ZombiePlayerController.h"

AZombieGameMode::AZombieGameMode()
{
    DefaultPawnClass =
        APlayerCharacter::StaticClass();

    PlayerControllerClass =
        AZombiePlayerController::StaticClass();
}