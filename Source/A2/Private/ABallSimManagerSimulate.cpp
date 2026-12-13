// @reconstructed
// NOTE: ABallSimManager frame simulation, split from ABallSimManager.cpp:
// NOTE:   SimulateFrame 0x14547f7a0, contact solver 0x145475160, sphere-vs-box conservative-advancement sweep 0x14545f100,
// NOTE:   GetInputForFrame 0x145466880 (+ extrapolation 0x1454636b0 / hand extrapolation 0x145462820, head-space conversion
// NOTE:   0x14548b760 / 0x14548c4c0), DecompressQuat 0x145477840 (dequantizer 0x1454d1c60).
// NOTE: Contact collision shapes (FCollisionShape boxes, ECollisionShape::Box): hand 0x1495ca0f0 (10.5, 0.1, 6), head 0x1495ca100 (8, 8, 8),
// NOTE:   body 0x1495ca110 (11, 19, 12).
#include "ABallSimManager.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SphereComponent.h"
#include "UGrabbableComponent.h"
#include "Curves/CurveFloat.h"
#include "Engine/World.h"
#include "UA2BallEntity.h"
#include "UA2PhysicsSync.h"
#include "UBallSimReplayManager.h"
#include "UPropMovementComponent.h"
#include "ATicketManager.h"
#include "AModuleSlot.h"
#include "ULoadedGameMode.h"
#include "UOfflineBallSimSubsystem.h"
#include "EngineUtils.h"

namespace A2BallSim
{
	static constexpr double FixedStep = 0.011112;
	static constexpr double FramesPerSecond = 89.99280057595392;
	static constexpr float QuatRange = 0.707f; // dword 0x1495cb530

	// shipping 0x145477840 (dequantizer 0x1454d1c60: q / 1024 * (max - min) + min)
	FQuat DecompressQuat(uint32 Packed)
	{
		const auto Dequantize = [](uint32 Value) -> float
		{
			return ((float)Value * 0.0009765625f) * (QuatRange - -QuatRange) + -QuatRange;
		};
		const int32 Largest = (int32)(Packed >> 30) & 3;
		const float A = Dequantize((Packed >> 20) & 1023);
		const float B = Dequantize((Packed >> 10) & 1023);
		const float C = Dequantize(Packed & 1023);
		const float D = FMath::Sqrt(1.0f - (B * B + A * A + C * C));
		FQuat Result;
		switch (Largest)
		{
		case 0: Result = FQuat(D, A, B, C); break;
		case 1: Result = FQuat(A, D, B, C); break;
		case 2: Result = FQuat(A, B, D, C); break;
		default: Result = FQuat(A, B, C, D); break;
		}
		const double SizeSquared = Result.SizeSquared();
		if (SizeSquared >= 1e-8)
		{
			Result *= 1.0 / FMath::Sqrt(SizeSquared);
		}
		else
		{
			Result = FQuat::Identity;
		}
		return Result;
	}

	FCollisionShape GetContactShape(EBallSimContactType ContactType)
	{
		if (ContactType == HEAD)
		{
			return FCollisionShape::MakeBox(FVector3f(8.f, 8.f, 8.f));     // 0x1495ca100
		}
		if (ContactType == BODY)
		{
			return FCollisionShape::MakeBox(FVector3f(11.f, 19.f, 12.f));  // 0x1495ca110
		}
		return FCollisionShape::MakeBox(FVector3f(10.5f, 0.1f, 6.f));      // 0x1495ca0f0
	}

	/**
	 * shipping 0x14545f100: conservative advancement of a sphere (Radius, BallStart -> BallEnd) against an oriented box moving from BoxStart to
	 * BoxEnd. Returns true when they touch (sphere centre within Radius of the box, or the remaining gap under 1 unit); outputs the closest box
	 * point, the sphere centre, the fraction and the box transform at that moment.
	 */
	bool SweepSphereVsBox(double Radius, const FVector& BallStart, const FVector& BallEnd, const FCollisionShape& Shape, const FTransform& BoxStart,
		const FTransform& BoxEnd, FVector& OutClosestPoint, FVector& OutBallCenter, double& OutFraction, FTransform& OutBoxTransform)
	{
		const FVector Extent = Shape.GetExtent();
		const double BoundingRadius = Extent.Size();
		const FVector RelativeMotion = (BallEnd - BallStart) - (BoxEnd.GetTranslation() - BoxStart.GetTranslation());

		// Largest point speed caused by the box's rotation over the step (shipping uses tan(angle) * radius).
		const FQuat DeltaRotation = (BoxEnd.GetRotation() * BoxStart.GetRotation().Inverse()).GetNormalized();
		double Angle = FMath::Acos(FMath::Clamp(DeltaRotation.W, -1.0, 1.0));
		Angle = Angle + Angle;
		if (Angle > 4.71238911151886)
		{
			Angle = 6.283185482025146 - Angle;
		}
		const double MaxRotationalSpeed = FMath::Abs(FMath::Tan(Angle) * BoundingRadius);

		FTransform BoxTransform = BoxStart;
		FVector BallPosition = BallStart;
		double Fraction = 0.0;
		bool bHit = false;
		for (int32 Iteration = 0; Fraction < 0.9999999900000001 && Iteration < 100; )
		{
			const FVector Local = BoxTransform.InverseTransformPosition(BallPosition);
			const FVector Clamped(FMath::Clamp(Local.X, -Extent.X, Extent.X), FMath::Clamp(Local.Y, -Extent.Y, Extent.Y), FMath::Clamp(Local.Z, -Extent.Z, Extent.Z));
			const FVector ToBox = Clamped - Local;
			const FVector ToBoxDirection = ToBox.GetSafeNormal();
			OutClosestPoint = BoxTransform.TransformPosition(Clamped);
			if (ToBox.SizeSquared() < Radius * Radius)
			{
				bHit = true;
				break;
			}
			const FVector Gap = Local + ToBoxDirection * Radius - Clamped;
			const double GapLength = Gap.Size();
			const FVector LocalMotion = BoxTransform.InverseTransformVector(RelativeMotion);
			double Step = GapLength / (MaxRotationalSpeed - (LocalMotion | Gap.GetSafeNormal()));
			if (Step < 0.0)
			{
				Step = 1.0;
			}
			if (GapLength < 1.0)
			{
				bHit = true;
				break;
			}
			Fraction = FMath::Min(Step + Fraction, 1.0);
			BoxTransform.SetTranslation((BoxEnd.GetTranslation() - BoxStart.GetTranslation()) * Fraction + BoxStart.GetTranslation());
			BoxTransform.SetRotation(FQuat::Slerp(BoxStart.GetRotation(), BoxEnd.GetRotation(), Fraction).GetNormalized()); // Quat_Slerp
			BallPosition = (BallEnd - BallStart) * Fraction + BallStart;
			++Iteration;
			if (GapLength <= 1.0)
			{
				break;
			}
		}
		OutFraction = Fraction;
		OutBoxTransform = BoxTransform;
		OutBallCenter = BallPosition;
		return bHit;
	}

	FTransform ContactTransform(const FBallSimContactState& Contact)
	{
		return FTransform(DecompressQuat(Contact.Rotation.CompressedValue), Contact.Position, FVector::OneVector);
	}
}

/**
 * shipping 0x145475160. One player contact (hand / head / body box) against one ball for one frame: sweeps the ball against the contact box,
 * computes the paddle velocity (restitution curve, control/paddle handling), moves the ball out, spins it, applies or queues the new velocity
 * and the player pushback, then updates the contact's colliding state, collision sounds and resting haptics.
 */
