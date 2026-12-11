// ============================================================================
// MainWindow.cpp
// ============================================================================
#include "MainWindow.h"

#include "ArrowComboBox.h"
#include "CardFrame.h"
#include "GanttChartWidget.h"
#include "SchedulingAlgorithms.h"

#include <QComboBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTableWidget>
#include <QVBoxLayout>

namespace {

constexpr int kMaxValue = 9999;       // upper limit for AT, BT, priority, quantum
constexpr int kMaxProcesses = 50;
constexpr int kMaxNameLength = 12;

// Columns of the process (input) table
enum InputColumn { ColName = 0, ColAT, ColBT, ColPriority, InputColumnCount };
// Columns of the results table
enum ResultColumn { ResName = 0, ResAT, ResBT, ResPriority, ResCT, ResTAT, ResWT, ResColumnCount };

QLabel* makeLabel(const QString& text, const char* objectName) {
    auto* label = new QLabel(text);
    label->setObjectName(objectName);
    return label;
}

QTableWidgetItem* makeCenteredItem(const QString& text, bool editable) {
    auto* item = new QTableWidgetItem(text);
    item->setTextAlignment(Qt::AlignCenter);
    Qt::ItemFlags flags = Qt::ItemIsEnabled | Qt::ItemIsSelectable;
    if (editable) flags |= Qt::ItemIsEditable;
    item->setFlags(flags);
    return item;
}

// A coloured "chip" with a caption underneath (home page).
QWidget* makeChip(const QString& text, const QString& caption, const QString& background, const QString& foreground) {
    auto* box = new QWidget;
    auto* layout = new QVBoxLayout(box);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(6);

    auto* chip = new QLabel(text);
    chip->setAlignment(Qt::AlignCenter);
    chip->setStyleSheet(QString("background-color: %1; color: %2; border-radius: 10px; padding: 12px 14px;"
                                "font-family: Consolas; font-size: 15pt; font-weight: bold;")
                            .arg(background, foreground));
    auto* captionLabel = makeLabel(caption, "chipCaption");
    captionLabel->setAlignment(Qt::AlignCenter);
    captionLabel->setWordWrap(true);

    layout->addWidget(chip);
    layout->addWidget(captionLabel);
    return box;
}

} // namespace

// ============================================================================
// Construction
// ============================================================================
MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("CPU Scheduling Simulator");
    resize(1320, 840);
    setMinimumSize(1120, 740);

    auto* root = new QWidget;
    root->setObjectName("centralRoot");
    setCentralWidget(root);

    auto* layout = new QVBoxLayout(root);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    layout->addWidget(buildHeader());

    m_stack = new QStackedWidget;
    m_stack->addWidget(buildWelcomePage());     // index 0
    m_stack->addWidget(buildSimulatorPage());   // index 1
    layout->addWidget(m_stack, 1);

    layout->addWidget(buildFooter());

    onAlgorithmChanged();                       // show/hide Priority and Quantum fields
    m_nameEdit->setText(suggestProcessName());
}

QWidget* MainWindow::buildHeader() {
    auto* bar = new QFrame;
    bar->setObjectName("headerBar");
    bar->setFixedHeight(68);

    auto* layout = new QHBoxLayout(bar);
    layout->setContentsMargins(36, 0, 28, 0);
    layout->setSpacing(18);

    layout->addWidget(makeLabel("CPU SIM", "brand"));
    layout->addWidget(makeLabel("CPU Scheduling Simulator", "headerTitle"));
    layout->addStretch(1);

    m_backButton = new QPushButton("Back to Home");
    m_backButton->setObjectName("headerButton");
    m_backButton->setCursor(Qt::PointingHandCursor);
    m_backButton->setVisible(false);
    connect(m_backButton, &QPushButton::clicked, this, &MainWindow::showWelcome);
    layout->addWidget(m_backButton);
    return bar;
}

QWidget* MainWindow::buildFooter() {
    auto* footer = makeLabel("Smaller priority number means higher priority. "
                             "The Gantt chart starts at the first arrival time.", "footer");
    footer->setAlignment(Qt::AlignCenter);
    return footer;
}

