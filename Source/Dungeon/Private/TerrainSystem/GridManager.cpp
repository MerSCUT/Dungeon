// Fill out your copyright notice in the Description page of Project Settings.


#include "TerrainSystem/GridManager.h"
#include "Json.h"
#include "JsonUtilities.h"
#include "JsonObjectConverter.h"

// Sets default values
AGridManager::AGridManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void AGridManager::BeginPlay()
{
    Super::BeginPlay();

    if (!TileClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("TileClass is null! 请在 BP_GridManager 中指定 TileClass!"));
        return;
    }

    FString FullFilePath = FPaths::Combine(FPaths::ProjectContentDir(), MapFilePath);
    FString JsonString;

    if (!FFileHelper::LoadFileToString(JsonString, *FullFilePath))
    {
        UE_LOG(LogTemp, Error, TEXT("Can't load map json file. Path : %s"), *FullFilePath);
        return;
    }

    // --- 直接使用 UStruct 接收 JSON 数据 ---
    FGridMapData ParsedData;

    // FJsonObjectConverter 会自动匹配 JSON 字符串中的 Key 和 FGridMapData 中的变量名
    bool bSuccess = FJsonObjectConverter::JsonObjectStringToUStruct(JsonString, &ParsedData, 0, 0);

    if (bSuccess)
    {
        // 验证数据长度
        if (ParsedData.MapData.Num() != (ParsedData.GridSizeX * ParsedData.GridSizeY))
        {
            UE_LOG(LogTemp, Error, TEXT("JSON data error: MapData length doesn't match to GridSizeX * GridSizeY !"));
            UE_LOG(LogTemp, Error, TEXT("MapData.Num = %d while GridSizeX*GridSizeY = %d"), ParsedData.MapData.Num(), ParsedData.GridSizeX * ParsedData.GridSizeY);

            return;
        }

        FVector StartLocation = GetActorLocation();

        for (int x = 0; x < ParsedData.GridSizeX; x++)
        {
            for (int y = 0; y < ParsedData.GridSizeY; y++)
            {
                int32 Index = x * ParsedData.GridSizeY + y;
                int32 CurrentTileType = ParsedData.MapData[Index];

                FVector SpawnPosition = StartLocation + FVector(x * TileOffset, y * TileOffset, 0.0f);
                FRotator SpawnRotation = FRotator::ZeroRotator;

                float scaleFactor = TileOffset/100.f;
                FVector SpawnScale = FVector(scaleFactor, scaleFactor, 1.f);


                FTransform SpawnTransform(SpawnRotation, SpawnPosition, SpawnScale);

                // 延迟生成 (SpawnActorDeferred)
                ATile* SpawnedTile = GetWorld()->SpawnActorDeferred<ATile>(TileClass, SpawnTransform);

                if (SpawnedTile)
                {
                    SpawnedTile->TileType = static_cast<ETileType>(CurrentTileType);

                    SpawnedTile->FinishSpawning(SpawnTransform);

                    SpawnedTile->SetupVisuals();
                }
            }
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("JSON 转换为 UStruct 失败！请检查 JSON 格式是否正确，或者字段名是否与结构体一致。"));
    }
}
// Called every frame
void AGridManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

