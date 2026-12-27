// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include <gtest/gtest.h>
#include <vtkHDFReader.h>
#include <vtkMassProperties.h>
#include <vtkNew.h>
#include <vtkSphereSource.h>

#include <numbers>

TEST(Vtk, SphereSurfaceHasTheExpectedVolume)
{
    constexpr double kRadiusMm = 5.0;
    constexpr double kExactVolumeMm3 =
        4.0 / 3.0 * std::numbers::pi * kRadiusMm * kRadiusMm * kRadiusMm;

    vtkNew<vtkSphereSource> sphere;
    sphere->SetRadius(kRadiusMm);
    sphere->SetThetaResolution(64);
    sphere->SetPhiResolution(64);

    vtkNew<vtkMassProperties> properties;
    properties->SetInputConnection(sphere->GetOutputPort());
    const double volumeMm3 = properties->GetVolume();

    // Flat facets lie inside the sphere, so the volume is always a little too small. With 64
    // steps around, the area of each slice is short by (2 pi / 64)^2 / 6 = 0.16%. The 64 steps
    // from pole to pole lose less than that again, so 0.32% covers both.
    EXPECT_LT(volumeMm3, kExactVolumeMm3);
    EXPECT_GT(volumeMm3, kExactVolumeMm3 * (1.0 - 0.0032));
}

TEST(Vtk, HasTheVtkHdfReader)
{
    vtkNew<vtkHDFReader> reader;

    EXPECT_EQ(reader->CanReadFile("missing.vtkhdf"), 0);
}
