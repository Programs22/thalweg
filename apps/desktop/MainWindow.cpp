// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include "MainWindow.h"

#include <thalweg/Version.h>

#include <QVTKOpenGLNativeWidget.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkNew.h>
#include <vtkRenderer.h>

#include <QLabel>
#include <QStatusBar>
#include <QString>
#include <memory>
#include <string_view>

namespace thalweg::desktop
{

namespace
{

constexpr int kStartWidthPixels = 1200;
constexpr int kStartHeightPixels = 800;

QString toQString(std::string_view text)
{
    return QString::fromUtf8(text.data(), static_cast<qsizetype>(text.size()));
}

} // namespace

MainWindow::MainWindow()
{
    setWindowTitle("Thalweg " + toQString(version()));
    resize(kStartWidthPixels, kStartHeightPixels);
    addView();
    addResearchNotice();
}

void MainWindow::addView()
{
    const vtkNew<vtkRenderer> renderer;
    renderer->SetBackground(0.1, 0.1, 0.15);

    const vtkNew<vtkGenericOpenGLRenderWindow> renderWindow;
    renderWindow->AddRenderer(renderer);

    auto view = std::make_unique<QVTKOpenGLNativeWidget>();
    view->setRenderWindow(renderWindow.Get());

    // The window deletes the view.
    setCentralWidget(view.release());
}

void MainWindow::addResearchNotice()
{
    auto notice = std::make_unique<QLabel>(toQString(researchNotice()));

    // Permanent, so that status messages never hide it. The status bar deletes it.
    statusBar()->addPermanentWidget(notice.release());
}

} // namespace thalweg::desktop