void ABallSimManager::SolveContact(FBallSimContactState& Contact, FBallSimOfflineContactState& Offline, const FBallSimContactState& PreviousContact,
	const FVector& PlayerVelocity, float DeltaTime, UPropMovementComponent* Prop, UPrimitiveComponent* Ball, ADiscEntity* Disc, double SimTime,
	FVector& OutPlayerPush, FVector& OutPlayerPushback, FVector& OutRelativeVelocity, FVector& OutBallVelocity, bool bCombineVelocity, bool bPushback,
	float PushbackPercentage, bool bControlHandling, bool bPaddleHandling)
{
	OutPlayerPush = FVector::ZeroVector;
	OutPlayerPushback = FVector::ZeroVector;
	OutRelativeVelocity = FVector::ZeroVector;
	OutBallVelocity = FVector::ZeroVector;

	const FCollisionShape Shape = A2BallSim::GetContactShape(Offline.ContactType);
	const USceneComponent* BallRoot = Prop->GetOwner()->GetRootComponent();
	const FVector BallPosition = BallRoot != nullptr ? BallRoot->GetComponentLocation() : FVector::ZeroVector;
	const float Radius = Ball->GetCollisionShape().GetSphereRadius(); // vtable +0x858

	bool bCollided = false;
	double PushDistance = 0.0;
	double MovedDistance = 0.0;

	FVector ClosestPoint = FVector::ZeroVector;
	FVector BallCenter = FVector::ZeroVector;
	double Fraction = 0.0;
	FTransform HitBoxTransform = FTransform::Identity;
	const FTransform CurrentBox = A2BallSim::ContactTransform(Contact);
	const FTransform PreviousBox = A2BallSim::ContactTransform(PreviousContact);
	const FQuat ContactRotation = CurrentBox.GetRotation();

	if (A2BallSim::SweepSphereVsBox(Radius, Prop->PreviousUpdatedLocation, BallPosition, Shape, PreviousBox, CurrentBox, ClosestPoint, BallCenter, Fraction, HitBoxTransform))
	{
		Prop->bSimulationEnabled = true; // +0x252 |= 4
		Prop->bShouldUpdate = true;      // +0x122
		const FVector FromContact = (BallPosition - Contact.Position).GetSafeNormal();
		const FVector BallVelocity = Prop->Velocity; // 0x1453eb6d0
		const FVector HandVelocity = Contact.Velocity - PlayerVelocity + Contact.ParentHMDVelocity;
		const FVector HandVelocityWithPawn = HandVelocity + Contact.PawnVelocity;
		const FVector InstantVelocity = Contact.InstantVelocity;
		if (!Contact.Colliding)
		{
			Offline.CollisionStartTime = SimTime - 1e-8;
		}
		const double HandSpeed = HandVelocity.Size();
		const float Restitution = GPropHitHandSpeedRestitutionCurve->GetFloatValue((float)(HandSpeed * 0.01)); // 0x1438654b0, m/s
		const double HandSpeedWithPawn = HandVelocityWithPawn.Size();
		const double SharedSpeed = FMath::Min(HandSpeedWithPawn, HandSpeed);
		FVector PaddleVelocity = HandVelocityWithPawn.GetSafeNormal() * (HandSpeedWithPawn - SharedSpeed + SharedSpeed * Restitution);
		if ((PaddleVelocity | FromContact) < 0.0)
		{
			PaddleVelocity = HandVelocityWithPawn;
		}

		FVector Normal = (ClosestPoint - BallCenter).GetSafeNormal();
		if (bPaddleHandling)
		{
			// The box face whose axis is most aligned with the contact normal: the contact box's local frame at the hit, signed toward the hit.
			const FQuat BoxRotation = HitBoxTransform.GetRotation();
			const FVector LocalNormal = BoxRotation.Inverse().RotateVector(-Normal);
			FVector FaceNormal;
			const double AbsX = FMath::Abs(LocalNormal.X);
			const double AbsY = FMath::Abs(LocalNormal.Y);
			const double AbsZ = FMath::Abs(LocalNormal.Z);
			if (AbsX > AbsY && AbsX > AbsZ)
			{
				FaceNormal = BoxRotation.GetAxisX() * FMath::Sign(LocalNormal.X);
			}
			else if (AbsY > AbsZ)
			{
				FaceNormal = BoxRotation.GetAxisY() * FMath::Sign(LocalNormal.Y);
			}
			else
			{
				FaceNormal = BoxRotation.GetAxisZ() * FMath::Sign(LocalNormal.Z);
			}
			Normal = -FaceNormal;
		}

		const FVector Relative = PaddleVelocity - BallVelocity;
		const double NormalSpeed = Normal | Relative;
		const FVector NormalPart = Normal * NormalSpeed;
		const FVector Tangent = Relative - NormalPart;
		const double TangentSpeed = Tangent.Size();
		const double FrictionScale = FMath::Max(FMath::Min(-(NormalSpeed / TangentSpeed), 1.0), 0.4000000059604645);
		FVector Friction = Tangent * FrictionScale * 0.5;

		FVector NewVelocity = BallVelocity;
		bool bUseBallVelocity = false;
		if (bControlHandling)
		{
			if (NormalSpeed > 0.0)
			{
				bUseBallVelocity = true;
			}
			else
			{
				const float HalfNormal = (float)(FMath::Abs(NormalSpeed) * 0.5);
				if (HalfNormal > TangentSpeed)
				{
					Friction = Tangent;
				}
				else if (HalfNormal > (Tangent * FrictionScale).Size() * 0.5)
				{
					Friction = Tangent.GetSafeNormal() * HalfNormal;
				}
			}
		}
		if (!bUseBallVelocity && NormalSpeed < 0.0)
		{
			NewVelocity = Friction + NormalPart + BallVelocity;
		}
		const double NewSpeed = NewVelocity.Size();
		const FVector NewDirection = NewSpeed <= 1e-8 ? FVector::ZeroVector : NewVelocity * (1.0 / NewSpeed);
		const FVector ClampedVelocity = NewDirection * FMath::Clamp(NewSpeed, 0.0, 1800.0);

		// Move the ball to where it would be after the rest of the step, out of the contact box.
		const FVector Move = ClampedVelocity * ((1.0 - Fraction) * DeltaTime) + BallCenter - BallPosition;
		FMTDResult Penetration;
		Penetration.Direction = FVector::ZeroVector;
		Penetration.Distance = 0.f;
		Ball->ComputePenetration(Penetration, Shape, Contact.Position - Move, ContactRotation); // vtable +0x9F8
		Penetration.Direction *= -1.0;
		const FVector Delta = Penetration.Direction * Penetration.Distance + Move;
		FHitResult MoveHit(1.f);
		Prop->BallSimSafeMove(MoveHit, Delta, true); // 0x145403fc0
		const FVector MovedPosition = BallRoot != nullptr ? BallRoot->GetComponentLocation() : FVector::ZeroVector;
		MovedDistance = (BallPosition - MovedPosition).Size();

		FVector HitImpactNormal = MoveHit.ImpactNormal;
		if (MoveHit.Time < 1.0f)
		{
			FVector ImpactNormal = MoveHit.ImpactNormal;
			if ((MoveHit.Normal | ImpactNormal) < 0.0)
			{
				ImpactNormal *= -1.0;
			}
			const FVector AwayFromContact = -(BallCenter - ClosestPoint).GetSafeNormal();
			const FVector SlideDirection = (AwayFromContact - ImpactNormal * (AwayFromContact | ImpactNormal)).GetSafeNormal();
			if (!Contact.Colliding)
			{
				Contact.bPushingPlayerBack = false;
			}
			if (Contact.bPushingPlayerBack)
			{
				const FVector Push = Penetration.Direction * Penetration.Distance * (1.0f - MoveHit.Time);
				OutPlayerPush -= Push;
				PushDistance = Push.Size();
				HitImpactNormal = MoveHit.ImpactNormal;
			}
			else
			{
				// The ball is pinned against the world: sweep the contact along the slide direction and push the player back instead.
				const double SweepLength = Shape.GetExtent().Size() + Radius + 10.0;
				FHitResult SweepHit(1.f);
				Ball->SweepComponent(SweepHit, Contact.Position, Contact.Position + SlideDirection * SweepLength, ContactRotation, Shape, false); // vtable +0x9C0
				const FVector PlayerPush = -(SlideDirection * SweepLength) * (1.0f - SweepHit.Time);
				if (PlayerPush.Size() > 1e-8)
				{
					FHitResult PushHit(1.f);
					Prop->BallSimSafeMove(PushHit, PlayerPush, true);
					if (PushHit.Time < 1.0f)
					{
						OutPlayerPush -= PlayerPush * (1.0f - PushHit.Time);
					}
				}
			}
		}

		// Spin from the contact's tangential velocity at the contact point.
		const FVector ContactArm = -FromContact * Radius;
		const FVector ArmDirection = ContactArm.GetSafeNormal();
		const FVector RelativeInstant = InstantVelocity - BallVelocity;
		const FVector TangentialInstant = RelativeInstant - ArmDirection * (ArmDirection | RelativeInstant);
		const double TangentialSpeed = TangentialInstant.Size();
		bool bSpinFromSlide = Contact.Colliding;
		if (!bSpinFromSlide && MoveHit.Time != 1.0f)
		{
			FVector ImpactNormal = HitImpactNormal;
			if ((MoveHit.Normal | ImpactNormal) < 0.0)
			{
				ImpactNormal *= -1.0;
			}
			if ((ImpactNormal | ClampedVelocity) <= 0.0)
			{
				bSpinFromSlide = true;
			}
		}
		const FVector SpinAxis = FVector::CrossProduct(ContactArm, TangentialInstant).GetSafeNormal();
		const double SpinScale = 1.0f - PushbackPercentage;
		if (bSpinFromSlide)
		{
			if (MoveHit.Time >= 1.0f)
			{
				const double SpinDelta = (TangentialSpeed / Radius - (SpinAxis | Prop->AngularVelocity)) * 0.5249999999999999;
				Prop->AngularVelocity += SpinAxis * SpinDelta * SpinScale;
			}
		}
		else
		{
			const double TargetSpin = TangentialSpeed / Radius;
			const FVector TargetAngular = SpinAxis * TargetSpin * SpinScale;
			if (TargetAngular.Size() <= Prop->AngularVelocity.Size())
			{
				const double SpinDelta = (TargetSpin - (Prop->AngularVelocity | SpinAxis)) * 0.5249999999999999;
				Prop->AngularVelocity += SpinAxis * SpinDelta * SpinScale;
			}
			else
			{
				Prop->AngularVelocity = TargetAngular;
			}
		}
		++Prop->hits; // +0x138

		FVector RelativeOut = ClampedVelocity - BallVelocity;
		FVector FinalVelocity = ClampedVelocity;
		if (bPushback && RelativeOut.Size() > 0.0)
		{
			OutPlayerPushback = -(RelativeOut * PushbackPercentage);
			RelativeOut *= (1.0f - PushbackPercentage);
			FinalVelocity = BallVelocity + RelativeOut;
		}
		OutRelativeVelocity = RelativeOut;
		if (Prop->AngularVelocity.SizeSquared() > 157.9136792061263) // (4 pi)^2
		{
			Prop->AngularVelocity = Prop->AngularVelocity.GetSafeNormal() * 12.56637096405029;
		}
		Prop->MaxAngularSpeed = 28.274334f; // 0x1453f5340 with dword 0x14a56e2c4 (9 pi)
		if (bCombineVelocity)
		{
			Prop->AddQueuedVelocity(FinalVelocity); // 0x1453f57e0
		}
		else
		{
			Prop->SetVelocityInWorldSpace(FinalVelocity); // vtable +0x5B0
		}
		OutBallVelocity = FinalVelocity;

		if (Disc != nullptr && !Contact.Colliding)
		{
			const float Volume = FMath::Clamp((float)RelativeOut.Size() / (100.0f * 9.6000004f), 0.0f, 1.0f) * 0.95999998f + 0.04f; // dword 0x1495df4ec = 100
			if (Volume > 0.0f && (float)(SimTime - Offline.LastPropCollisionSoundTime) > 0.25f)
			{
				Disc->PlayHandHitSound(Volume); // 0x1453759c0
				Offline.LastPropCollisionSoundTime = SimTime;
				Offline.LastPropCollisionVolume = Volume;
			}
		}
		if (!Contact.Colliding && Offline.CollisionStartTime - Offline.CollisionEndTime > 0.5)
		{
			const float Haptics = FMath::Clamp((float)RelativeOut.Size() * 0.25f, 0.0f, 1.0f) * 0.39999998f + 0.60000002f;
			if (Haptics > Offline.LastPropImpactHaptics)
			{
				Offline.LastPropImpactHaptics = Haptics;
				Offline.LastPropImpactHapticsTime = SimTime;
			}
		}
		bCollided = true;
	}

	float RestingHaptics = 0.0f;
	if (!Contact.Colliding || bCollided)
	{
		Contact.Colliding = bCollided;
		if (bCollided)
		{
			RestingHaptics = FMath::Clamp((float)((PushDistance + MovedDistance) / DeltaTime) * 0.16666667f, 0.0f, 1.0f) * 0.40000001f;
		}
	}
	else
	{
		Offline.CollisionEndTime = SimTime;
		Contact.Colliding = false;
	}
	Offline.RestingContactHapticHistory[Offline.CurrentRestingHapticIndex++] = RestingHaptics;
	if (Offline.CurrentRestingHapticIndex >= Offline.RestingContactHapticMaxSize)
	{
		Offline.CurrentRestingHapticIndex = 0;
	}
	float HistorySum = 0.0f;
	for (int32 Index = 0; Index < Offline.RestingContactHapticMaxSize; ++Index)
	{
		HistorySum += Offline.RestingContactHapticHistory[Index];
	}
	if (Offline.IsLocalPlayer)
	{
		if (AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
		{
			AVRPlayerController* Controller = LocalPawn->vrController; // +0x1C30
			const bool bRightHand = Offline.Hand != EControllerHand::Left;
			const TSharedPtr<FActiveHapticFeedbackEffect>& ActiveEffect = bRightHand ? Controller->ActiveHapticEffect_Right : Controller->ActiveHapticEffect_Left; // +0x468 / +0x458
			const double Amplitude = FMath::Max((double)(HistorySum / (float)Offline.RestingContactHapticMaxSize), Offline.LastPropImpactHaptics);
			if (!ActiveEffect.IsValid() && Amplitude > 0.0000000099999999)
			{
				if ((uint8)Offline.Hand >= 2)
				{
					Controller->SetHapticsByValue(0.5f, (float)Amplitude, EControllerHand::Left); // 0x143d36950
					Controller->SetHapticsByValue(0.5f, (float)Amplitude, EControllerHand::Right);
				}
				else
				{
					Controller->SetHapticsByValue(0.5f, (float)Amplitude, Offline.Hand);
				}
			}
			if (SimTime - Offline.LastPropImpactHapticsTime > 0.050000001)
			{
				Offline.LastPropImpactHaptics *= 0.699999988079071;
				if (Offline.LastPropImpactHaptics < 0.05000000074505806)
				{
					Offline.LastPropImpactHaptics = 0.0;
				}
			}
		}
	}
	if (Disc != nullptr && Contact.Colliding)
	{
		Disc->RollbackPreviousPlayerHit = Disc->RollbackRecentPlayerHit; // +0x31C <- +0x318
		Disc->RollbackRecentPlayerHit = Offline.PlayerIndex;
		Disc->networkedReleasePosition = Disc->GetRootComponent() != nullptr ? Disc->GetRootComponent()->GetComponentLocation() : FVector::ZeroVector; // +0x2E0
	}
}

namespace A2BallSim
{
	// shipping 0x14548b760: a contact input expressed in the head contact's space (position, rotation and both velocities).
	FBallSimContactInput ToHeadSpace(const FBallSimContactInput& Input, const FBallSimContactInput& Head)
	{
		const FQuat HeadRotation = DecompressQuat(Head.Rotation.CompressedValue);
		FBallSimContactInput Result;
		Result.Position = HeadRotation.UnrotateVector(Input.Position - Head.Position);
		Result.Rotation.CompressedValue = ABallSimManager::CompressQuat(HeadRotation.Inverse() * DecompressQuat(Input.Rotation.CompressedValue));
		Result.Velocity = HeadRotation.UnrotateVector(Input.Velocity);
		Result.InstantVelocity = HeadRotation.UnrotateVector(Input.InstantVelocity);
		return Result;
	}

	// shipping 0x14548c4c0: back from head space.
	FBallSimContactInput FromHeadSpace(const FBallSimContactInput& Local, const FBallSimContactInput& Head)
	{
		const FQuat HeadRotation = DecompressQuat(Head.Rotation.CompressedValue);
		FBallSimContactInput Result;
		Result.Position = HeadRotation.RotateVector(Local.Position) + Head.Position;
		Result.Rotation.CompressedValue = ABallSimManager::CompressQuat(HeadRotation * DecompressQuat(Local.Rotation.CompressedValue));
		Result.Velocity = HeadRotation.RotateVector(Local.Velocity);
		Result.InstantVelocity = HeadRotation.RotateVector(Local.InstantVelocity);
		return Result;
	}

	/**
	 * shipping 0x145462820: extrapolates one hand Steps frames ahead in head space: linear and angular velocity are estimated from the last two
	 * inputs (Gap frames apart), integrated with 0.95 damping per frame, and the hand is kept within its arm length of the shoulder
	 * (25 to the side and 25 down from the head).
	 */
	void ExtrapolateHand(FBallSimContactInput& Hand, const FBallSimContactInput& PreviousHand, const FBallSimContactInput& Head,
		const FBallSimContactInput& PreviousHead, int32 Gap, bool bLeftHand, int32 Steps)
	{
		FBallSimContactInput Local = ToHeadSpace(Hand, Head);
		const FBallSimContactInput PreviousLocal = ToHeadSpace(PreviousHand, PreviousHead);
		FVector LinearEstimate = FVector::ZeroVector;
		FVector AngularEstimate = FVector::ZeroVector;
		if (Gap > 0)
		{
			const double Scale = FramesPerSecond / (double)Gap;
			LinearEstimate = (Local.Position - PreviousLocal.Position) * Scale;
			const FQuat Delta = (DecompressQuat(Local.Rotation.CompressedValue) * DecompressQuat(PreviousLocal.Rotation.CompressedValue).Inverse()).GetNormalized();
			double Angle = FMath::Acos(FMath::Clamp(Delta.W, -1.0, 1.0));
			Angle = Angle + Angle;
			FVector Axis = FVector(Delta.X, Delta.Y, Delta.Z).GetSafeNormal();
			if (Angle > 4.712389)
			{
				Axis *= -1.0;
				Angle = 6.2831855 - Angle;
			}
			AngularEstimate = Axis * (Angle * Scale);
		}
		const double Side = bLeftHand ? 1.0 : -1.0; // 2 * bLeft - 1
		const FVector Shoulder = FVector(0.0, -1.0, 0.0) * 25.0 * Side + FVector(0.0, 0.0, -1.0) * 25.0; // Left / Down vectors 0x1494bc388 / 0x1494bc328
		const double ArmLength = (Local.Position - Shoulder).Size();
		FVector Position = Local.Position;
		FVector Velocity = Local.Velocity;
		FVector InstantVelocity = Local.InstantVelocity;
		uint32 Rotation = Local.Rotation.CompressedValue;
		for (int32 Step = 0; Step < Steps; ++Step)
		{
			Velocity += LinearEstimate * FixedStep;
			InstantVelocity += LinearEstimate * FixedStep;
			Position += Velocity * FixedStep;
			const FQuat Spin = FQuat(AngularEstimate.X * FixedStep * 0.5, AngularEstimate.Y * FixedStep * 0.5, AngularEstimate.Z * FixedStep * 0.5, 0.0).Exp(); // Quat_Exp
			Rotation = ABallSimManager::CompressQuat(Spin * DecompressQuat(Rotation));
			Velocity *= 0.949999988079071;
			InstantVelocity *= 0.949999988079071;
			LinearEstimate *= 0.949999988079071;
			AngularEstimate *= 0.949999988079071;
		}
		FVector FromShoulder = Position - Shoulder;
		if (FromShoulder.Size() > ArmLength)
		{
			FromShoulder = FromShoulder.GetSafeNormal() * ArmLength;
		}
		Local.Position = Shoulder + FromShoulder;
		Local.Velocity = Velocity;
		Local.InstantVelocity = InstantVelocity;
		Local.Rotation.CompressedValue = Rotation;
		Hand = FromHeadSpace(Local, Head);
	}

	// shipping 0x1454636b0
	void ExtrapolateInput(FBallSimPlayerInputs& Input, int32 FramesAhead, const FBallSimPlayerInputs& Previous, int32 Gap)
	{
		const int32 Steps = FMath::Min(FramesAhead, 15);
		ExtrapolateHand(Input.LeftHand, Previous.LeftHand, Input.Head, Previous.Head, Gap, true, Steps);
		ExtrapolateHand(Input.RightHand, Previous.RightHand, Input.Head, Previous.Head, Gap, false, Steps);
		for (int32 Step = 0; Step < Steps; ++Step)
		{
			const FVector HeadMove = Input.Head.Velocity * FixedStep; // xmmword 0x14856e2d0
			Input.Head.Position += HeadMove;
			Input.LeftHand.Position += HeadMove;
			Input.RightHand.Position += HeadMove;
			Input.Head.Velocity *= 0.9800000190734863; // xmmword 0x14856e2e0
			Input.Head.InstantVelocity *= 0.9800000190734863;
		}
	}

	FBallSimPlayerInputs DefaultInput()
	{
		FBallSimPlayerInputs Input;
		Input.CommandFrame = -1;
		const uint32 Identity = ABallSimManager::CompressQuat(FQuat::Identity);
		Input.LeftHand.Rotation.CompressedValue = Identity;
		Input.RightHand.Rotation.CompressedValue = Identity;
		Input.Head.Rotation.CompressedValue = Identity;
		Input.BodyRot.CompressedValue = Identity;
		return Input;
	}
}

// shipping 0x145466880
FBallSimPlayerInputs ABallSimManager::GetInputForFrame(int32 SimIndex, uint8 PlayerIndex, int32 Frame, bool& bOutMissing)
{
	bOutMissing = true;
	FBallSimulation* Sim = Simulations.Find(SimIndex);
	const TArray<FBallSimPlayerInputs>* Inputs = Sim != nullptr ? Sim->PlayerInputs.Find(PlayerIndex) : nullptr;
	if (Inputs == nullptr)
	{
		return A2BallSim::DefaultInput();
	}
	int32 LatestFrame = -1;
	int32 LatestIndex = -1;
	for (int32 Index = 0; Index < Inputs->Num(); ++Index)
	{
		if ((*Inputs)[Index].CommandFrame == Frame)
		{
			bOutMissing = false;
			return (*Inputs)[Index];
		}
		if ((*Inputs)[Index].CommandFrame > LatestFrame)
		{
			LatestIndex = Index;
			LatestFrame = (*Inputs)[Index].CommandFrame;
		}
	}
	if (LatestFrame <= 0)
	{
		return A2BallSim::DefaultInput();
	}
	// Missed input: extrapolate from the newest one (and the one Unknown2E0 inputs before it, when recent enough).
	FBallSimPlayerInputs Extrapolated = (*Inputs)[LatestIndex];
	Extrapolated.CommandFrame = Frame;
	Extrapolated.bMissedInput = true;
	FBallSimPlayerInputs Previous = A2BallSim::DefaultInput();
	int32 Gap = 0;
	if (Inputs->Num() > Unknown2E0 && LatestIndex >= Unknown2E0) // +0x2E0 = 2
	{
		Previous = (*Inputs)[LatestIndex - Unknown2E0];
		Gap = Frame - Previous.CommandFrame;
		if (Gap >= Unknown2E4) // +0x2E4 = 5
		{
			Gap = 0;
		}
	}
	A2BallSim::ExtrapolateInput(Extrapolated, Frame - LatestFrame, Previous, Gap);
	return Extrapolated;
}

namespace A2BallSim
{
	void CopyInputToContacts(FBallSimPlayer& Player, const FBallSimPlayerInputs& Input)
	{
		// Contact order: head, left hand, right hand, body (CreateOrUpdateSimulation).
		const FBallSimContactInput* Sources[3] = { &Input.Head, &Input.LeftHand, &Input.RightHand };
		for (int32 Index = 0; Index < 3 && Index < Player.Contacts.Num(); ++Index)
		{
			FBallSimContactState& Contact = Player.Contacts[Index];
			Contact.Position = Sources[Index]->Position;
			Contact.Rotation = Sources[Index]->Rotation;
			Contact.Velocity = Sources[Index]->Velocity;
			Contact.InstantVelocity = Sources[Index]->InstantVelocity;
			Contact.ParentHMDVelocity = Input.HMDVelocity;
			Contact.PawnVelocity = Input.BaseVelocity;
		}
		if (Player.Contacts.Num() > 3)
		{
			FBallSimContactState& Body = Player.Contacts[3];
			Body.Position = Input.BodyPos;
			Body.Rotation = Input.BodyRot;
			Body.Velocity = Input.Head.Velocity;
			Body.InstantVelocity = Input.Head.InstantVelocity;
			Body.ParentHMDVelocity = Input.HMDVelocity;
			Body.PawnVelocity = Input.BaseVelocity;
		}
	}
}

// shipping 0x14547f7a0
void ABallSimManager::SimulateFrame(int32 SimIndex, FBallSimulation& Sim, double DeltaTime, bool bReplaying, bool bNoAdvance)
{
	const double SimTime = (double)Sim.Frame * A2BallSim::FixedStep + DeltaTime;
	if (!bNoAdvance)
	{
		++Sim.Frame;
		TArray<FBallSimPlayerInputs> RecordedInputs;
		for (FBallSimPlayer& Player : Sim.Players)
		{
			bool bMissing = false;
			FBallSimPlayerInputs Input = GetInputForFrame(SimIndex, Player.PlayerIndex, Sim.Frame, bMissing);
			if (Input.CommandFrame >= 0)
			{
				if (bSendSimResults && bMissing)
				{
					// The server keeps the extrapolated input so the clients are told what it simulated with.
					bool bAlreadyHadInput = false;
					AddPlayerInput(SimIndex, Player.PlayerIndex, Input, false, bAlreadyHadInput);
					Input = GetInputForFrame(SimIndex, Player.PlayerIndex, Sim.Frame, bMissing);
				}
				A2BallSim::CopyInputToContacts(Player, Input);
				if (Sim.bUnknown18)
				{
					RecordedInputs.Add(Input);
				}
			}
		}
		if (Sim.bUnknown18 && ReplayManager != nullptr)
		{
			ReplayManager->RecordFrameInputs(SimIndex, Sim.Frame, RecordedInputs); // 0x14548fab0 + frame map at +0x50
		}
	}

	// Contact timers count down.
	for (FBallSimPlayer& Player : Sim.Players)
	{
		for (FBallSimContactState& Contact : Player.Contacts)
		{
			if (Contact.ContactDisabledTimer > 0.f)
			{
				Contact.ContactDisabledTimer = FMath::Max(Contact.ContactDisabledTimer - (float)DeltaTime, 0.f);
			}
		}
	}

	FBallSimState FrameState;
	FrameState.CommandFrame = Sim.Frame;
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());

	for (int32 BallIndex = 0; BallIndex < Sim.Balls.Num(); ++BallIndex)
	{
		UPrimitiveComponent* Ball = Sim.Balls[BallIndex];
		if (!IsValid(Ball) || !Ball->IsRegistered()) // +0x90 bit 0
		{
			continue;
		}
		ADiscEntity* Disc = Cast<ADiscEntity>(Ball->GetOwner());
		if (Sim.bUnknown08 && Disc->bIsFrozen) // +0x2D9
		{
			continue;
		}
		UPropMovementComponent* Prop = Disc->MovementComponent; // +0x4C8
		UA2PhysicsSync* Sync = Disc->physicsSync;                // +0x4F0
		UA2BallEntity* Entity = Disc->FindComponentByClass<UA2BallEntity>();
		const FVector StartLocation = Ball->GetComponentLocation();
		if (!IsValid(Prop) || !Prop->IsRegistered())
		{
			continue;
		}
		if (!Sim.bUnknown08 && bSendSimResults && !Sync->HasLocalAuthority())
		{
			Sync->ServerReclaimOwnership(); // thunk 0x1452f0080
		}

		TArray<FVector> PlayerPushes;
		PlayerPushes.Init(FVector::ZeroVector, Sim.Players.Num());
		if (!Disc->bIsFrozen)
		{
			if (Sim.bUnknown18 || Sim.bUnknown19)
			{
				GBallSimRecording = true; // byte 0x149c5c888
			}
			if (Prop->bSimulationEnabled)
			{
				Prop->TickComponent((float)DeltaTime, LEVELTICK_All, nullptr); // vtable +0x3C8
			}
			GBallSimRecording = false;

			const UGrabbableComponent* Grabbable = Disc->NewGrabbableComponent; // +0x4E0
			if (Grabbable == nullptr || !Grabbable->bIsGrabbed) // +0x262
			{
				for (int32 PlayerIndex = 0; PlayerIndex < Sim.Players.Num(); ++PlayerIndex)
				{
					FBallSimPlayer& Player = Sim.Players[PlayerIndex];
					AVRPawn* Pawn = Player.Pawn.Get();
					if (Pawn == nullptr || Player.Contacts.Num() <= 0)
					{
						continue;
					}
					// Only players near the ball (and, for personal balls, its owner) collide with it.
					const USphereComponent* Sphere = Disc->sphereComponent;
					const FVector BallExtent = Sphere->Bounds.BoxExtent;
					const float Reach = (float)FMath::Min3(BallExtent.X, BallExtent.Y, BallExtent.Z) * Sphere->GetComponentScale().X + 120.0f;
					if ((Ball->GetComponentLocation() - Player.Contacts[0].Position).Size() > Reach)
					{
						continue;
					}
					if (Disc->bIsPersonalBall && (Disc->PlayerWhoSpawnedThisBall == nullptr || Disc->PlayerWhoSpawnedThisBall != Pawn))
					{
						continue;
					}
					const FVector PlayerVelocity = Player.Contacts[0].Velocity;
					for (int32 ContactIndex = 0; ContactIndex < Player.Contacts.Num(); ++ContactIndex)
					{
						FBallSimContactState& Contact = Player.Contacts[ContactIndex];
						FBallSimOfflineContactState& Offline = Player.OfflineContacts[ContactIndex];
						if (Contact.ContactDisabledTimer > 0.f)
						{
							continue;
						}
						FBallSimContactState PreviousContact = Contact;
						if (Sim.States.Num() > 0)
						{
							const FBallSimState& LastState = Sim.States.Last();
							if (LastState.PlayerStates.Num() == Sim.Players.Num() && LastState.PlayerStates[PlayerIndex].ContactStates.Num() == Player.Contacts.Num())
							{
								PreviousContact = LastState.PlayerStates[PlayerIndex].ContactStates[ContactIndex];
							}
						}
						if (!Pawn->CanTouchBalls()) // 0x1454e9930
						{
							continue;
						}
						const bool bWasColliding = Contact.Colliding;
						const float PushbackPercentage = FMath::Max(*CfgRollbackAlwaysPushbackPct, Disc->BasePushbackPercentage);
						const bool bPushback = Disc->BasePushbackPercentage > 0.f || *CfgDoRollbackAlwaysPushback;
						FVector PlayerPush, PlayerPushback, RelativeVelocity, BallVelocity;
						SolveContact(Contact, Offline, PreviousContact, PlayerVelocity, (float)DeltaTime, Prop, Ball, Disc, SimTime, PlayerPush, PlayerPushback,
							RelativeVelocity, BallVelocity, *CfgDoRollbackCombineVel, bPushback, PushbackPercentage, *CfgEnableBallControlHandling,
							*CfgEnableBallPaddleHandling);
						// A fresh hit (or a hard one) moves ownership of the ball to the hitting player.
						if (!Sim.bUnknown08 && !bWasColliding && Contact.Colliding
							&& (RelativeVelocity.SizeSquared() > 40000.0 || !Sync->IsOwningActor()))
						{
							Sync->ClaimLocalOwnership(); // 0x145448600
							const USceneComponent* SyncRoot = Sync->GetOwner()->GetRootComponent();
							Pawn->Server_HitProp(Sync->GetOwner(), Sync->PhysicsSyncRepData.owningActor, 0.0, GetWorld()->TimeSeconds + Pawn->ServerTimeOffset,
								SyncRoot != nullptr ? SyncRoot->GetComponentLocation() : FVector::ZeroVector, RelativeVelocity); // 0x1454ef880
						}
						if (!RelativeVelocity.IsNearlyZero(0.00009999999747378752))
						{
							PlayerPushes[PlayerIndex] = RelativeVelocity.SizeSquared() <= BallVelocity.SizeSquared() ? BallVelocity : RelativeVelocity;
						}
						if (Offline.IsLocalPlayer && LocalPawn != nullptr && PlayerPushback.Size() > 0.0)
						{
							ApplyBallPushback(LocalPawn, PlayerPushback, 300.0f); // 0x145459830
						}
					}
				}

				// Two players hitting the same ball push each other back.
				if (*CfgDoRollbackPlayerPushback) // +0x450
				{
					for (int32 PushIndex = 0; PushIndex < PlayerPushes.Num(); ++PushIndex)
					{
						const FVector Push = PlayerPushes[PushIndex];
						if (Push.IsNearlyZero(0.00009999999747378752) || Push.SizeSquared() < 40000.0)
						{
							continue;
						}
						// The strongest push per player over the last 0.1 s of recorded ball states.
						TArray<FVector> RecentPushes = PlayerPushes;
						double Elapsed = 0.0;
						for (int32 StateIndex = Sim.States.Num() - 1; StateIndex >= 0; --StateIndex)
						{
							Elapsed += A2BallSim::FixedStep;
							if (Elapsed > 0.1)
							{
								break;
							}
							const FBallSimState& State = Sim.States[StateIndex];
							if (State.BallStates.Num() > BallIndex && State.BallStates[BallIndex].AppliedVels.Num() == PlayerPushes.Num())
							{
								for (int32 Other = 0; Other < PlayerPushes.Num(); ++Other)
								{
									if (State.BallStates[BallIndex].AppliedVels[Other].Size() > RecentPushes[Other].Size())
									{
										RecentPushes[Other] = State.BallStates[BallIndex].AppliedVels[Other];
									}
								}
							}
						}
						for (int32 Other = 0; Other < RecentPushes.Num(); ++Other)
						{
							if (Other == PushIndex || RecentPushes[Other].IsNearlyZero(0.00009999999747378752))
							{
								continue;
							}
							const float Facing = (float)(RecentPushes[Other].GetSafeNormal() | Push.GetSafeNormal());
							if (Facing >= 0.0f)
							{
								continue;
							}
							FBallSimPlayer& Pusher = Sim.Players[PushIndex];
							FBallSimPlayer& Pushed = Sim.Players[Other];
							if (LocalPawn != nullptr)
							{
								const float Pct = *CfgRollbackPlayerPushbackPct; // +0x458
								if (LocalPawn->PlayerIndex == Pusher.PlayerIndex)
								{
									ApplyBallPushback(LocalPawn, -Push * Pct * -Facing, *CfgRollbackPushbackClamp);
								}
								else if (LocalPawn->PlayerIndex == Pushed.PlayerIndex)
								{
									ApplyBallPushback(LocalPawn, -RecentPushes[Other] * Pct * -Facing, *CfgRollbackPushbackClamp);
								}
							}
							for (FBallSimContactState& Contact : Pusher.Contacts)
							{
								Contact.ContactDisabledTimer = *CfgRollbackPushbackDisableContactTime; // +0x470
							}
							for (FBallSimContactState& Contact : Pushed.Contacts)
							{
								Contact.ContactDisabledTimer = *CfgRollbackPushbackDisableContactTime;
							}
							const float Slowdown = Facing * *CfgRollbackPushbackBallSlowdown + 1.0f; // +0x460
							Prop->Velocity *= Slowdown;
							Prop->PendingWorldVelocity *= Slowdown;
						}
					}
				}
			}
		}

		if (!Sim.bUnknown08)
		{
			// Record the ball state for this frame (quantized as it is replicated).
			const USceneComponent* Root = Prop->GetOwner()->GetRootComponent();
			FBallSimBallState BallState;
			BallState.Position = Root->GetComponentLocation();
			FVector QuantizedVelocity = Prop->Velocity;
			FVector QuantizedQueued = Prop->PendingWorldVelocity;
			FVector QuantizedAngular = Prop->AngularVelocity;
			QuantizeBallSimVectorBits(QuantizedVelocity, 3);
			QuantizeBallSimVectorBits(QuantizedQueued, 3);
			QuantizeBallSimVectorBits(QuantizedAngular, 3);
			Prop->Velocity = QuantizedVelocity;
			Prop->PendingWorldVelocity = QuantizedQueued;
			Prop->AngularVelocity = QuantizedAngular;
			BallState.Rotation.CompressedValue = CompressQuat(Ball->GetComponentQuat());
			BallState.Velocity = Prop->Velocity;
			BallState.AngVelocity = Prop->AngularVelocity;
			BallState.bSimulationEnabled = Prop->bSimulationEnabled;
			BallState.bIsSliding = Prop->bIsSliding;
			BallState.PreviousHitTime = Prop->PreviousHitTime;
			BallState.PreviousHitNormal = Prop->PreviousHitNormal;
			BallState.PreviousLocation = Prop->PreviousUpdatedLocation;
			BallState.QueuedSetVelocity = Prop->PendingWorldVelocity;
			BallState.bIsRolling = Prop->bIsRolling;
			BallState.PreviousRollingNormal = Prop->PreviousRollingNormal;
			for (const FVector& Push : PlayerPushes)
			{
				BallState.AppliedVels.Add(Push);
			}
			FrameState.BallStates.Add(BallState);
			if (!bReplaying && !bSendSimResults && Entity != nullptr)
			{
				Entity->AddRenderOffset(Sim.bUnknownB8, BallState.Position - StartLocation); // 0x145379aa0
			}
		}
	}

	Sim.bUnknownB8 = false;
	for (const FBallSimPlayer& Player : Sim.Players)
	{
		FBallSimPlayerState PlayerState;
		PlayerState.PlayerIndex = Player.PlayerIndex;
		PlayerState.ContactStates = Player.Contacts;
		FrameState.PlayerStates.Add(PlayerState);
	}
	if (!bNoAdvance)
	{
		Sim.States.Add(FrameState);
	}

	// Keep Unknown2D0 seconds (0.5) of inputs and states.
	const int32 OldestFrame = Sim.Frame - ((int32)(Unknown2D0 * 179.9856011519078 + 0.5) >> 1);
	for (TPair<uint8, TArray<FBallSimPlayerInputs>>& Inputs : Sim.PlayerInputs)
	{
		for (int32 Index = Inputs.Value.Num() - 1; Index >= 0; --Index)
		{
			if (Inputs.Value[Index].CommandFrame <= OldestFrame)
			{
				Inputs.Value.RemoveAt(Index);
			}
		}
	}
	for (int32 Index = Sim.States.Num() - 1; Index >= 0; --Index)
	{
		if (Sim.States[Index].CommandFrame <= OldestFrame)
		{
			Sim.States.RemoveAt(Index); // 0x14547c120
		}
	}
}

