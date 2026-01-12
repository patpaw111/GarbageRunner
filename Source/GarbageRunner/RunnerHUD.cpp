// Fill out your copyright notice in the Description page of Project Settings.

#include "RunnerHUD.h"
#include "Components/TextBlock.h"
#include "RunnerCharacter.h"
#include "Kismet/GameplayStatics.h"

void URunnerHUD::NativeConstruct()
{
	Super::NativeConstruct();

	// Initialize displays
	UpdateCoinDisplay(0);
	UpdateScoreDisplay(0);
	UpdateDistanceDisplay(0.0f);
}

void URunnerHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// Auto-update dari player character
	ARunnerCharacter* Player = Cast<ARunnerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if (Player && !Player->IsDead())
	{
		UpdateAllDisplays(
			Player->GetCoinsCollected(),
			Player->GetScore(),
			Player->GetDistanceTraveled()
		);
	}
}

void URunnerHUD::UpdateCoinDisplay(int32 Coins)
{
	if (CoinText)
	{
		CoinText->SetText(FText::FromString(FString::Printf(TEXT("Sampah: %d"), Coins)));
	}
}

void URunnerHUD::UpdateScoreDisplay(int32 Score)
{
	if (ScoreText)
	{
		ScoreText->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), Score)));
	}
}

void URunnerHUD::UpdateDistanceDisplay(float Distance)
{
	if (DistanceText)
	{
		DistanceText->SetText(FText::FromString(FString::Printf(TEXT("Jarak: %.0f m"), Distance)));
	}
}

void URunnerHUD::UpdateAllDisplays(int32 Coins, int32 Score, float Distance)
{
	UpdateCoinDisplay(Coins);
	UpdateScoreDisplay(Score);
	UpdateDistanceDisplay(Distance);
}
