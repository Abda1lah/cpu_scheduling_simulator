#pragma once
// ============================================================================
// Theme.h
// The whole light theme (QSS). Palette:
//   background #F0EBDD | card #FAF8EF | teal #105B57 | turquoise #31958B
//   gold #C9A13B       | border #DDD3B5
// ============================================================================
#include <QString>

inline QString appStyleSheet() {
    return QStringLiteral(R"QSS(
QMainWindow, QWidget#centralRoot { background-color: #F0EBDD; }
QLabel { color: #1F3B39; background: transparent; }
QToolTip { background-color: #FAF8EF; color: #105B57; border: 1px solid #C9A13B; padding: 4px; }

/* ---------- header / footer ---------- */
QFrame#headerBar { background-color: #105B57; border: none; border-bottom: 4px solid #C9A13B; }
QLabel#brand { color: #E3C879; font-size: 18pt; font-weight: bold; }
QLabel#headerTitle { color: #FAF8EF; font-size: 11pt; font-weight: bold; }
QLabel#footer { color: #5F706E; font-size: 9pt; border-top: 1px solid #D9CFB0; padding: 8px; }
QPushButton#headerButton { background-color: transparent; color: #E3C879; border: 1px solid #C9A13B;
    border-radius: 8px; padding: 6px 16px; font-weight: bold; }
QPushButton#headerButton:hover { background-color: #14706B; }

/* ---------- typography ---------- */
QLabel#heroTitle { color: #105B57; font-size: 30pt; font-weight: bold; }
QLabel#heroText { color: #3B4F4D; font-size: 12pt; }
QLabel#sectionTitle { color: #105B57; font-size: 11pt; font-weight: bold; }
QLabel#fieldLabel { color: #4A5E5C; font-size: 9pt; }
QLabel#chipCaption { color: #5F706E; font-size: 9pt; }
QLabel#hint { color: #6A7B79; font-size: 9pt; }

/* ---------- buttons ---------- */
QPushButton { background-color: #105B57; color: #FAF8EF; border: 2px solid #C9A13B;
    border-radius: 10px; padding: 8px 18px; font-weight: bold; }
QPushButton:hover { background-color: #14706B; }
QPushButton:pressed { background-color: #0C4643; }
QPushButton:disabled { background-color: #B8C7C4; border-color: #D9CFA9; color: #F4F1E6; }
QPushButton#secondaryButton { background-color: #FAF8EF; color: #105B57; }
QPushButton#secondaryButton:hover { background-color: #F3EBCF; }
QPushButton#secondaryButton:pressed { background-color: #E9DFB9; }
QPushButton#heroButton { font-size: 13pt; border-radius: 12px; }
QPushButton#runButton { font-size: 12pt; border-radius: 12px; padding: 10px; }

/* ---------- inputs ---------- */
QLineEdit, QSpinBox, QComboBox { background-color: #FFFDF6; color: #1F3B39; border: 1px solid #D8CCA6;
    border-radius: 8px; padding: 6px 10px; min-height: 22px; selection-background-color: #31958B; }
QLineEdit:focus, QSpinBox:focus, QComboBox:focus { border: 2px solid #C9A13B; }
QComboBox::drop-down { border: none; width: 28px; }
QComboBox QAbstractItemView { background-color: #FAF8EF; color: #1F3B39; border: 1px solid #D8CCA6;
    selection-background-color: #105B57; selection-color: #FAF8EF; outline: 0; }

/* ---------- tables ---------- */
QTableWidget { background-color: #FFFDF6; alternate-background-color: #F6F1E0; border: 1px solid #DDD3B5;
    border-radius: 10px; gridline-color: #E7DFC6; color: #1F3B39; selection-background-color: #CFE3DF;
    selection-color: #105B57; }
QTableWidget::item { padding: 4px; }
QHeaderView { background-color: transparent; }
QHeaderView::section { background-color: #E9E0C4; color: #105B57; padding: 8px 6px; border: none;
    border-bottom: 2px solid #C9A13B; font-weight: bold; }
QTableView QLineEdit { padding: 0px 4px; min-height: 0px; border: 2px solid #C9A13B; border-radius: 4px; }

/* ---------- average cards ---------- */
QFrame#statCard { background-color: #105B57; border: 2px solid #C9A13B; border-radius: 12px; }
QLabel#statTitle { color: #CFE4E0; font-size: 9pt; }
QLabel#statValue { color: #E8CC82; font-size: 24pt; font-weight: bold; }

/* ---------- scroll areas and scroll bars ---------- */
QScrollArea#ganttScroll { background: transparent; border: none; }
QScrollBar:horizontal { background: transparent; height: 12px; margin: 0px; }
QScrollBar::handle:horizontal { background: #C9B98A; border-radius: 5px; min-width: 30px; }
QScrollBar:vertical { background: transparent; width: 12px; margin: 0px; }
QScrollBar::handle:vertical { background: #C9B98A; border-radius: 5px; min-height: 30px; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0px; height: 0px; }
QScrollBar::add-page, QScrollBar::sub-page { background: none; }

/* ---------- message boxes ---------- */
QMessageBox { background-color: #FAF8EF; }
QMessageBox QLabel { color: #1F3B39; font-size: 10pt; }
QMessageBox QPushButton { min-width: 90px; }
)QSS");
}
