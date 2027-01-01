// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#pragma once

#include <QMainWindow>

namespace thalweg::desktop
{

/// The main window: a 3D view, with the research notice always shown below it.
class MainWindow : public QMainWindow
{
public:
    MainWindow();

private:
    void addView();
    void addResearchNotice();
};

} // namespace thalweg::desktop
