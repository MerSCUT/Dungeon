// Fill out your copyright notice in the Description page of Project Settings.

#pragma once


#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "Tile.h"

#include "GridManager.generated.h"


USTRUCT(BlueprintType)
struct FGridMapData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 GridSizeX = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 GridSizeY = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int32> MapData;
};


UCLASS()
class DUNGEON_API AGridManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGridManager();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	int32 GridSizeX = 15;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	int32 GridSizeY = 15;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	float TileOffset = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	TSubclassOf<ATile> TileClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid|Data")
	FString MapFilePath = TEXT("Dungeon/Environments/Datas/Map_01.json");

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
