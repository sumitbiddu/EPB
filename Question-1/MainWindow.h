

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QChartView>
#include <QLineSeries>
#include <QValueAxis>

class MainWindow : public QMainWindow
{
    

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    // Main application tabs
    QTabWidget *tabs;

    // Six input fields
    QLineEdit *inputFields[6];

    // Input tab buttons
    QPushButton *plotButton;
    QPushButton *clearButton;

    // Chart components
    QChartView *chartView;
    QLineSeries *series;

    // Chart navigation
    QPushButton *previousButton;
    QPushButton *nextButton;

    // Selected point value
    QLineEdit *selectedValueField;

    // Current selected data point
    int currentIndex = 0;

    // Create application tabs
    void createInputTab();
    void createChartTab();

    // Application functionality
    void plotValues();
    void clearValues();
    void updateSelectedValue();
    void updateNavigation();
};

#endif
