// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include <gtest/gtest.h>
#include <vtkCellArray.h>
#include <vtkDataArray.h>
#include <vtkIdList.h>
#include <vtkNew.h>
#include <vtkPointData.h>
#include <vtkPoints.h>
#include <vtkPolyData.h>
#include <vtkvmtkPolyDataCenterlines.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <random>
#include <string>

namespace
{

// A quarter turn of a tube with closed ends. Its centreline is an arc around the origin.
constexpr double kTubeRadiusMm = 2.0;
constexpr double kBendRadiusMm = 20.0;
constexpr double kBendAngle = std::numbers::pi / 2.0;
constexpr int kPointsAround = 32;
constexpr int kRings = 81;
constexpr vtkIdType kFirstCapId = vtkIdType{kRings} * kPointsAround;

vtkIdType pointId(int ring, int around)
{
    return vtkIdType{ring} * kPointsAround + around % kPointsAround;
}

/// Moves points along the surface by up to 10% of their spacing. On a perfectly regular tube many
/// points lie on one sphere, and VMTK then fails to find a path. Real surfaces are never so
/// regular.
class Irregularity
{
public:
    explicit Irregularity(unsigned seed) : generator_(seed) {}

    /// Returns a number from -0.1 to 0.1. It is the same on every system.
    double next()
    {
        const double fraction = static_cast<double>(generator_()) / std::mt19937::max();
        return 0.2 * fraction - 0.1;
    }

private:
    std::mt19937 generator_;
};

void addTubePoints(vtkPoints& points, unsigned seed)
{
    Irregularity irregularity(seed);

    for (int ring = 0; ring < kRings; ++ring)
    {
        for (int around = 0; around < kPointsAround; ++around)
        {
            const double bend = kBendAngle * (ring + irregularity.next()) / (kRings - 1);
            const double turn =
                2.0 * std::numbers::pi * (around + irregularity.next()) / kPointsAround;
            const double distanceMm = kBendRadiusMm + kTubeRadiusMm * std::cos(turn);
            points.InsertNextPoint(distanceMm * std::cos(bend),
                                   distanceMm * std::sin(bend),
                                   kTubeRadiusMm * std::sin(turn));
        }
    }

    // The centre of each end.
    points.InsertNextPoint(kBendRadiusMm, 0.0, 0.0);
    points.InsertNextPoint(0.0, kBendRadiusMm, 0.0);
}

void addTriangle(vtkCellArray& triangles, const std::array<vtkIdType, 3>& ids)
{
    triangles.InsertNextCell(3, ids.data());
}

void addTubeTriangles(vtkCellArray& triangles)
{
    for (int around = 0; around < kPointsAround; ++around)
    {
        for (int ring = 0; ring + 1 < kRings; ++ring)
        {
            const vtkIdType corner = pointId(ring, around);
            const vtkIdType opposite = pointId(ring + 1, around + 1);
            addTriangle(triangles, {corner, opposite, pointId(ring, around + 1)});
            addTriangle(triangles, {corner, pointId(ring + 1, around), opposite});
        }

        const int last = kRings - 1;
        addTriangle(triangles, {kFirstCapId, pointId(0, around), pointId(0, around + 1)});
        addTriangle(triangles, {kFirstCapId + 1, pointId(last, around + 1), pointId(last, around)});
    }
}

vtkNew<vtkPolyData> makeTube(unsigned seed)
{
    vtkNew<vtkPoints> points;
    points->SetDataTypeToDouble();
    addTubePoints(*points, seed);

    vtkNew<vtkCellArray> triangles;
    addTubeTriangles(*triangles);

    vtkNew<vtkPolyData> tube;
    tube->SetPoints(points);
    tube->SetPolys(triangles);
    return tube;
}

/// Finds the centreline between the two ends. The result belongs to the filter.
vtkPolyData& findCentreline(vtkvmtkPolyDataCenterlines& filter, vtkPolyData& tube)
{
    vtkNew<vtkIdList> capIds;
    capIds->InsertNextId(kFirstCapId);
    capIds->InsertNextId(kFirstCapId + 1);

    // The source and target are positions in the list of caps.
    vtkNew<vtkIdList> source;
    source->InsertNextId(0);
    vtkNew<vtkIdList> target;
    target->InsertNextId(1);

    filter.SetInputData(&tube);
    filter.SetCapCenterIds(capIds);
    filter.SetSourceSeedIds(source);
    filter.SetTargetSeedIds(target);
    filter.SetRadiusArrayName("RadiusMm");
    filter.CenterlineResamplingOn();
    filter.SetResamplingStepLength(0.25);
    filter.Update();
    return *filter.GetOutput();
}

/// The largest errors over the middle 80% of the tube, and how much of the tube was checked.
struct Errors
{
    double distanceMm = 0.0;
    double radiusMm = 0.0;
    double firstPart = 1.0;
    double lastPart = 0.0;
    int count = 0;
};

Errors measureErrors(vtkPolyData& centreline)
{
    Errors errors;
    auto* radii = centreline.GetPointData()->GetArray("RadiusMm");

    for (vtkIdType id = 0; id < centreline.GetNumberOfPoints(); ++id)
    {
        std::array<double, 3> point{};
        centreline.GetPoint(id, point.data());
        const double part = std::atan2(point[1], point[0]) / kBendAngle;

        if (part < 0.1 || part > 0.9)
            continue;

        const double offsetMm = std::hypot(point[0], point[1]) - kBendRadiusMm;
        const double radiusErrorMm = std::abs(radii->GetTuple1(id) - kTubeRadiusMm);
        errors.distanceMm = std::max(errors.distanceMm, std::hypot(offsetMm, point[2]));
        errors.radiusMm = std::max(errors.radiusMm, radiusErrorMm);
        errors.firstPart = std::min(errors.firstPart, part);
        errors.lastPart = std::max(errors.lastPart, part);
        ++errors.count;
    }

    return errors;
}

/// Runs each test on several surfaces, so that one lucky surface cannot hide a problem.
class VmtkTube : public testing::TestWithParam<unsigned>
{
};

} // namespace

// The limits were agreed before the first run. See docs/decisions/0016.
TEST_P(VmtkTube, HasAnAccurateCentreline)
{
    const auto tube = makeTube(GetParam());
    const vtkNew<vtkvmtkPolyDataCenterlines> filter;
    auto& centreline = findCentreline(*filter, *tube);
    ASSERT_EQ(centreline.GetNumberOfCells(), 1);

    const Errors errors = measureErrors(centreline);
    RecordProperty("LargestDistanceMm", std::to_string(errors.distanceMm));
    RecordProperty("LargestRadiusErrorMm", std::to_string(errors.radiusMm));

    // The middle 80% is 25 mm long, with a point about every 0.25 mm.
    EXPECT_GT(errors.count, 90);
    EXPECT_LT(errors.firstPart, 0.12);
    EXPECT_GT(errors.lastPart, 0.88);
    EXPECT_LE(errors.distanceMm, 0.1);
    EXPECT_LE(errors.radiusMm, 0.05 * kTubeRadiusMm);
}

INSTANTIATE_TEST_SUITE_P(Surfaces, VmtkTube, testing::Range(1U, 6U));
