#pragma once
// ============================================================================
// MainWindow.h
// The user interface. All scheduling work is done by SchedulingAlgorithms.cpp.
// ============================================================================
#include <QMainWindow>
#include <vector>

#include "Process.h"

class GanttChartWidget;
class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QStackedWidget;
class QTableWidget;
class QWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void showSimulator();
    void showWelcome();
    void onAlgorithmChanged();
    void onAddProcess();
    void onRemoveProcess();
    void onClearProcesses();
    void onProcessCellEdited(int row, int column);
    void onRunSimulation();

private:
    // --- UI construction (each function builds one part of the window) ---
    QWidget* buildHeader();
    QWidget* buildFooter();
    QWidget* buildWelcomePage();
    QWidget* buildSimulatorPage();
    QWidget* buildInputCard();
    QWidget* buildResultsCard();
    QWidget* buildGanttCard();

    // --- helpers ---
    Algorithm currentAlgorithm() const;
    bool algorithmUsesPriority() const;
    bool algorithmUsesQuantum() const;
    QString suggestProcessName() const;
    void refreshProcessTable();
    void clearResults();
    void showResult(const ScheduleResult& result);

    // --- data ---
    std::vector<Process> m_processes;     // what the user entered (input order)

    // --- widgets ---
    QStackedWidget* m_stack = nullptr;
    QPushButton* m_backButton = nullptr;

    QComboBox* m_algorithmCombo = nullptr;
    QWidget* m_quantumBox = nullptr;
    QSpinBox* m_quantumSpin = nullptr;
    QLineEdit* m_nameEdit = nullptr;
    QSpinBox* m_atSpin = nullptr;
    QSpinBox* m_btSpin = nullptr;
    QLabel* m_priorityLabel = nullptr;
    QSpinBox* m_prioritySpin = nullptr;
    QTableWidget* m_processTable = nullptr;

    QLabel* m_resultsTitle = nullptr;
    QTableWidget* m_resultsTable = nullptr;
    QLabel* m_avgTatValue = nullptr;
    QLabel* m_avgWtValue = nullptr;
    QLabel* m_noteLabel = nullptr;
    GanttChartWidget* m_gantt = nullptr;
};
