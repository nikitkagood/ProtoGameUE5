#pragma once

#include "MassEntityTypes.h"
#include "Mass/EntityFragments.h"

#include "FireSystemFragments.generated.h" 

//It's like bool isFiring 
//But instead of loading whole Actor in cache to read the bool,
//processor goes over collection of archetypes and instantly filters out entities
//USTRUCT()
//struct FMEFireTag : public FMassTag
//{
//    GENERATED_BODY()
//};

USTRUCT()
struct FBallisticVelocityFragment : public FMassFragment
{
    GENERATED_BODY()

    FBallisticVelocityFragment() = default;

    FBallisticVelocityFragment(FVector vec) : Velocity(vec)
    {}

    //UPROPERTY()
    FVector Velocity;
};

USTRUCT()
struct FBallisticParametersFragment_ConstShared : public FMassConstSharedFragment
{
    GENERATED_BODY()

    FBallisticParametersFragment_ConstShared() = default;

    FBallisticParametersFragment_ConstShared(float DragCoefficient) : DragCoefficient(DragCoefficient)
    {
    }

    UPROPERTY(EditAnywhere)
    float InitialVelocity = 1000.0f;

    //Unified drag coefficient
    UPROPERTY(EditAnywhere)
    float DragCoefficient = 0.0f;
};


//Per projectile instance
USTRUCT()
struct FBallisticVisualFragment : public FMassFragment
{
    GENERATED_BODY()

    FBallisticVisualFragment() = default;

    FBallisticVisualFragment(bool WriteNDC, bool VisualTracer) : WriteNDC(WriteNDC), VisualTracer(VisualTracer)
    {}

    //Whether to write to NDC at all
    UPROPERTY(EditAnywhere)
    bool WriteNDC = true; 

    //Whether it shows visual spectrum tracer
    UPROPERTY(EditAnywhere)
    bool VisualTracer = true;
};

//Per projectile class
USTRUCT()
struct FBallisticVisualFragment_ConstShared : public FMassConstSharedFragment
{
    GENERATED_BODY()

    FBallisticVisualFragment_ConstShared() = default;

    FBallisticVisualFragment_ConstShared(FLinearColor TracerColor) :TracerColor(TracerColor)
    {
    }

    UPROPERTY(EditAnywhere)
    FLinearColor TracerColor;
};

//instance-only
//USTRUCT(BlueprintType)
//struct FBallisticEntityFragment : public FMassFragment
//{
//    GENERATED_BODY()
//
//    UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
//    FVector Position = FVector::ZeroVector;
//
//    UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
//    FVector Velocity = FVector::ZeroVector;
//};

//shared across instances
//USTRUCT(BlueprintType)
//struct FBallisticSharedFragment : public FMassSharedFragment
//{
//    GENERATED_BODY()
//
//    UPROPERTY(EditAnywhere, BlueprintReadWrite)
//    FVector GravityDirection = FVector(0.f, 0.f, -1.f);
//
//    UPROPERTY(EditAnywhere, BlueprintReadWrite)
//    float GravityMagnitude = 980.f;
//
//    UPROPERTY(EditAnywhere, BlueprintReadOnly)
//    float DragCoefficient = 0;
//};


//TODO: example only
//USTRUCT(BlueprintType)
//struct FFireTriggerFragment : public FMassFragment
//{
//    GENERATED_BODY()
//
//    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
//    bool bIsTriggered = false;
//
//    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
//    float TimeSinceLastShot = 0.f;
//};

//TODO: example only
//USTRUCT(BlueprintType)
//struct FWeaponStatsFragment : public FMassFragment
//{
//    GENERATED_BODY()
//
//    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
//    float FireRate = 0.1f;
//
//    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
//    int32 AmmoCount = 30;
//
//    //UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
//    //float BaseDamage = 25.f; 
//
//    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
//    float MuzzleVelocity = 6000.f;
//};


//TODO: example only
//USTRUCT(BlueprintType)
//struct FWeaponTransformFragment : public FMassFragment
//{
//    GENERATED_BODY()
//
//    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
//    FVector MuzzleLocation = FVector::ZeroVector;
//
//    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
//    FVector FireDirection = FVector::ForwardVector;
//};

