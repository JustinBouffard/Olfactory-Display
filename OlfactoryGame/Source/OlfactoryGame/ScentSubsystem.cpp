#include "ScentSubsystem.h"
#include "ScentZone.h"

void UScentSubsystem::EnterZone(AScentZone* Zone)
{
	if (!Zone)
	{
		return;
	}

	for (FActiveZone& ActiveZone : ActiveZones)
	{
		if (ActiveZone.Zone.Get() == Zone)
		{
			ActiveZone.OverlapCount++;
			return;
		}
	}

	FActiveZone& ActiveZone = ActiveZones.AddDefaulted_GetRef();
	ActiveZone.Zone = Zone;
	ActiveZone.OverlapCount = 1;
	UpdateActiveScent();
}

void UScentSubsystem::ExitZone(AScentZone* Zone)
{
	if (!Zone)
	{
		return;
	}

	for (int32 Index = 0; Index < ActiveZones.Num(); Index++)
	{
		FActiveZone& ActiveZone = ActiveZones[Index];
		if (ActiveZone.Zone.Get() == Zone)
		{
			ActiveZone.OverlapCount--;
			if (ActiveZone.OverlapCount <= 0)
			{
				ActiveZones.RemoveAt(Index);
				UpdateActiveScent();
			}
			return;
		}
	}
}

void UScentSubsystem::StopAll()
{
	ActiveZones.Empty();
	UpdateActiveScent();
}

void UScentSubsystem::ResendActive()
{
	if (ActiveChannel != INDEX_NONE)
	{
		OnScentCommand.Broadcast(FString::Printf(TEXT("on:%d\n"), ActiveChannel));
	}
}

void UScentSubsystem::UpdateActiveScent()
{
	for (int32 Index = ActiveZones.Num() - 1; Index >= 0; Index--)
	{
		if (!ActiveZones[Index].Zone.IsValid())
		{
			ActiveZones.RemoveAt(Index);
		}
	}

	const int32 NewChannel = ActiveZones.Num() == 0
		? INDEX_NONE
		: ActiveZones.Last().Zone->ScentChannel;

	if (NewChannel == ActiveChannel)
	{
		return;
	}

	if (ActiveChannel != INDEX_NONE)
	{
		OnScentCommand.Broadcast(FString::Printf(TEXT("off:%d\n"), ActiveChannel));
	}

	ActiveChannel = NewChannel;

	if (ActiveChannel != INDEX_NONE)
	{
		OnScentCommand.Broadcast(FString::Printf(TEXT("on:%d\n"), ActiveChannel));
	}
}
