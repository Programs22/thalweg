// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include <thalweg/Version.h>

#include <gtest/gtest.h>

TEST(Version, MatchesTheProjectVersion)
{
    EXPECT_EQ(thalweg::version(), THALWEG_EXPECTED_VERSION);
}

TEST(ResearchNotice, SaysResearchUseOnly)
{
    EXPECT_EQ(thalweg::researchNotice(), "Research use only");
}
