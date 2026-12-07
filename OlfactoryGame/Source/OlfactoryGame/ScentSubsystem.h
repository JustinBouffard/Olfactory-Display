#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ScentSubsystem.generated.h"

class AScentZone;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FScentCommandSignature, const FString&, Command);

UCLASS()
class OLFACTORYGAME_API UScentSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	void EnterZone(AScentZone* Zone);
	void ExitZone(AScentZone* Zone);

	UFUNCTION(BlueprintCallable)
	void StopAll();

	UFUNCTION(BlueprintCallable)
	void ResendActive();

	UPROPERTY(BlueprintAssignable)
	FScentCommandSignature OnScentCommand;

private:
	struct FActiveZone
	{
		TWeakObjectPtr<AScentZone> Zone;
		int32 OverlapCount = 0;
	};

	TArray<FActiveZone> ActiveZones;
	int32 ActiveChannel = INDEX_NONE;

	void UpdateActiveScent();
};