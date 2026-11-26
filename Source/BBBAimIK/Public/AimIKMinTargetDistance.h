#pragma once

#include "CoreMinimal.h"

/** 将过近的瞄准目标沿原方向外推到最小距离 不改变瞄准方向 */
struct FAimIKMinTargetDistance final
{
    /**
     * @param TargetDelta 瞄准源指向目标的向量
     * @param FallbackForward 目标几乎压在瞄准源上时使用的单位前向
     * @param MinDistance 允许的最小长度 单位与 TargetDelta 一致
     * @return 长度至少为 MinDistance 且方向与输入一致的向量 零距离时退回 FallbackForward
     */
    static FVector Apply(const FVector& TargetDelta, const FVector& FallbackForward, float MinDistance)
    {
        if (!FMath::IsFinite(MinDistance) || MinDistance <= UE_SMALL_NUMBER)
        {
            return TargetDelta;
        }

        const double RawDistance = TargetDelta.Size();
        if (RawDistance >= MinDistance)
        {
            return TargetDelta;
        }

        if (RawDistance > UE_SMALL_NUMBER)
        {
            return TargetDelta * (static_cast<double>(MinDistance) / RawDistance);
        }

        const FVector Forward = FallbackForward.GetSafeNormal();
        return (Forward.IsNearlyZero() ? FVector::ForwardVector : Forward) * MinDistance;
    }
};