QWidget* MainWindow::buildWelcomePage() {
    auto* page = new QWidget;
    auto* outer = new QHBoxLayout(page);
    outer->setContentsMargins(40, 30, 40, 20);

    auto* content = new QWidget;
    content->setMaximumWidth(1000);
    auto* layout = new QVBoxLayout(content);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(18);
    layout->addStretch(1);

    layout->addWidget(makeLabel("CPU Scheduling Simulator", "heroTitle"));

    auto* description = makeLabel("Pick a scheduling algorithm, enter your processes, and see the completion, "
                                  "turnaround and waiting times together with a visual Gantt chart.", "heroText");
    description->setWordWrap(true);
    layout->addWidget(description);

    auto* startButton = new QPushButton("Start simulating");
    startButton->setObjectName("heroButton");
    startButton->setFixedSize(240, 54);
    startButton->setCursor(Qt::PointingHandCursor);
    connect(startButton, &QPushButton::clicked, this, &MainWindow::showSimulator);
    layout->addWidget(startButton, 0, Qt::AlignLeft);
    layout->addSpacing(10);

    // Card listing the six algorithms
    auto* card = new CardFrame;
    auto* cardLayout = card->createLayout(14);
    cardLayout->addWidget(makeLabel("Supported algorithms", "sectionTitle"));

    auto* chips = new QHBoxLayout;
    chips->setSpacing(12);
    chips->addWidget(makeChip("FCFS", "First Come First Served", "#105B57", "#FAF8EF"));
    chips->addWidget(makeChip("SJF", "Shortest Job First", "#31958B", "#FFFFFF"));
    chips->addWidget(makeChip("SRTF", "Shortest Remaining Time First", "#C9A13B", "#1F3B39"));
    chips->addWidget(makeChip("PRIO-NP", "Priority, Non-Preemptive", "#E3C879", "#1F3B39"));
    chips->addWidget(makeChip("PRIO-P", "Priority, Preemptive", "#5B3A29", "#FAF8EF"));
    chips->addWidget(makeChip("RR", "Round Robin", "#A9C7C1", "#1F3B39"));
    cardLayout->addLayout(chips);
    layout->addWidget(card);

    layout->addStretch(2);

    outer->addStretch(1);
    outer->addWidget(content, 100);
    outer->addStretch(1);
    return page;
}

QWidget* MainWindow::buildSimulatorPage() {
    auto* page = new QWidget;
    auto* layout = new QHBoxLayout(page);
    layout->setContentsMargins(14, 10, 14, 6);
    layout->setSpacing(0);

    layout->addWidget(buildInputCard(), 4);

    auto* right = new QVBoxLayout;
    right->setSpacing(0);
    right->addWidget(buildResultsCard(), 1);
    right->addWidget(buildGanttCard(), 0);
    layout->addLayout(right, 7);
    return page;
}

