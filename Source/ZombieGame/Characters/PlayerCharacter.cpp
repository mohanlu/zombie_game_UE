#include "PlayerCharacter.h"

#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "Camera/CameraComponent.h"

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