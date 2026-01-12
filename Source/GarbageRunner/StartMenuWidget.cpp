// Fill out your copyright notice in the Description page of Project Settings.

#include "StartMenuWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "GarbageRunnerGameMode.h"

void UStartMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// Bind button click event
	if (PlayButton)
	{
		PlayButton->OnClicked.AddDynamic(this, &UStartMenuWidget::OnPlayClicked);
	}
}

void UStartMenuWidget::OnPlayClicked()
{
	// Get Game Mode and start the game
	AGarbageRunnerGameMode* GameMode = Cast<AGarbageRunnerGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
	if (GameMode)
	{
		GameMode->StartGame();
	}

	// Remove this widget from viewport
	RemoveFromParent();
}