QWidget* MainWindow::buildInputCard() {
    auto* card = new CardFrame;
    auto* layout = card->createLayout(6);

    // --- algorithm ---
    layout->addWidget(makeLabel("Algorithm", "sectionTitle"));
    m_algorithmCombo = new ArrowComboBox;
    m_algorithmCombo->addItem("FCFS (First Come First Served)", int(Algorithm::FCFS));
    m_algorithmCombo->addItem("SJF (Non-Preemptive)", int(Algorithm::SJF));
    m_algorithmCombo->addItem("SRTF (Preemptive)", int(Algorithm::SRTF));
    m_algorithmCombo->addItem("Priority (Non-Preemptive)", int(Algorithm::PriorityNonPreemptive));
    m_algorithmCombo->addItem("Priority (Preemptive)", int(Algorithm::PriorityPreemptive));
    m_algorithmCombo->addItem("Round Robin", int(Algorithm::RoundRobin));
    connect(m_algorithmCombo, &QComboBox::currentIndexChanged, this, &MainWindow::onAlgorithmChanged);
    layout->addWidget(m_algorithmCombo);

    // --- time quantum (Round Robin only) ---
    m_quantumBox = new QWidget;
    auto* quantumLayout = new QVBoxLayout(m_quantumBox);
    quantumLayout->setContentsMargins(0, 4, 0, 0);
    quantumLayout->setSpacing(4);
    quantumLayout->addWidget(makeLabel("Time Quantum", "fieldLabel"));
    m_quantumSpin = new QSpinBox;
    m_quantumSpin->setRange(1, kMaxValue);
    m_quantumSpin->setValue(2);
    m_quantumSpin->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_quantumSpin->setToolTip("Time slice given to each process (whole number, at least 1).");
    quantumLayout->addWidget(m_quantumSpin);
    layout->addWidget(m_quantumBox);

    // --- add a process ---
    layout->addSpacing(8);
    layout->addWidget(makeLabel("Add a process", "sectionTitle"));

    auto* grid = new QGridLayout;
    grid->setHorizontalSpacing(12);
    grid->setVerticalSpacing(4);

    m_nameEdit = new QLineEdit;
    m_nameEdit->setMaxLength(kMaxNameLength);
    m_nameEdit->setPlaceholderText("e.g. P1");
    connect(m_nameEdit, &QLineEdit::returnPressed, this, &MainWindow::onAddProcess);

    m_atSpin = new QSpinBox;
    m_atSpin->setRange(0, kMaxValue);
    m_atSpin->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_atSpin->setToolTip("Arrival time: a whole number, 0 or more.");

    m_btSpin = new QSpinBox;
    m_btSpin->setRange(1, kMaxValue);
    m_btSpin->setValue(1);
    m_btSpin->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_btSpin->setToolTip("Burst time: a whole number, 1 or more.");

    m_priorityLabel = makeLabel("Priority (smaller = higher)", "fieldLabel");
    m_prioritySpin = new QSpinBox;
    m_prioritySpin->setRange(0, kMaxValue);
    m_prioritySpin->setValue(1);
    m_prioritySpin->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_prioritySpin->setToolTip("Priority: a whole number, 0 or more. A smaller number means a higher priority.");

    grid->addWidget(makeLabel("Process name", "fieldLabel"), 0, 0);
    grid->addWidget(makeLabel("Arrival time (AT)", "fieldLabel"), 0, 1);
    grid->addWidget(m_nameEdit, 1, 0);
    grid->addWidget(m_atSpin, 1, 1);
    grid->addWidget(makeLabel("Burst time (BT)", "fieldLabel"), 2, 0);
    grid->addWidget(m_priorityLabel, 2, 1);
    grid->addWidget(m_btSpin, 3, 0);
    grid->addWidget(m_prioritySpin, 3, 1);
    layout->addLayout(grid);

    auto* addButton = new QPushButton("Add Process");
    addButton->setCursor(Qt::PointingHandCursor);
    connect(addButton, &QPushButton::clicked, this, &MainWindow::onAddProcess);
    layout->addSpacing(4);
    layout->addWidget(addButton);

    // --- process list ---
    layout->addSpacing(8);
    layout->addWidget(makeLabel("Process list", "sectionTitle"));

    m_processTable = new QTableWidget(0, InputColumnCount);
    m_processTable->setHorizontalHeaderLabels({"Process", "AT", "BT", "Priority"});
    m_processTable->verticalHeader()->setVisible(false);
    m_processTable->verticalHeader()->setDefaultSectionSize(34);
    m_processTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_processTable->setAlternatingRowColors(true);
    m_processTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_processTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_processTable->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    m_processTable->setMinimumHeight(130);
    connect(m_processTable, &QTableWidget::cellChanged, this, &MainWindow::onProcessCellEdited);
    layout->addWidget(m_processTable, 1);

    layout->addWidget(makeLabel("Tip: double-click AT, BT or Priority to edit a value.", "hint"));

    auto* buttons = new QHBoxLayout;
    buttons->setSpacing(10);
    auto* removeButton = new QPushButton("Remove Selected");
    removeButton->setObjectName("secondaryButton");
    removeButton->setCursor(Qt::PointingHandCursor);
    connect(removeButton, &QPushButton::clicked, this, &MainWindow::onRemoveProcess);
    auto* clearButton = new QPushButton("Clear All");
    clearButton->setObjectName("secondaryButton");
    clearButton->setCursor(Qt::PointingHandCursor);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::onClearProcesses);
    buttons->addWidget(removeButton);
    buttons->addWidget(clearButton);
    layout->addLayout(buttons);

    // --- run ---
    layout->addSpacing(6);
    auto* runButton = new QPushButton("Run Simulation");
    runButton->setObjectName("runButton");
    runButton->setFixedHeight(50);
    runButton->setCursor(Qt::PointingHandCursor);
    connect(runButton, &QPushButton::clicked, this, &MainWindow::onRunSimulation);
    layout->addWidget(runButton);

    return card;
}

