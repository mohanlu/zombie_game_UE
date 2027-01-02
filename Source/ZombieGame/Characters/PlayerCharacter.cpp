#include "PlayerCharacter.h"

#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"

#include "Camera/CameraComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"

APlayerCharacter::APlayerCharacter()
{
    BodyPreview = CreateDefaultSubobject<UStaticMeshComponent>(
        TEXT("BodyPreview"));

    BodyPreview->SetupAttachment(GetRootComponent());
    
    //碰撞设置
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

    // 创建第一人称摄像机
    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(
        TEXT("FirstPersonCamera"));

    // 挂载到角色根组件
    FirstPersonCamera->SetupAttachment(GetRootComponent());

    // 设置摄像机眼睛高度
    FirstPersonCamera->SetRelativeLocation(
        FVector(0.0f, 0.0f, 64.0f));

    // 使用控制器的观察方向
    FirstPersonCamera->bUsePawnControlRotation = true;

    // 设置视野
    FirstPersonCamera->SetFieldOfView(90.0f);

    // 角色跟随控制器水平旋转
    bUseControllerRotationYaw = true;

    // 禁止角色身体跟随上下俯仰和翻滚
    bUseControllerRotationPitch = false;
    bUseControllerRotationRoll = false;

    // 禁止根据移动方向自动转身
    GetCharacterMovement()->bOrientRotationToMovement = false;

    // 隐藏当前玩家自己的临时模型
    BodyPreview->SetOwnerNoSee(true);
}

void APlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    UE_LOG(
        LogTemp,
        Display,
        TEXT("[BeginPlay] %s | Controller = %s"),
        *GetName(),
        *GetNameSafe(GetController()));

    UE_LOG(
        LogTemp,
        Display,
        TEXT("[BeginPlay] Location = %s"),
        *GetActorLocation().ToString());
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
        static_cast<int32>(EndPlayReason));

    Super::EndPlay(EndPlayReason);
}

void APlayerCharacter::SetupPlayerInputComponent(
    UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    APlayerController* PC =
        Cast<APlayerController>(GetController());

    if (!PC)
    {
        return;
    }

    UEnhancedInputLocalPlayerSubsystem* Subsystem =
        ULocalPlayer::GetSubsystem<
            UEnhancedInputLocalPlayerSubsystem
        >(PC->GetLocalPlayer());

    UEnhancedInputComponent* EnhancedInput =
        Cast<UEnhancedInputComponent>(PlayerInputComponent);

    if (!Subsystem || !EnhancedInput)
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT("Enhanced Input initialization failed")
        );

        return;
    }

    if (!PlayerMappingContext || !MoveAction || !LookAction)
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT("Input assets are not configured")
        );

        return;
    }

    // 添加输入映射
    Subsystem->AddMappingContext(
        PlayerMappingContext,
        0
    );

    // 绑定移动输入
    EnhancedInput->BindAction(
        MoveAction,
        ETriggerEvent::Triggered,
        this,
        &APlayerCharacter::Move
    );

    // 绑定视角输入
    EnhancedInput->BindAction(
        LookAction,
        ETriggerEvent::Triggered,
        this,
        &APlayerCharacter::Look
    );

    UE_LOG(
        LogTemp,
        Display,
        TEXT("Enhanced Input initialized")
    );
}

void APlayerCharacter::Move(
    const FInputActionValue& Value)
{
    const FVector2D MovementVector =
        Value.Get<FVector2D>();

    AddMovementInput(
        GetActorForwardVector(),
        MovementVector.Y
    );

    AddMovementInput(
        GetActorRightVector(),
        MovementVector.X
    );
}

void APlayerCharacter::Look(
    const FInputActionValue& Value)
{
    const FVector2D LookAxis =
        Value.Get<FVector2D>();

    AddControllerYawInput(LookAxis.X);

    AddControllerPitchInput(LookAxis.Y);
}