// shipping 0x145459830
void ABallSimManager::ApplyBallPushback(AVRPawn* Pawn, const FVector& Impulse, float MaxSpeed)
{
	FVector NewVelocity = Pawn->PawnVelocity + Impulse; // +0xDF0
	const float Limit = (float)FMath::Max(Pawn->PawnVelocity.Size(), (double)MaxSpeed);
	if (NewVelocity.Size() > Limit)
	{
		NewVelocity = NewVelocity.GetSafeNormal() * Limit;
	}
	Pawn->DisableGrabbingFor(0.05f); // dword 0x14947c018
	Pawn->SetVelocity(NewVelocity, true);
}

// shipping 0x145468a50: the recorded state for Frame (CommandFrame -1 when none).
FBallSimState ABallSimManager::GetStateForFrame(int32 SimIndex, int32 Frame)
{
	FBallSimState Result;
	Result.CommandFrame = -1;
	if (const FBallSimulation* Sim = Simulations.Find(SimIndex))
	{
		for (const FBallSimState& State : Sim->States)
		{
			if (State.CommandFrame == Frame)
			{
				return State;
			}
		}
	}
	return Result;
}

// shipping 0x14547f050: puts the balls and contacts back into State; with bTruncate, newer recorded states are dropped and State recorded.
bool ABallSimManager::RestoreState(int32 SimIndex, int32 Frame, const FBallSimState& State, bool bTruncate)
{
	FBallSimulation* Sim = Simulations.Find(SimIndex);
	if (Sim == nullptr || Sim->Players.Num() != State.PlayerStates.Num() || Sim->Balls.Num() != State.BallStates.Num())
	{
		UE_LOG(LogTemp, Warning, TEXT("BallSim: cannot restore sim %d to frame %d, players/balls changed"), SimIndex, Frame);
		return false;
	}
	Sim->Frame = Frame;
	for (int32 BallIndex = 0; BallIndex < Sim->Balls.Num(); ++BallIndex)
	{
		const FBallSimBallState& BallState = State.BallStates[BallIndex];
		UPrimitiveComponent* Ball = Sim->Balls[BallIndex];
		Ball->SetWorldLocationAndRotation(BallState.Position, A2BallSim::DecompressQuat(BallState.Rotation.CompressedValue)); // 0x1437f2de0
		UPropMovementComponent* Prop = Ball->GetOwner()->FindComponentByClass<UPropMovementComponent>();
		Prop->Velocity = BallState.Velocity;
		Prop->AngularVelocity = BallState.AngVelocity;
		Prop->bSimulationEnabled = BallState.bSimulationEnabled;
		Prop->bIsSliding = BallState.bIsSliding;
		Prop->PreviousHitTime = BallState.PreviousHitTime;
		Prop->PreviousHitNormal = BallState.PreviousHitNormal;
		Prop->PreviousUpdatedLocation = BallState.PreviousLocation;
		Prop->PendingWorldVelocity = BallState.QueuedSetVelocity;
		Prop->bIsRolling = BallState.bIsRolling;
		Prop->PreviousRollingNormal = BallState.PreviousRollingNormal;
	}
	if (bTruncate)
	{
		for (int32 Index = Sim->States.Num() - 1; Index >= 0; --Index)
		{
			if (Sim->States[Index].CommandFrame >= Frame)
			{
				Sim->States.RemoveAt(Index);
			}
		}
		Sim->States.Add(State);
	}
	for (int32 PlayerIndex = 0; PlayerIndex < State.PlayerStates.Num(); ++PlayerIndex)
	{
		Sim->Players[PlayerIndex].Contacts = State.PlayerStates[PlayerIndex].ContactStates;
	}
	return true;
}

