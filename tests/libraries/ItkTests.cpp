// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include <gtest/gtest.h>
#include <itkBinaryThresholdImageFilter.h>
#include <itkImage.h>
#include <itkImageRegionConstIterator.h>
#include <itkImageRegionIteratorWithIndex.h>

namespace
{

using DistanceImage = itk::Image<int, 3>;
using MaskImage = itk::Image<unsigned char, 3>;

constexpr int kRadiusVoxels = 10;

/// Makes an image that holds each voxel's squared distance from the centre, in voxels.
DistanceImage::Pointer makeDistanceImage()
{
    auto image = DistanceImage::New();
    image->SetRegions(DistanceImage::SizeType::Filled(2 * kRadiusVoxels + 1));
    image->Allocate();

    itk::ImageRegionIteratorWithIndex<DistanceImage> voxel(image, image->GetBufferedRegion());

    for (; !voxel.IsAtEnd(); ++voxel)
    {
        const auto offset = voxel.GetIndex() - DistanceImage::IndexType::Filled(kRadiusVoxels);
        const auto squared = offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2];
        voxel.Set(static_cast<int>(squared));
    }

    return image;
}

int countInside(const MaskImage* mask)
{
    int count = 0;
    itk::ImageRegionConstIterator<MaskImage> voxel(mask, mask->GetBufferedRegion());

    for (; !voxel.IsAtEnd(); ++voxel)
        count += voxel.Get();

    return count;
}

} // namespace

TEST(Itk, ThresholdFindsEveryVoxelInASphere)
{
    using Threshold = itk::BinaryThresholdImageFilter<DistanceImage, MaskImage>;
    auto threshold = Threshold::New();
    threshold->SetInput(makeDistanceImage());
    threshold->SetUpperThreshold(kRadiusVoxels * kRadiusVoxels);
    threshold->SetInsideValue(1);
    threshold->SetOutsideValue(0);
    threshold->Update();

    // Exact: the number of whole-number points within 10 of the origin (OEIS A000605).
    EXPECT_EQ(countInside(threshold->GetOutput()), 4169);
}
