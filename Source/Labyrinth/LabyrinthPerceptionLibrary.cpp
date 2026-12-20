// © Skillbox, 2026

#include "LabyrinthPerceptionLibrary.h"

#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"

void ULabyrinthPerceptionLibrary::SetSightRadius(UAIPerceptionComponent* Perception, float Radius)
{
	if (!Perception)
	{
		return;
	}

	UAISenseConfig_Sight* Sight = Perception->GetSenseConfig<UAISenseConfig_Sight>();
	if (!Sight)
	{
		return;
	}

	Sight->SightRadius = Radius;
	Sight->LoseSightRadius = Radius;
	Perception->RequestStimuliListenerUpdate();
}