// shipping 0x14547f4d0: rewind to State at Frame and re-simulate up to the current frame (at most Unknown478 = 20 frames).
void ABallSimManager::RewindAndResimulate(int32 SimIndex, int32 Frame, const FBallSimState& State)
{
	FBallSimulation* Sim = Simulations.Find(SimIndex);
	if (Sim == nullptr)
	{
		return;
	}
	int32 Steps = Sim->Frame - Frame;
	if (Steps > Unknown478) // +0x478
	{
		UE_LOG(LogTemp, Warning, TEXT("BallSim: rollback of %d frames clamped to %d"), Steps, Unknown478);
		Steps = Unknown478;
	}
	// The balls' actor rotations are kept: only the simulated state is rewound.
	TArray<FQuat> SavedRotations;
	for (UPrimitiveComponent* Ball : Sim->Balls)
	{
		const USceneComponent* Root = Ball->GetOwner()->GetRootComponent();
		SavedRotations.Add(Root != nullptr ? Root->GetComponentQuat() : FQuat::Identity);
	}
	if (RestoreState(SimIndex, Frame, State, true)) // 0x14547f050
	{
		for (int32 Step = 0; Step < Steps; ++Step)
		{
			SimulateFrame(SimIndex, *Sim, 0.011112, true, false); // 0x14547f7a0 (bReplaying)
		}
		for (int32 BallIndex = 0; BallIndex < Sim->Balls.Num(); ++BallIndex)
		{
			Sim->Balls[BallIndex]->GetOwner()->SetActorRotation(SavedRotations[BallIndex]); // 0x14351b7a0
		}
	}
}