QWidget* MainWindow::buildResultsCard() {
    auto* card = new CardFrame;
    auto* layout = card->createLayout(10);

    m_resultsTitle = makeLabel("Results", "sectionTitle");
    layout->addWidget(m_resultsTitle);

    m_resultsTable = new QTableWidget(0, ResColumnCount);
    m_resultsTable->setHorizontalHeaderLabels({"Process", "AT", "BT", "Priority", "CT", "TAT", "WT"});
    m_resultsTable->setColumnHidden(ResPriority, true);
    m_resultsTable->verticalHeader()->setVisible(false);
    m_resultsTable->verticalHeader()->setDefaultSectionSize(34);
    m_resultsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_resultsTable->setAlternatingRowColors(true);
    m_resultsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_resultsTable->setSelectionMode(QAbstractItemView::NoSelection);
    m_resultsTable->setMinimumHeight(150);
    layout->addWidget(m_resultsTable, 1);

    // Average cards (dark teal with gold border so they are easy to notice)
    auto makeStatCard = [](const QString& title, QLabel*& valueLabel) {
        auto* frame = new QFrame;
        frame->setObjectName("statCard");
        auto* l = new QVBoxLayout(frame);
        l->setContentsMargins(18, 10, 18, 10);
        l->setSpacing(0);
        l->addWidget(makeLabel(title, "statTitle"));
        valueLabel = makeLabel("--", "statValue");
        l->addWidget(valueLabel);
        return frame;
    };

    auto* stats = new QHBoxLayout;
    stats->setSpacing(14);
    stats->addWidget(makeStatCard("Average Turnaround Time", m_avgTatValue));
    stats->addWidget(makeStatCard("Average Waiting Time", m_avgWtValue));
    layout->addLayout(stats);

    m_noteLabel = makeLabel("", "hint");
    m_noteLabel->setWordWrap(true);
    layout->addWidget(m_noteLabel);

    return card;
}

QWidget* MainWindow::buildGanttCard() {
    auto* card = new CardFrame;
    auto* layout = card->createLayout(8);
    layout->addWidget(makeLabel("Gantt Chart", "sectionTitle"));

    m_gantt = new GanttChartWidget;

    auto* scroll = new QScrollArea;
    scroll->setObjectName("ganttScroll");
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setFixedHeight(GanttChartWidget::kChartHeight + 24);
    scroll->setWidget(m_gantt);
    scroll->viewport()->setAutoFillBackground(false);
    m_gantt->setAutoFillBackground(false);      // QScrollArea turns this on; we want it transparent

    layout->addWidget(scroll);
    return card;
}

// ============================================================================
// Navigation
// ============================================================================
void MainWindow::showSimulator() {
    m_stack->setCurrentIndex(1);
    m_backButton->setVisible(true);
}

void MainWindow::showWelcome() {
    m_stack->setCurrentIndex(0);
    m_backButton->setVisible(false);
}

// ============================================================================
// Helpers
// ============================================================================
Algorithm MainWindow::currentAlgorithm() const {
    return static_cast<Algorithm>(m_algorithmCombo->currentData().toInt());
}

bool MainWindow::algorithmUsesPriority() const {
    const Algorithm a = currentAlgorithm();
    return a == Algorithm::PriorityNonPreemptive || a == Algorithm::PriorityPreemptive;
}

bool MainWindow::algorithmUsesQuantum() const {
    return currentAlgorithm() == Algorithm::RoundRobin;
}

