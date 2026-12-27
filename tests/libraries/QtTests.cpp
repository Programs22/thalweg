// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include <QVTKOpenGLNativeWidget.h>
#include <gtest/gtest.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkNew.h>

#include <QApplication>

// The window is never shown, because automated tests have no screen.
TEST(Qt, WidgetHoldsAVtkRenderWindow)
{
    int argumentCount = 1;
    char programName[] = "thalweg_tests";
    char* arguments[] = {programName, nullptr};
    const QApplication application(argumentCount, arguments);

    const vtkNew<vtkGenericOpenGLRenderWindow> window;
    QVTKOpenGLNativeWidget widget;
    widget.setRenderWindow(window);

    EXPECT_EQ(widget.renderWindow(), window.Get());
}