// shipping 0x14548fc40: compares the server's state with the local one for the same frame; on a mismatch (ball position or velocity off by
// more than Unknown2C0 / Unknown2C8, or the simulation flag different) and with rollbackClientVerification on, the server state (with the
// local contacts the server did not send merged in) is applied and the sim re-simulated. Returns whether the states matched.
bool ABallSimManager::ApplyServerState(int32 SimIndex, const FBallSimState& ServerState)
{
	const FBallSimState Local = GetStateForFrame(SimIndex, ServerState.CommandFrame); // 0x145468a50
	if (Local.CommandFrame == -1)
	{
		return true;
	}
	bool bMatches = true;
	for (int32 BallIndex = 0; BallIndex < Local.BallStates.Num() && BallIndex < ServerState.BallStates.Num(); ++BallIndex)
	{
		const FBallSimBallState& ServerBall = ServerState.BallStates[BallIndex];
		const FBallSimBallState& LocalBall = Local.BallStates[BallIndex];
		if ((ServerBall.Position - LocalBall.Position).Size() < Unknown2C0
			&& (ServerBall.Velocity - LocalBall.Velocity).Size() < Unknown2C8
			&& LocalBall.bSimulationEnabled == ServerBall.bSimulationEnabled)
		{
			continue;
		}
		bMatches = false;
		if (!*CfgRollbackClientVerification) // +0x418
		{
			continue;
		}
		FBallSimState Merged;
		Merged.CommandFrame = ServerState.CommandFrame;
		Merged.PlayerStates = ServerState.PlayerStates;
		Merged.BallStates = ServerState.BallStates;
		// Players the server did not send keep their local state.
		for (int32 PlayerIndex = 0; PlayerIndex < Local.PlayerStates.Num(); ++PlayerIndex)
		{
			const FBallSimPlayerState& LocalPlayer = Local.PlayerStates[PlayerIndex];
			if (!Merged.PlayerStates.ContainsByPredicate([&LocalPlayer](const FBallSimPlayerState& Player) { return Player.PlayerIndex == LocalPlayer.PlayerIndex; }))
			{
				Merged.PlayerStates.Insert(LocalPlayer, PlayerIndex);
			}
		}
		// The server only sends colliding contacts; the others keep their local state.
		for (int32 PlayerIndex = 0; PlayerIndex < Local.PlayerStates.Num() && PlayerIndex < Merged.PlayerStates.Num(); ++PlayerIndex)
		{
			const TArray<FBallSimContactState>& LocalContacts = Local.PlayerStates[PlayerIndex].ContactStates;
			TArray<FBallSimContactState>& MergedContacts = Merged.PlayerStates[PlayerIndex].ContactStates;
			if (LocalContacts.Num() == MergedContacts.Num())
			{
				continue;
			}
			for (int32 ContactIndex = 0; ContactIndex < LocalContacts.Num(); ++ContactIndex)
			{
				const int8 Index = LocalContacts[ContactIndex].Index;
				if (!MergedContacts.ContainsByPredicate([Index](const FBallSimContactState& Contact) { return Contact.Index == Index; }))
				{
					MergedContacts.Insert(LocalContacts[ContactIndex], ContactIndex);
				}
			}
		}
		RewindAndResimulate(SimIndex, ServerState.CommandFrame, Merged); // 0x14547f4d0
		if (FBallSimulation* Sim = Simulations.Find(SimIndex))
		{
			Sim->bUnknownB8 = true; // +0xB8: the renderers ease back onto the corrected balls
		}
		return false;
	}
	return bMatches;
}

