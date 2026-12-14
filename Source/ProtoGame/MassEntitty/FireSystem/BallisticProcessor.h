#pragma once

#include "CoreMinimal.h"
#include "FireSystemFragments.h"

#include "MassProcessor.h"
#include "MassCommonTypes.h"
#include "MassExecutionContext.h"
#include "NiagaraDataChannel.h"

#include "BallisticProcessor.generated.h" 


UCLASS(BlueprintType, ClassGroup = MassEntity)
class PROTOGAME_API UBallisticProcessor : public UMassProcessor
{
    GENERATED_BODY()
public:
    UBallisticProcessor();

    //Pretty much this: subsonic (0.8M) - less air drag, transsonic (1.2M) - a lot of drag, supersonic - some added drag still)
    float GetMachMultiplier(float MachNumber);

protected:
    virtual void InitializeInternal(UObject& obj, const TSharedRef<FMassEntityManager>& EntityManager) override;

    virtual void ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager) override;

    virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override;

    void HandleProjectileHit(const FHitResult& HitResult, const FMassEntityHandle& Entity);
    
    FORCEINLINE void ApplyAirDrag(FVector& Velocity, float DragCoefficient, float DeltaTime);

protected:
    //non-normalized
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
    FVector Gravity = {0, 0, -980.0f};

    //cm/s
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
    float NearlyZeroVelocity = 1;

    //Adds general approximate calculations for Mach number
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
    bool UseMachApproximate = true;

    //TODO: Not implemented
    //Must be supplied
    //UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
    //bool UseMachPerProjectile = false;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
    float SubsonicMultiplier = 0.85f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
    float TransonicMultiplier = 1.3f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
    float SupersonicMultiplier = 1.f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
    float SpeedOfSound = 34300.0f;

private:
    FMassEntityQuery BallisticQuery;

    FNDCAccessContextInst* AccessContext;

    float ProcessorDeltaTime = 0;

};

