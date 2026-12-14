#pragma once

//#include "FireSystemFragments.h"

//#include "CoreMinimal.h"
#include "MassSubsystemBase.h"
#include "Subsystems/SubsystemCollection.h"
//#include "Engine/EngineBaseTypes.h"
//#include "MassProcessor.h"
#include "Mass/EntityFragments.h"
#include "MassMovementFragments.h"
#include "MassEntityManager.h"
#include "MassCommonTypes.h"
//#include "MassExecutionContext.h"

#include "FireSystemSubsystem.generated.h" 

class UNiagaraDataChannel;
class UAmmoBase;


UCLASS(BlueprintType, ClassGroup = FireSystem)
class PROTOGAME_API UFireSystemSubsystem : public UMassSubsystemBase
{
    GENERATED_BODY()

public:
    //UFireSystemSubsystem();

    //FORCEINLINE static const UFireSystemSubsystem* Get() { return Instance; }

    static UFireSystemSubsystem* GetSubsystem(const UWorld& World);

    UNiagaraDataChannel* GetProjectileNDC() const { return ProjectileNDC; };

    //Fire system entity, a bullet, shell etc.
    void SpawnEntity(const FTransform& transform, UAmmoBase* Ammo) const;

    //void SpawnEntityBatched();

protected:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    //Note that it's hardcoded path to asset
    //The fields are mandatory aswell, but currently it's not checked until Write
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Niagara")
    TObjectPtr<UNiagaraDataChannel> ProjectileNDC = nullptr;
private:
    FMassEntityManager* CachedEntityManager;

};