namespace A2BallSim
{
	// shipping 0x1454613a0: logs a verification difference between the re-simulated and the recorded value.
	bool CompareVerification(const FVector& Simulated, const FVector& Recorded, const FString& BallName, const TCHAR* Field)
	{
		if (!Simulated.Equals(Recorded, 0.00001))
		{
			UE_LOG(LogTemp, Warning, TEXT("BallSim verify: %s %s differs (%s vs %s)"), *BallName, Field, *Simulated.ToString(), *Recorded.ToString());
			return true;
		}
		return false;
	}
}

// shipping 0x145489c20: replay verification. While bVerifyingReplay is set, sim 999 is stepped in fixed frames and every frame that has a
// recorded VerificationFrames entry is compared field by field with the recording, then checked through ApplyServerState.
void ABallSimManager::PostSimulationTick(float DeltaSeconds)
{
	FBallSimulation* Sim = Simulations.Find(999);
	if (Sim == nullptr)
	{
		return;
	}
	if (bVerifyingReplay)
	{
		Sim->TimeAccumulator += FMath::Clamp(DeltaSeconds, 0.0f, 0.1f);
	}
	while (Sim->TimeAccumulator >= A2BallSim::FixedStep && bVerifyingReplay)
	{
		SimulateFrame(999, *Sim, A2BallSim::FixedStep, false, false); // 0x14547f7a0
		Sim->TimeAccumulator -= A2BallSim::FixedStep;
		const FBallSimReplayFrame* Recorded = VerificationFrames.Find(Sim->Frame);
		if (Recorded == nullptr || Sim->States.Num() == 0)
		{
			continue;
		}
		bVerificationDiffLogged = false;
		const FBallSimState& Simulated = Sim->States.Last();
		for (int32 BallIndex = 0; BallIndex < Simulated.BallStates.Num() && BallIndex < Recorded->State.BallStates.Num(); ++BallIndex)
		{
			const FBallSimBallState& Sb = Simulated.BallStates[BallIndex];
			const FBallSimBallState& Rb = Recorded->State.BallStates[BallIndex];
			const FString BallName = FString::Printf(TEXT("Ball %d"), BallIndex);
			bool bDiff = false;
			bDiff |= A2BallSim::CompareVerification(Sb.Position, Rb.Position, BallName, TEXT("Position"));
			bDiff |= A2BallSim::CompareVerification(Sb.Velocity, Rb.Velocity, BallName, TEXT("Velocity"));
			bDiff |= A2BallSim::CompareVerification(Sb.AngVelocity, Rb.AngVelocity, BallName, TEXT("AngVelocity"));
			bDiff |= A2BallSim::CompareVerification(Sb.QueuedSetVelocity, Rb.QueuedSetVelocity, BallName, TEXT("QueuedSetVelocity"));
			if (Sb.bIsSliding != Rb.bIsSliding)
			{
				UE_LOG(LogTemp, Warning, TEXT("BallSim verify: %s bIsSliding differs"), *BallName);
				bDiff = true;
			}
			if (Sb.bIsRolling != Rb.bIsRolling)
			{
				UE_LOG(LogTemp, Warning, TEXT("BallSim verify: %s bIsRolling differs"), *BallName);
				bDiff = true;
			}
			if (FMath::Abs(Sb.PreviousHitTime - Rb.PreviousHitTime) > 0.00001f)
			{
				UE_LOG(LogTemp, Warning, TEXT("BallSim verify: %s PreviousHitTime differs"), *BallName);
				bDiff = true;
			}
			bDiff |= A2BallSim::CompareVerification(Sb.PreviousLocation, Rb.PreviousLocation, BallName, TEXT("PreviousLocation"));
			bDiff |= A2BallSim::CompareVerification(Sb.PreviousHitNormal, Rb.PreviousHitNormal, BallName, TEXT("PreviousHitNormal"));
			if (BallIndex < Recorded->BallDebugStates.Num())
			{
				// The recording's sweep debug data (DebugMoveDelta1/2, Hit1) is only logged, there is no live counterpart to compare.
				const FBallSimReplayBallDebugState& Debug = Recorded->BallDebugStates[BallIndex];
				UE_LOG(LogTemp, Verbose, TEXT("BallSim verify: %s recorded Hit1.Time %f Distance %f"), *BallName, Debug.Hit1.Time, Debug.Hit1.Distance);
			}
			bVerificationDiffLogged |= bDiff;
		}
		if (bVerificationDiffLogged)
		{
			UE_LOG(LogTemp, Warning, TEXT("BallSim verify: frame %d differs from the recording"), Sim->Frame);
		}
		if (!ApplyServerState(999, Recorded->State)) // 0x14548fc40
		{
			bVerifyingReplay = false;
			UE_LOG(LogTemp, Warning, TEXT("BallSim verify: stopped at frame %d"), Sim->Frame);
		}
	}
}