QString MainWindow::suggestProcessName() const {
    for (int k = 1; k <= kMaxProcesses + 1; ++k) {
        const QString candidate = "P" + QString::number(k);
        bool used = false;
        for (const Process& pr : m_processes) {
            if (QString::fromStdString(pr.p).compare(candidate, Qt::CaseInsensitive) == 0) used = true;
        }
        if (!used) return candidate;
    }
    return "P";
}

void MainWindow::refreshProcessTable() {
    QSignalBlocker blocker(m_processTable);     // do not fire cellChanged while filling
    m_processTable->setRowCount(int(m_processes.size()));
    for (int row = 0; row < int(m_processes.size()); ++row) {
        const Process& pr = m_processes[row];
        m_processTable->setItem(row, ColName, makeCenteredItem(QString::fromStdString(pr.p), false));
        m_processTable->setItem(row, ColAT, makeCenteredItem(QString::number(pr.AT), true));
        m_processTable->setItem(row, ColBT, makeCenteredItem(QString::number(pr.BT), true));
        m_processTable->setItem(row, ColPriority, makeCenteredItem(QString::number(pr.Priority), true));
    }
}

void MainWindow::clearResults() {
    m_resultsTitle->setText("Results");
    m_resultsTable->setRowCount(0);
    m_avgTatValue->setText("--");
    m_avgWtValue->setText("--");
    m_noteLabel->clear();
    m_gantt->clear();
}

// ============================================================================
// Slots
// ============================================================================
void MainWindow::onAlgorithmChanged() {
    const bool usesPriority = algorithmUsesPriority();
    m_priorityLabel->setVisible(usesPriority);
    m_prioritySpin->setVisible(usesPriority);
    m_quantumBox->setVisible(algorithmUsesQuantum());
    m_processTable->setColumnHidden(ColPriority, !usesPriority);
    clearResults();
}

void MainWindow::onAddProcess() {
    const QString name = m_nameEdit->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Missing name", "Please enter a process name.");
        m_nameEdit->setFocus();
        return;
    }
    for (const Process& pr : m_processes) {
        if (QString::fromStdString(pr.p).compare(name, Qt::CaseInsensitive) == 0) {
            QMessageBox::warning(this, "Duplicate name",
                                 QString("A process named \"%1\" already exists. Please choose another name.").arg(name));
            m_nameEdit->setFocus();
            return;
        }
    }
    if (int(m_processes.size()) >= kMaxProcesses) {
        QMessageBox::warning(this, "Too many processes",
                             QString("You can add at most %1 processes.").arg(kMaxProcesses));
        return;
    }

    Process pr;
    pr.p = name.toStdString();
    pr.AT = m_atSpin->value();
    pr.BT = m_btSpin->value();
    pr.Priority = m_prioritySpin->value();
    pr.remainingTime = pr.BT;
    m_processes.push_back(pr);

    refreshProcessTable();
    m_processTable->scrollToBottom();
    clearResults();

    m_nameEdit->setText(suggestProcessName());
    m_nameEdit->setFocus();
    m_nameEdit->selectAll();
}

void MainWindow::onRemoveProcess() {
    const int row = m_processTable->currentRow();
    if (row < 0 || row >= int(m_processes.size())) {
        QMessageBox::information(this, "No selection", "Please select a process in the list first.");
        return;
    }
    m_processes.erase(m_processes.begin() + row);
    refreshProcessTable();
    clearResults();
    m_nameEdit->setText(suggestProcessName());
}

void MainWindow::onClearProcesses() {
    if (m_processes.empty()) return;
    const auto answer = QMessageBox::question(this, "Clear all processes",
                                              "Remove all processes from the list?");
    if (answer != QMessageBox::Yes) return;
    m_processes.clear();
    refreshProcessTable();
    clearResults();
    m_nameEdit->setText(suggestProcessName());
}

