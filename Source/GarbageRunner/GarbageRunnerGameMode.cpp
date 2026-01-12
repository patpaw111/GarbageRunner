// Fill out your copyright notice in the Description page of Project Settings.

#include "GarbageRunnerGameMode.h"
#include "RunnerCharacter.h"
#include "RunnerHUD.h"
#include "GameOverWidget.h"
#include "StartMenuWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"

AGarbageRunnerGameMode::AGarbageRunnerGameMode()
{
	// Set default pawn class to our RunnerCharacter
	DefaultPawnClass = ARunnerCharacter::StaticClass();
	
	// Enable tick
	PrimaryActorTick.bCanEverTick = true;
}

void AGarbageRunnerGameMode::BeginPlay()
{
	Super::BeginPlay();

	// Get player character reference
	PlayerCharacter = Cast<ARunnerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

	// Show start menu
	if (bShowStartMenu && StartMenuWidgetClass)
	{
		ShowStartMenu();
	}
	else
	{
		// If no start menu, start game immediately
		StartGame();
	}
}

void AGarbageRunnerGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsGameRunning || bIsGameOver) return;

	// Check if player died
	if (PlayerCharacter && PlayerCharacter->IsDead())
	{
		EndGame();
		return;
	}

	// Update difficulty based on distance
	UpdateDifficulty();
}

void AGarbageRunnerGameMode::StartGame()
{
	bIsGameRunning = true;
	bIsGameOver = false;
	bShowStartMenu = false;

	// Hide start menu
	HideStartMenu();

	// Show HUD
	if (HUDWidgetClass)
	{
		ShowHUD();
	}

	// Get player reference if not set
	if (!PlayerCharacter)
	{
		PlayerCharacter = Cast<ARunnerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	}

	// Enable character to run
	if (PlayerCharacter)
	{
		PlayerCharacter->StartRunning();
	}

	// Enable player input
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (PC)
	{
		PC->SetInputMode(FInputModeGameOnly());
		PC->bShowMouseCursor = false;
	}

	UE_LOG(LogTemp, Log, TEXT("GameMode: Game Started!"));
}

void AGarbageRunnerGameMode::EndGame()
{
	if (bIsGameOver) return;

	bIsGameRunning = false;
	bIsGameOver = true;

	// Get final stats
	int32 FinalScore = GetCurrentScore();
	float FinalDistance = GetDistanceTraveled();
	int32 FinalCoins = GetCoinsCollected();

	UE_LOG(LogTemp, Warning, TEXT("GameMode: GAME OVER!"));
	UE_LOG(LogTemp, Warning, TEXT("Final Score: %d"), FinalScore);
	UE_LOG(LogTemp, Warning, TEXT("Distance: %.2f meters"), FinalDistance);
	UE_LOG(LogTemp, Warning, TEXT("Coins: %d"), FinalCoins);

	// Hide HUD
	HideHUD();

	// Show Game Over Widget
	ShowGameOver();

	// Enable mouse cursor for clicking restart
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (PC)
	{
		PC->SetInputMode(FInputModeUIOnly());
		PC->bShowMouseCursor = true;
	}
}

void AGarbageRunnerGameMode::RestartGame()
{
	// Reload the current level
	UGameplayStatics::OpenLevel(GetWorld(), FName(*GetWorld()->GetName()));
}

int32 AGarbageRunnerGameMode::GetCurrentScore() const
{
	if (PlayerCharacter)
	{
		return PlayerCharacter->GetScore();
	}
	return 0;
}

float AGarbageRunnerGameMode::GetDistanceTraveled() const
{
	if (PlayerCharacter)
	{
		return PlayerCharacter->GetDistanceTraveled();
	}
	return 0.0f;
}

int32 AGarbageRunnerGameMode::GetCoinsCollected() const
{
	if (PlayerCharacter)
	{
		return PlayerCharacter->GetCoinsCollected();
	}
	return 0;
}

void AGarbageRunnerGameMode::UpdateDifficulty()
{
	if (!PlayerCharacter) return;

	// Calculate new speed based on distance
	float Distance = PlayerCharacter->GetDistanceTraveled();
	float SpeedIncrease = (Distance / 1000.0f) * SpeedIncreasePerKm;
	float NewSpeed = FMath::Min(BaseRunSpeed + SpeedIncrease, MaxRunSpeed);

	// TODO: Apply new speed to character
	// This requires adding a SetRunSpeed function to RunnerCharacter
}

// ==================== UI FUNCTIONS ====================

void AGarbageRunnerGameMode::ShowStartMenu()
{
	if (!StartMenuWidgetClass) return;

	// Pause the game while in menu
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (PC)
	{
		PC->SetInputMode(FInputModeUIOnly());
		PC->bShowMouseCursor = true;
	}

	// Create and show widget
	StartMenuWidgetInstance = CreateWidget<UStartMenuWidget>(GetWorld(), StartMenuWidgetClass);
	if (StartMenuWidgetInstance)
	{
		StartMenuWidgetInstance->AddToViewport(100); // High Z-order
	}
}

void AGarbageRunnerGameMode::HideStartMenu()
{
	if (StartMenuWidgetInstance)
	{
		StartMenuWidgetInstance->RemoveFromParent();
		StartMenuWidgetInstance = nullptr;
	}
}

void AGarbageRunnerGameMode::ShowHUD()
{
	if (!HUDWidgetClass) return;

	HUDWidget = CreateWidget<URunnerHUD>(GetWorld(), HUDWidgetClass);
	if (HUDWidget)
	{
		HUDWidget->AddToViewport(0);
	}
}

void AGarbageRunnerGameMode::HideHUD()
{
	if (HUDWidget)
	{
		HUDWidget->RemoveFromParent();
		HUDWidget = nullptr;
	}
}

void AGarbageRunnerGameMode::ShowGameOver()
{
	if (!GameOverWidgetClass) return;

	GameOverWidgetInstance = CreateWidget<UGameOverWidget>(GetWorld(), GameOverWidgetClass);
	if (GameOverWidgetInstance)
	{
		GameOverWidgetInstance->SetupGameOver(
			GetCurrentScore(),
			GetDistanceTraveled(),
			GetCoinsCollected()
		);
		GameOverWidgetInstance->AddToViewport(100);
	}
}

void AGarbageRunnerGameMode::HideGameOver()
{
	if (GameOverWidgetInstance)
	{
		GameOverWidgetInstance->RemoveFromParent();
		GameOverWidgetInstance = nullptr;
	}
}
