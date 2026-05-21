// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Tile.generated.h"

UENUM(BlueprintType)
enum class ETileType : uint8
{
	LowGround     UMETA(DisplayName = "Low Ground"),
	HighGround    UMETA(DisplayName = "High Ground"),
	Water    UMETA(DisplayName = "Water Pool"),
	Lava	UMETA(DisplayName = "Lava Pool"),
	Obstacle	UMETA(DisplayName = "Obstacle"),
	Mountain	UMETA(DisplayName = "Mountain Barrier")
};

UCLASS()
class DUNGEON_API ATile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATile();

	UFUNCTION(BlueprintImplementableEvent, Category = "Tile")
	void SetupVisuals();			

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tile")
		ETileType TileType;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
