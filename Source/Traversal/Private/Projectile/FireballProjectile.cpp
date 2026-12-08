// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile/FireballProjectile.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "AbilitySystemInterface.h"
#include "BaseEnemy.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/PointLightComponent.h"
#include "StatusEffectComponent.h"
#include "AbilitySystemComponent.h"
#include "AtackGameplayTags.h"
#include "GameplayEffect.h"

// Sets default values
AFireballProjectile::AFireballProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisisonComponent"));
	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileComponent"));

	SetRootComponent(CollisionComponent);
	CollisionComponent->InitSphereRadius(12.0f);
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionComponent->SetCollisionObjectType(ECC_WorldDynamic);
	CollisionComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionComponent->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	CollisionComponent->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
	CollisionComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);


	ProjectileMovementComponent->UpdatedComponent = CollisionComponent;
	ProjectileMovementComponent->ProjectileGravityScale = 0.0f;
	ProjectileMovementComponent->bShouldBounce = false;
	CollisionComponent->OnComponentHit.AddDynamic(this, &AFireballProjectile::OnProjectileHit);

	FireballVFX = CreateDefaultSubobject<UNiagaraComponent>(TEXT("FireballVFX"));
	FireballVFX->SetupAttachment(RootComponent);
	FireballVFX->SetRelativeScale3D(Scale);
	if (FireballSystem)
	{
		FireballVFX->SetAsset(FireballSystem);
		FireballVFX->Activate(true);
	}
	FireballLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("FireballLight"));
	FireballLight->SetupAttachment(RootComponent);
	FireballLight->SetLightColor(Color);
	FireballLight->SetIntensity(Intensity);
	FireballLight->SetAttenuationRadius(Radius);

}

// Called when the game starts or when spawned
void AFireballProjectile::BeginPlay()
{
	Super::BeginPlay();
	FireballLight = FindComponentByClass<UPointLightComponent>();
}

void AFireballProjectile::OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit) {
	if (bHasHit) {
		return;
	}
	bHasHit = true;

	if (OtherActor == GetOwner() || (OtherActor && OtherActor->IsA(AFireballProjectile::StaticClass()))){
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("[FireballProjectile] Hit: %s"), *GetNameSafe(OtherActor));

	if (ImpactVFX){
		FVector ImpactLoc = GetActorLocation();
		if (!Hit.ImpactPoint.IsNearlyZero()){
			ImpactLoc = FVector(Hit.ImpactPoint);
		}
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), ImpactVFX, ImpactLoc, FRotator::ZeroRotator, FVector(1.f), true, true);
		UE_LOG(LogTemp, Error, TEXT("Spawn HitEffect"));
	}

	if (!OtherActor){
		FinishProjectile();
		return;
	}

	IAbilitySystemInterface* SourceASI = Cast<IAbilitySystemInterface>(GetOwner());
	IAbilitySystemInterface* TargetASI = Cast<IAbilitySystemInterface>(OtherActor);

	if (TargetASI && SourceASI) {

		ABaseEnemy* TargetEnemy = Cast<ABaseEnemy>(OtherActor);
			if (!TargetEnemy || TargetEnemy->IsDead()) {
				FinishProjectile();
				return;
			}

		UAbilitySystemComponent* TargetASC = TargetASI->GetAbilitySystemComponent();
		UAbilitySystemComponent* SourceASC = SourceASI->GetAbilitySystemComponent();

		if (UStatusEffectComponent* StatusComponent = TargetEnemy->FindComponentByClass<UStatusEffectComponent>()) {
			StatusComponent->SetBurnSourceASC(SourceASC);
		}

		if (TargetASC && SourceASC) {
			// ********************************************************************Damage
			if (DamageEffect) {

				FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
				EffectContext.AddSourceObject(this);
				FGameplayEffectSpecHandle SpecHandleEff = SourceASC->MakeOutgoingSpec(DamageEffect, 1.0f, EffectContext);
				UE_LOG(LogTemp, Warning, TEXT("[Fireball] Source FireDamageBonus BEFORE SPEC2: %f"), SourceASC->GetNumericAttribute(UCombatAttributeSet::GetFireDamageBonusAttribute()));
				if (SpecHandleEff.IsValid()) {
					SpecHandleEff.Data->SetSetByCallerMagnitude(TAG_Data_Damage, Damage);
					SpecHandleEff.Data->AddDynamicAssetTag(TAG_Damage_Fire);

					const FActiveGameplayEffectHandle AppliedEffect = TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandleEff.Data.Get());
					UE_LOG(LogTemp, Warning, TEXT("[FireballProjectile] Damage on %s"), *GetNameSafe(OtherActor));
				}
				else {
					UE_LOG(LogTemp, Error, TEXT("[FireballProjectile] Failed to create GameplayEffectSpec"));
				}
			}
			else {
				UE_LOG(LogTemp, Error, TEXT("[FireballProjectile] DamageEffect not found"));
			}
			// **********************************************************************Burn
			if (BurnbuildupEffect) {
				FGameplayEffectContextHandle BuildupContext = SourceASC->MakeEffectContext();
				BuildupContext.AddSourceObject(this);
				FGameplayEffectSpecHandle BuildupSpec = SourceASC->MakeOutgoingSpec(BurnbuildupEffect,1.0f,BuildupContext);
				if (BuildupSpec.IsValid())
				{
					TargetASC->ApplyGameplayEffectSpecToSelf(*BuildupSpec.Data.Get());

					UE_LOG(LogTemp,Warning,TEXT("[FireballProjectile] Burn buildup applied"));
				}
			}
			else {
				UE_LOG(LogTemp, Error, TEXT("[FireballProjectile] BurnbuildupEffect not found"));
			}
			// *********************************************************************BurnDacay
			if (BurnBuildupDecayEffect) {
				UE_LOG(LogTemp, Warning, TEXT("[FireballProjectile] Decay Effect class exists"));
				FGameplayEffectContextHandle DelayContext = SourceASC->MakeEffectContext();
				DelayContext.AddSourceObject(this);
				FGameplayEffectSpecHandle DelaySpec = SourceASC->MakeOutgoingSpec(BurnBuildupDecayEffect, 1.0f, DelayContext);
				if (DelaySpec.IsValid()) {
					TargetASC->ApplyGameplayEffectSpecToSelf(*DelaySpec.Data.Get());
					UE_LOG(LogTemp, Warning, TEXT("[FireballProjectile] Burn buildup decay applied"));
				}
			}
			else {
				UE_LOG(LogTemp, Error, TEXT("[FireballProjectile] BurnBuildupDecayEffect is NULL"));
			}
		}
		else {
			UE_LOG(LogTemp, Error, TEXT("[FireballProjectile] TatrgetASC or SorceASC not found"));
		}
	}
	else {
		UE_LOG(LogTemp, Error, TEXT("[FireballProjectile] Tatrget or Source does not implement AbilityInterface"));
	}
	FinishProjectile();
}

