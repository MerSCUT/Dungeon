// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/DungeonCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Dungeon.h"
#include "Blueprint/UserWidget.h"
#include "Core/BaseEnemyCharacter.h"

ADungeonCharacter::ADungeonCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)

	bIsAiming = false;
	
	DefaultArmLength = 400.0f;
	AimArmLength = 150.0f;     // 瞄准时拉近距离

	DefaultSocketOffset = FVector(0.0f, 50.0f, 50.0f);
	AimSocketOffset = FVector(0.0f, 70.0f, 50.0f);  // 瞄准时向右上方偏移，形成越肩视角
}

void ADungeonCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ADungeonCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ADungeonCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ADungeonCharacter::Look);

		// Aiming
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &ADungeonCharacter::StartAiming);
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &ADungeonCharacter::StopAiming);

		// Shooting
		EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Triggered, this, &ADungeonCharacter::Shoot);

	}
	else
	{
		UE_LOG(LogDungeon, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void ADungeonCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void ADungeonCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void ADungeonCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void ADungeonCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ADungeonCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void ADungeonCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}

void ADungeonCharacter::StartAiming() {


	bIsAiming = true;
	// 可同时降低移动速度
	GetCharacterMovement()->MaxWalkSpeed = 250.0f;

	// 显示准星
	if (CrosshairWidgetInstance) {
		CrosshairWidgetInstance->SetVisibility(ESlateVisibility::HitTestInvisible);
	}

	// 禁用角色朝向移动方向
	GetCharacterMovement()->bOrientRotationToMovement = false;
	// 启用角色 Yaw 轴强制跟随控制器 (摄像机/准星) 旋转
	bUseControllerRotationYaw = true;
}

void ADungeonCharacter::StopAiming() {
	bIsAiming = false;
	GetCharacterMovement()->MaxWalkSpeed = 500.0f;

	// 恢复角色朝向移动方向
	GetCharacterMovement()->bOrientRotationToMovement = true;

	// 禁用角色 Yaw 轴跟随控制器旋转
	bUseControllerRotationYaw = false;

	// 隐藏准星
	if (CrosshairWidgetInstance)
	{
		CrosshairWidgetInstance->SetVisibility(ESlateVisibility::Hidden);
	}
}

void ADungeonCharacter::Shoot() {
	if (!bIsAiming) return;

	UCameraComponent* pCamera = FindComponentByClass<UCameraComponent>();
	if (!pCamera) return;

	// 1. 计算射线起点与终点
	FVector TraceStart = pCamera->GetComponentLocation();
	FVector TraceEnd = TraceStart + (pCamera->GetForwardVector() * WeaponRange);

	// 2. 配置射线检测参数
	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this); // 忽略角色自身，防止射中自己
	QueryParams.bTraceComplex = true;  // 使用复杂碰撞以获得更精确的命中位置

	// 3. 执行射线检测 (这里使用 Visibility 通道，确保敌人的 Mesh 或胶囊体响应该通道)
	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		TraceStart,
		TraceEnd,
		ECC_Visibility,
		QueryParams
	);

	// 4. 结果处理与命中提示
	FVector EndPoint = TraceEnd; // 默认终点为射线最远端

	if (bHit && HitResult.GetActor())
	{
		EndPoint = HitResult.ImpactPoint;

		// 尝试转换为 Enemy 类，判断是否击中敌人
		ABaseEnemyCharacter* HitEnemy = Cast<ABaseEnemyCharacter>(HitResult.GetActor());
		if (HitEnemy)
		{
			// 命中提示 1: 打印日志
			UE_LOG(LogTemp, Warning, TEXT("Hit Enemy: %s"), *HitEnemy->GetName());

			// 命中提示 2: 在命中位置绘制一个红色的调试球体
			DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 10.f, 12, FColor::Red, false, 2.0f);
		}
		else
		{
			// 击中了环境或其他物体 (绘制蓝色球体)
			DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 10.f, 12, FColor::Blue, false, 2.0f);
		}
	}

	// 绘制射线轨迹 (绿色表示整体轨迹)
	DrawDebugLine(GetWorld(), TraceStart, EndPoint, FColor::Green, false, 2.0f, 0, 1.0f);
}

void ADungeonCharacter::BeginPlay() {
	Super::BeginPlay();

	// 确保我们在蓝图中配置了准星类
	if (CrosshairWidgetClass)
	{
		// 实例化 Widget
		CrosshairWidgetInstance = CreateWidget<UUserWidget>(GetWorld(), CrosshairWidgetClass);

		if (CrosshairWidgetInstance)
		{
			// 添加到屏幕，但初始状态设为隐藏
			CrosshairWidgetInstance->AddToViewport();
			CrosshairWidgetInstance->SetVisibility(ESlateVisibility::Hidden);
		}
	}
	else {
		UE_LOG(LogDungeon, Error, TEXT("CrosshairWidgetClass is null !"));
	}
}

void ADungeonCharacter::Tick(float DeltaTime) {
	Super::Tick(DeltaTime);

	float TargetLength = bIsAiming ? AimArmLength : DefaultArmLength;
	FVector TargetOffset = bIsAiming ? AimSocketOffset : DefaultSocketOffset;

	// Set CameraBoom.ArmLength (10.0f) 是平滑过渡的速度, 可根据手感调节
	GetCameraBoom()->TargetArmLength = FMath::FInterpTo(GetCameraBoom()->TargetArmLength, TargetLength, DeltaTime, 10.0f);
	GetCameraBoom()->SocketOffset = FMath::VInterpTo(GetCameraBoom()->SocketOffset, TargetOffset, DeltaTime, 10.0f);

}