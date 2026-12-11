

#include "MainWindow.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QIntValidator>
#include <QMessageBox>
#include <QChart>
#include <QPainter>

// Constructor
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Qt Assessment Application");
    resize(900, 600);

    tabs = new QTabWidget(this);
    setCentralWidget(tabs);

    createInputTab();
    createChartTab();
}

// Create the first tab with six input fields
void MainWindow::createInputTab()
{
    QWidget *inputTab = new QWidget();

    QVBoxLayout *mainLayout = new QVBoxLayout(inputTab);

    QLabel *title = new QLabel("Enter Values (0 - 50)");
    mainLayout->addWidget(title);

    QFormLayout *formLayout = new QFormLayout();

    for (int i = 0; i < 6; i++)
    {
        inputFields[i] = new QLineEdit();

        inputFields[i]->setValidator(
            new QIntValidator(0, 50, inputFields[i])
        );

        formLayout->addRow(
            "Input " + QString::number(i + 1),
            inputFields[i]
        );
    }

    mainLayout->addLayout(formLayout);

    plotButton = new QPushButton("Plot");
    clearButton = new QPushButton("Clear");

    QHBoxLayout *buttonLayout = new QHBoxLayout();

    buttonLayout->addWidget(plotButton);
    buttonLayout->addWidget(clearButton);

    mainLayout->addLayout(buttonLayout);

    tabs->addTab(inputTab, "Input");

    connect(plotButton, &QPushButton::clicked,
            this, &MainWindow::plotValues);

    connect(clearButton, &QPushButton::clicked,
            this, &MainWindow::clearValues);
}

// Create the second tab with the chart and navigation
void MainWindow::createChartTab()
{
    QWidget *chartTab = new QWidget();

    QVBoxLayout *mainLayout = new QVBoxLayout(chartTab);

    series = new QLineSeries();
    // display a marker at every data point
    series->setPointsVisible(true);

    QChart *chart = new QChart();

    chart->addSeries(series);
    chart->setTitle("Input Values Chart");

    QValueAxis *axisX = new QValueAxis();
    QValueAxis *axisY = new QValueAxis();

    axisX->setTitleText("Input Field Number");
    axisY->setTitleText("Input Value");

    axisX->setRange(1, 6);
    axisY->setRange(0, 50);

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    series->attachAxis(axisX);
    series->attachAxis(axisY);

    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    mainLayout->addWidget(chartView);

    previousButton = new QPushButton("Previous");
    nextButton = new QPushButton("Next");

    QHBoxLayout *navigationLayout = new QHBoxLayout();

    navigationLayout->addWidget(previousButton);
    navigationLayout->addWidget(nextButton);

    mainLayout->addLayout(navigationLayout);

    selectedValueField = new QLineEdit();
    selectedValueField->setReadOnly(true);

    mainLayout->addWidget(
        new QLabel("Selected Point Value:")
    );

    mainLayout->addWidget(selectedValueField);

    tabs->addTab(chartTab, "Chart");

    connect(previousButton, &QPushButton::clicked,
            this, [this]() {
        if (currentIndex > 0)
        {
            currentIndex--;
            updateSelectedValue();
            updateNavigation();
        }
    });

    connect(nextButton, &QPushButton::clicked,
            this, [this]() {
        if (currentIndex < 5)
        {
            currentIndex++;
            updateSelectedValue();
            updateNavigation();
        }
    });

    updateNavigation();
}

// Plot the six input values
void MainWindow::plotValues()
{
    int values[6];

    for (int i = 0; i < 6; i++)
    {
        QString text = inputFields[i]->text();

        if (text.isEmpty())
        {
            QMessageBox::warning(
                this,
                "Invalid Input",
                "Please enter a value in all six fields."
            );

            return;
        }

        values[i] = text.toInt();
    }

    series->clear();

    for (int i = 0; i < 6; i++)
    {
        series->append(i + 1, values[i]);
    }

    currentIndex = 0;

    updateSelectedValue();
    updateNavigation();

    tabs->setCurrentIndex(1);
}

// Clear all input fields and chart values
void MainWindow::clearValues()
{
    for (int i = 0; i < 6; i++)
    {
        inputFields[i]->clear();
    }

    series->clear();

    selectedValueField->clear();

    currentIndex = 0;

    updateNavigation();

    tabs->setCurrentIndex(0);
}

// Display the selected data point value
void MainWindow::updateSelectedValue()
{
    if (series->count() == 0)
    {
        selectedValueField->clear();
        return;
    }

    QPointF point = series->at(currentIndex);

    selectedValueField->setText(
        QString::number(point.y())
    );
}

// Enable or disable navigation buttons
void MainWindow::updateNavigation()
{
    bool hasData = (series->count() > 0);

    previousButton->setEnabled(
        hasData && currentIndex > 0
    );

    nextButton->setEnabled(
        hasData && currentIndex < series->count() - 1
    );
}
