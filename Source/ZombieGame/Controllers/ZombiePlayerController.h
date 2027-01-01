#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ZombiePlayerController.generated.h"

UCLASS()
class ZOMBIEGAME_API AZombiePlayerController
    : public APlayerController
{
    GENERATED_BODY()

protected:
    virtual void OnPossess(APawn* InPawn) override;
};