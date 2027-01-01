// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include <thalweg/Version.h>

#include <MainWindow.h>
#include <QVTKOpenGLNativeWidget.h>
#include <gtest/gtest.h>
#include <vtkRenderWindow.h>
#include <vtkRenderer.h>
#include <vtkRendererCollection.h>

#include <QApplication>
#include <QLabel>
#include <QStatusBar>

using thalweg::desktop::MainWindow;

namespace
{

/// Starts Qt for each test. The window is never shown, because automated tests have no screen.
class MainWindowTest : public testing::Test
{
private:
    int argumentCount_ = 1;
    char programName_[22] = "thalweg_desktop_tests";
    char* arguments_[2] = {programName_, nullptr};
    QApplication application_{argumentCount_, arguments_};
};

} // namespace

TEST_F(MainWindowTest, ShowsTheResearchNotice)
{
    const MainWindow window;
    const auto* label = window.statusBar()->findChild<QLabel*>();

    ASSERT_NE(label, nullptr);
    EXPECT_EQ(label->text().toStdString(), thalweg::researchNotice());
}

TEST_F(MainWindowTest, KeepsTheNoticeBesideAStatusMessage)
{
    const MainWindow window;
    window.statusBar()->showMessage("Busy");

    EXPECT_FALSE(window.statusBar()->findChild<QLabel*>()->isHidden());
}

TEST_F(MainWindowTest, StartsWithAnEmptyView)
{
    const MainWindow window;
    const auto* view = dynamic_cast<QVTKOpenGLNativeWidget*>(window.centralWidget());
    ASSERT_NE(view, nullptr);

    auto* renderers = view->renderWindow()->GetRenderers();
    ASSERT_EQ(renderers->GetNumberOfItems(), 1);
    EXPECT_EQ(renderers->GetFirstRenderer()->VisibleActorCount(), 0);
}
