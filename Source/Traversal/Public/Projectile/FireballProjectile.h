// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "Components/PointLightComponent.h"
#include "FireballProjectile.generated.h"


class USphereComponent;
class UProjectileMovementComponent;
class UGameplayEffect;

UCLASS(BlueprintType)
class TRAVERSAL_API AFireballProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFireballProjectile();
	//void InitializeProjectile(float InDamage, float InSpeed, float InLIfetime);
	void InitializeProjectile(float InDamage, float InSpeed, float InLifetime, TSubclassOf<UGameplayEffect> InDamageEffect, TSubclassOf<UGameplayEffect> BurnbuildupEffect, TSubclassOf<UGameplayEffect> InBuildupDecayEffect);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fireball")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovementComponent;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fireball")
	TObjectPtr <USphereComponent> CollisionComponent;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX")
	TObjectPtr<UNiagaraComponent> FireballVFX;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "VFX")
	TObjectPtr<UNiagaraSystem> FireballSystem;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX")
	TObjectPtr<UPointLightComponent> FireballLight;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX")
	FLinearColor Color = FLinearColor(1.0f, 0.25f, 0.05f);
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX")
	float Intensity = 5000.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX")
	float Radius = 500.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX")
	FVector Scale = FVector(0.5f);
	UPROPERTY(EditDefaultsOnly, Category = "VFX")
	float VFXLingerTime = 4.0f;
	UPROPERTY(EditDefaultsOnly, Category = "VFX")
	float LightFadeTime = 1.0f;

	UPROPERTY(EditDefaultsOnly, Category = "VFX")
	TObjectPtr<UNiagaraSystem> ImpactVFX = nullptr;



	virtual void Tick(float DeltaTime) override;

	

	UFUNCTION()
	void OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);

	void FinishProjectile();


protected:
	float Damage = 0.0f;
	bool bLightFading = false;
	float LightFadeElapsed = 0.f;
	float LightStartIntensity = 0.f;

private:
	TSubclassOf<UGameplayEffect> DamageEffect;
	TSubclassOf<UGameplayEffect> BurnbuildupEffect;
	bool bHasHit = false;

	UPROPERTY()
	TSubclassOf<UGameplayEffect> BurnBuildupDecayEffect;
	
};
