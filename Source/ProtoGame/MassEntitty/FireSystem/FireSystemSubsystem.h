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
#include "MassCommands.h"
#include "MassCommandBuffer.h"

#include "FireSystemFragments.h"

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

    //Spawn fire system entity
    //void SpawnEntity(FTransformFragment&& Transform, float Velocity, FBallisticVisualFragment&& BallisticVisual,
    //    FBallisticParametersFragment_ConstShared&& SharedBallisticData, FBallisticVisualFragment_ConstShared&& SharedVisual) const;


    //Spawn any entity really from supplied fragments
    //void SpawnEntityUniversal(TConstArrayView<FInstancedStruct> FragmentsView,
    //    const FMassArchetypeSharedFragmentValues& SharedValues, TArray<TInstancedStruct<FMassTag>> Tags) const;

    //void SpawnEntity_Command(const FTransform& Transform, float Velocity, FInstancedStruct BallisticVisualTest) const;

    //Compile-time template version
    //Defer.PushCommand<FMassCommandBuildEntityWithSharedFragments> inside,
    //probably the best variant out of others here
    template<typename... TOthers>
    void SpawnEntity(const FTransform& Transform, float Velocity, FMassArchetypeSharedFragmentValues SharedValues, TOthers&&... Others) const;

    void SpawnEntity_Builder(const FTransform& Transform, TArray<FInstancedStruct> Fragments, TArray<FInstancedStruct> SharedFragments, TArray<FInstancedStruct> ConstSharedFragments, TArray<FInstancedStruct> Tags);

    FMassEntityManager* GetEntityManager() const { return CachedEntityManager; };

protected:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    //Note that it's hardcoded path to asset
    //The fields are mandatory aswell, but currently it's not checked until Write
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Niagara")
    TObjectPtr<UNiagaraDataChannel> ProjectileNDC = nullptr;

private:
    FMassEntityManager* CachedEntityManager;

};


template<typename ...TOthers>
inline void UFireSystemSubsystem::SpawnEntity(const FTransform& Transform, float Velocity, FMassArchetypeSharedFragmentValues SharedValues, TOthers&& ...Others) const
{
    const FMassEntityHandle Entity = CachedEntityManager->ReserveEntity();

    CachedEntityManager->Defer().template PushCommand<FMassCommandBuildEntityWithSharedFragments>(Entity, MoveTemp(SharedValues), FTransformFragment(Transform), 
        FBallisticVelocityFragment(Transform.GetRotation().GetForwardVector() * Velocity),
        Forward<TOthers>(Others)... );

}
