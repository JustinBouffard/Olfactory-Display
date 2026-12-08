#include "ScentZone.h"
#include "ScentSubsystem.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "Engine/GameInstance.h"

AScentZone::AScentZone()
{
	Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
	SetRootComponent(Box);
	Box->SetBoxExtent(FVector(500.f, 500.f, 200.f));
	Box->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
}

void AScentZone::BeginPlay()
{
	Super::BeginPlay();
	Box->OnComponentBeginOverlap.AddDynamic(this, &AScentZone::HandleBegin);
	Box->OnComponentEndOverlap.AddDynamic(this, &AScentZone::HandleEnd);
	Box->UpdateOverlaps();
}

void AScentZone::RegisterPlayerPawnIfOverlapping(APawn* Pawn)
{
	if (!Pawn || !Pawn->IsPlayerControlled() || !Box->IsOverlappingActor(Pawn))
	{
		return;
	}

	const TWeakObjectPtr<APawn> WeakPawn(Pawn);
	if (PlayerPawnsInside.Contains(WeakPawn))
	{
		return;
	}

	PlayerPawnsInside.Add(WeakPawn);
	if (UScentSubsystem* Subsystem = GetGameInstance()->GetSubsystem<UScentSubsystem>())
	{
		Subsystem->EnterZone(this);
	}
}

void AScentZone::HandleBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 BodyIndex, bool bFromSweep, const FHitResult& Hit)
{
	APawn* Pawn = Cast<APawn>(OtherActor);
	if (!Pawn)
	{
		return;
	}

	RegisterPlayerPawnIfOverlapping(Pawn);
}

void AScentZone::HandleEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, 
	int32 BodyIndex)
{
	APawn* Pawn = Cast<APawn>(OtherActor);
	if (!Pawn || Box->IsOverlappingActor(Pawn))
	{
		return;
	}

	const TWeakObjectPtr<APawn> WeakPawn(Pawn);
	if (PlayerPawnsInside.Remove(WeakPawn) > 0)
	{
		if (UScentSubsystem* Subsystem = GetGameInstance()->GetSubsystem<UScentSubsystem>())
		{
			Subsystem->ExitZone(this);
		}
	}
}