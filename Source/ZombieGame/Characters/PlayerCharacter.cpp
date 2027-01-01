#include "PlayerCharacter.h"

#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"

APlayerCharacter::APlayerCharacter()
{
    BodyPreview = CreateDefaultSubobject<UStaticMeshComponent>(
        TEXT("BodyPreview"));

    BodyPreview->SetupAttachment(GetRootComponent());

    BodyPreview->SetCollisionEnabled(
        ECollisionEnabled::NoCollision);

    BodyPreview->SetRelativeScale3D(
        FVector(0.6f, 0.6f, 1.76f));

    GetCharacterMovement()->MaxWalkSpeed = 600.0f;

    UE_LOG(
        LogTemp,
        Display,
        TEXT("[Constructor] %s | IsCDO = %s"),
        *GetName(),
        HasAnyFlags(RF_ClassDefaultObject)
            ? TEXT("True")
            : TEXT("False"));
}

void APlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    UE_LOG(
        LogTemp,
        Display,
        TEXT("[BeginPlay] %s | Controller = %s"),
        *GetName(),
        *GetNameSafe(GetController())
    );

    UE_LOG(
        LogTemp,
        Display,
        TEXT("[BeginPlay] Location = %s"),
        *GetActorLocation().ToString()
    );
}

void APlayerCharacter::PostInitializeComponents()
{
    Super::PostInitializeComponents();

    UE_LOG(
        LogTemp,
        Display,
        TEXT("[PostInitializeComponents] %s"),
        *GetName());
}

void APlayerCharacter::EndPlay(
    const EEndPlayReason::Type EndPlayReason)
{
    UE_LOG(
        LogTemp,
        Display,
        TEXT("[EndPlay] %s | Reason = %d"),
        *GetName(),
        static_cast<int32>(EndPlayReason)
    );

    Super::EndPlay(EndPlayReason);
}