// shipping 0x14545e3b0: a server sim stays valid while all its balls are alive and registered and its ticket manager still has a game mode.
bool ABallSimManager::IsServerSimulationValid(const ATicketManager* TicketMan, const TArray<UPrimitiveComponent*>& Balls) const
{
	for (const UPrimitiveComponent* Ball : Balls)
	{
		if (Ball == nullptr || !IsValid(Ball) || !Ball->IsRegistered())
		{
			return false;
		}
	}
	return IsValid(TicketMan) && TicketMan->ModuleSlot != nullptr && TicketMan->ModuleSlot->LoadedGameMode != nullptr; // +0x328, slot +0x440
}

namespace A2BallSim
{
	TArray<uint8> GetVerifiedPlayerIndexes(const ATicketManager* TicketMan)
	{
		TArray<uint8> Indexes;
		for (const TScriptInterface<ITicketHolder>& Holder : TicketMan->VerifiedTicketHolders) // +0x388
		{
			const AVRPawn* Pawn = Cast<AVRPawn>(Holder.GetObject());
			Indexes.Add(Pawn != nullptr ? Pawn->PlayerIndex : 0);
		}
		return Indexes;
	}
}

// shipping 0x14545bd80 (listen servers, every 1.5 s): drops sims whose balls or game went away, starts a sim for every rollback-netcode game
// with exactly one ball, rebuilds the sims whose ticket holders changed, and republishes SimulationsOutline.
void ABallSimManager::OnListenServerTimer()
{
	TArray<int32> Invalid;
	for (const TPair<int32, FBallSimulation>& Pair : Simulations)
	{
		if (Pair.Value.bUnknown08)
		{
			continue;
		}
		TArray<UPrimitiveComponent*> Balls;
		for (UPrimitiveComponent* Ball : Pair.Value.Balls)
		{
			Balls.Add(Ball);
		}
		if (!IsServerSimulationValid(Pair.Value.TicketMan, Balls)) // 0x14545e3b0
		{
			Invalid.Add(Pair.Key);
		}
	}
	for (const int32 SimIndex : Invalid)
	{
		RemoveSimulation(SimIndex); // 0x1454619f0
		if (OfflineBallSimSubsystem != nullptr)
		{
			OfflineBallSimSubsystem->RefreshOfflineSimulation();
		}
	}

	for (TActorIterator<ATicketManager> It(GetWorld()); It; ++It) // 0x144723380
	{
		ATicketManager* TicketMan = *It;
		const AModuleSlot* Slot = TicketMan->ModuleSlot;
		if (Slot == nullptr || Slot->LoadedGameMode == nullptr || !Slot->bUseRollbackNetcode) // +0x440, +0x2FA
		{
			continue;
		}
		TArray<UPrimitiveComponent*> Balls;
		for (AActor* Spawned : Slot->LoadedGameMode->SpawnedBalls) // +0x2A0
		{
			if (IsValid(Spawned) && Spawned->IsA<ADiscEntity>())
			{
				Balls.Add(Spawned->FindComponentByClass<UPrimitiveComponent>());
			}
		}
		if (Balls.Num() != 1)
		{
			continue;
		}
		bool bBallsReady = IsValid(TicketMan) && Slot->LoadedGameMode != nullptr;
		for (const UPrimitiveComponent* Ball : Balls)
		{
			if (Ball == nullptr || !IsValid(Ball) || !Ball->IsRegistered())
			{
				bBallsReady = false;
			}
		}
		if (!bBallsReady)
		{
			continue;
		}
		bool bAlreadySimulated = false;
		for (const TPair<int32, FBallSimulation>& Pair : Simulations)
		{
			if (Pair.Value.TicketMan == TicketMan)
			{
				bAlreadySimulated = true;
				break;
			}
		}
		if (bAlreadySimulated)
		{
			continue;
		}
		++Unknown2F8; // +0x2F8: next server SimIndex
		CreateOrUpdateSimulation(Unknown2F8, 0, A2BallSim::GetVerifiedPlayerIndexes(TicketMan), TicketMan, Balls[0], 0xFF); // 0x14545ccb0
		if (OfflineBallSimSubsystem != nullptr)
		{
			OfflineBallSimSubsystem->RefreshOfflineSimulation();
		}
	}

	TArray<TPair<int32, int32>> Rebuild;
	for (const TPair<int32, FBallSimulation>& Pair : Simulations)
	{
		ATicketManager* TicketMan = Pair.Value.TicketMan;
		if (!Pair.Value.bUnknown08 && TicketMan != nullptr && TicketMan->bBallSimulationNeedsRebuild) // +0x398
		{
			TicketMan->bBallSimulationNeedsRebuild = false;
			Rebuild.Add(TPair<int32, int32>(Pair.Key, Pair.Value.Version + 1));
		}
	}
	for (const TPair<int32, int32>& Entry : Rebuild)
	{
		ATicketManager* TicketMan = Simulations[Entry.Key].TicketMan;
		CreateOrUpdateSimulation(Entry.Key, Entry.Value, A2BallSim::GetVerifiedPlayerIndexes(TicketMan), nullptr, nullptr, 0xFF);
		if (OfflineBallSimSubsystem != nullptr)
		{
			OfflineBallSimSubsystem->RefreshOfflineSimulation();
		}
	}

	SimulationsOutline.Reset(); // +0x350
	for (const TPair<int32, FBallSimulation>& Pair : Simulations)
	{
		if (Pair.Value.bUnknown08)
		{
			continue;
		}
		FBallSimulationOutline Outline; // 0x145454c30
		Outline.SimIndex = Pair.Key;
		Outline.Version = Pair.Value.Version;
		Outline.TicketMan = Pair.Value.TicketMan;
		for (const FBallSimPlayer& Player : Pair.Value.Players)
		{
			Outline.PlayerIndexes.Add(Player.PlayerIndex);
		}
		if (Pair.Value.Balls.Num() > 0 && Pair.Value.Balls[0] != nullptr)
		{
			Outline.Balls.Add(Cast<ADiscEntity>(Pair.Value.Balls[0]->GetOwner()));
		}
		SimulationsOutline.Add(Outline);
	}
}