// Called when the user edits AT / BT / Priority directly in the process table.
void MainWindow::onProcessCellEdited(int row, int column) {
    if (row < 0 || row >= int(m_processes.size())) return;
    if (column != ColAT && column != ColBT && column != ColPriority) return;

    QTableWidgetItem* item = m_processTable->item(row, column);
    if (!item) return;

    Process& pr = m_processes[row];
    int& target = (column == ColAT) ? pr.AT : (column == ColBT) ? pr.BT : pr.Priority;
    const int minValue = (column == ColBT) ? 1 : 0;

    bool ok = false;
    const int value = item->text().trimmed().toInt(&ok);
    if (ok && value >= minValue && value <= kMaxValue) {
        target = value;
        pr.remainingTime = pr.BT;
        clearResults();
    } else {
        QMessageBox::warning(this, "Invalid value",
                             QString("Please enter a whole number between %1 and %2.").arg(minValue).arg(kMaxValue));
    }

    QSignalBlocker blocker(m_processTable);     // show the accepted (or the old) value
    item->setText(QString::number(target));
}

void MainWindow::onRunSimulation() {
    // ---- 1. validate ----
    if (m_processes.empty()) {
        QMessageBox::warning(this, "No processes", "Please add at least one process before running the simulation.");
        return;
    }

    int timeQuantum = 0;
    if (algorithmUsesQuantum()) {
        timeQuantum = m_quantumSpin->value();
        if (timeQuantum <= 0) {
            QMessageBox::warning(this, "Invalid time quantum", "The time quantum must be a whole number of at least 1.");
            return;
        }
    }

    for (const Process& pr : m_processes) {
        const QString name = QString::fromStdString(pr.p);
        if (pr.AT < 0) {
            QMessageBox::warning(this, "Invalid input", QString("%1: arrival time cannot be negative.").arg(name));
            return;
        }
        if (pr.BT <= 0) {
            QMessageBox::warning(this, "Invalid input", QString("%1: burst time must be at least 1.").arg(name));
            return;
        }
        if (algorithmUsesPriority() && pr.Priority < 0) {
            QMessageBox::warning(this, "Invalid input", QString("%1: priority cannot be negative.").arg(name));
            return;
        }
    }

    // ---- 2. prepare a clean copy for the algorithm ----
    std::vector<Process> input = m_processes;
    for (int i = 0; i < int(input.size()); ++i) {
        input[i].id = i;
        input[i].remainingTime = input[i].BT;
        input[i].CT = input[i].TAT = input[i].WT = 0;
        input[i].completed = false;
    }

    // ---- 3. run the real scheduling logic and show the result ----
    const ScheduleResult result = runAlgorithm(currentAlgorithm(), input, timeQuantum);
    showResult(result);
}

void MainWindow::showResult(const ScheduleResult& result) {
    const bool usesPriority = algorithmUsesPriority();

    m_resultsTitle->setText("Results - " + m_algorithmCombo->currentText());
    m_resultsTable->setColumnHidden(ResPriority, !usesPriority);
    m_resultsTable->setRowCount(int(result.processes.size()));

    QStringList processOrder;
    for (int row = 0; row < int(result.processes.size()); ++row) {
        const Process& pr = result.processes[row];
        const QString name = QString::fromStdString(pr.p);
        processOrder << name;

        m_resultsTable->setItem(row, ResName, makeCenteredItem(name, false));
        m_resultsTable->setItem(row, ResAT, makeCenteredItem(QString::number(pr.AT), false));
        m_resultsTable->setItem(row, ResBT, makeCenteredItem(QString::number(pr.BT), false));
        m_resultsTable->setItem(row, ResPriority, makeCenteredItem(QString::number(pr.Priority), false));
        m_resultsTable->setItem(row, ResCT, makeCenteredItem(QString::number(pr.CT), false));
        m_resultsTable->setItem(row, ResTAT, makeCenteredItem(QString::number(pr.TAT), false));
        m_resultsTable->setItem(row, ResWT, makeCenteredItem(QString::number(pr.WT), false));
    }

    m_avgTatValue->setText(QString::number(result.avgTAT, 'f', 2));
    m_avgWtValue->setText(QString::number(result.avgWT, 'f', 2));

    m_gantt->setData(result.gantt, processOrder);

    if (result.hasIdleGaps) {
        m_noteLabel->setText("Note: the CPU was idle between some processes. Idle time is not drawn as a block; "
                             "the chart leaves a small gap and shows both times instead.");
    } else {
        m_noteLabel->clear();
    }
}