void AFireballProjectile::InitializeProjectile(float InDamage, float InSpeed, float InLIfetime, TSubclassOf<UGameplayEffect> InDamageEffect, TSubclassOf<UGameplayEffect> InBurnbuildupEffect, TSubclassOf<UGameplayEffect> InBuildupDecayEffect) {
	Damage = InDamage;
	DamageEffect = InDamageEffect;
	BurnbuildupEffect = InBurnbuildupEffect;
	BurnBuildupDecayEffect = InBuildupDecayEffect;

	//UE_LOG(LogTemp, Warning, TEXT("[Fireball] Source FireDamageBonus BEFORE SPEC1: %f"), SourceASC->GetNumericAttribute(UCombatAttributeSet::GetFireDamageBonusAttribute()));
	
	ProjectileMovementComponent->InitialSpeed = InSpeed;
	ProjectileMovementComponent->MaxSpeed = InSpeed;
	ProjectileMovementComponent->Velocity = GetActorForwardVector() * InSpeed;
	SetLifeSpan(InLIfetime);
}

void AFireballProjectile::FinishProjectile(){
	SetActorEnableCollision(false);
	if (ProjectileMovementComponent){
		ProjectileMovementComponent->StopMovementImmediately();
	}

	if (CollisionComponent) {
		CollisionComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	
	if (FireballVFX){
		FireballVFX->Deactivate(); 
	}
	if (FireballLight) {
		LightStartIntensity = FireballLight->Intensity;
		LightFadeElapsed = 0.f;
		bLightFading = true;
		SetActorTickEnabled(true);
	}
	SetLifeSpan(VFXLingerTime); 
}


void AFireballProjectile::Tick(float DeltaTime){
	Super::Tick(DeltaTime);
	if (!bLightFading || !FireballLight) {
		return;
	}
	LightFadeElapsed = LightFadeElapsed + DeltaTime;
	const float Alpha = FMath::Clamp(LightFadeElapsed / LightFadeTime, 0.f, 1.f);
	FireballLight->SetIntensity(LightStartIntensity * FMath::Square(1.f - Alpha));
	if (Alpha >= 1.f) {
		FireballLight->SetVisibility(false);
		bLightFading = false;
		SetActorTickEnabled(false);
	}
}