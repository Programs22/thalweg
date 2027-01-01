// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include "MainWindow.h"

#include <QVTKOpenGLNativeWidget.h>

#include <QApplication>
#include <QSurfaceFormat>

int main(int argc, char* argv[])
{
    // VTK needs this OpenGL format, and Qt reads it when the application starts.
    QSurfaceFormat::setDefaultFormat(QVTKOpenGLNativeWidget::defaultFormat());
    const QApplication application(argc, argv);

    thalweg::desktop::MainWindow window;
    window.show();
    return QApplication::exec();
}
