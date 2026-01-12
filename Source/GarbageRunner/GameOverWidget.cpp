// Fill out your copyright notice in the Description page of Project Settings.

#include "GameOverWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UGameOverWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// Bind button click event
	if (RestartButton)
	{
		RestartButton->OnClicked.AddDynamic(this, &UGameOverWidget::OnRestartClicked);
	}
}

void UGameOverWidget::SetupGameOver(int32 FinalScore, float FinalDistance, int32 FinalCoins)
{
	if (FinalScoreText)
	{
		FinalScoreText->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), FinalScore)));
	}

	if (FinalDistanceText)
	{
		FinalDistanceText->SetText(FText::FromString(FString::Printf(TEXT("Jarak: %.0f m"), FinalDistance)));
	}

	if (FinalCoinsText)
	{
		FinalCoinsText->SetText(FText::FromString(FString::Printf(TEXT("Sampah: %d"), FinalCoins)));
	}
}

void UGameOverWidget::OnRestartClicked()
{
	// Reload the current level
	UGameplayStatics::OpenLevel(GetWorld(), FName(*GetWorld()->GetName()));
}
