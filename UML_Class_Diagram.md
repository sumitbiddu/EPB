
# UML Class Diagram – Qt Assessment Application

## 1. MainWindow Class

The MainWindow class represents the main window of the application.

It inherits from QMainWindow and manages the input tab, chart tab, input fields, buttons, and chart navigation.

```mermaid
classDiagram
    QMainWindow <|-- MainWindow

    class MainWindow {
        -QTabWidget* tabs
        -QLineEdit* inputFields[6]
        -QPushButton* plotButton
        -QPushButton* clearButton
        -QChartView* chartView
        -QLineSeries* series
        -QPushButton* previousButton
        -QPushButton* nextButton
        -QLineEdit* selectedValueField
        -int currentIndex

        +MainWindow(QWidget* parent)
        -createInputTab()
        -createChartTab()
        -plotValues()
        -clearValues()
        -updateSelectedValue()
        -updateNavigation()
    }
```

## 2. Class Description

| Component | Purpose |
|---|---|
| MainWindow | Controls the main application window |
| QTabWidget | Holds the Input and Chart tabs |
| QLineEdit | Provides text input and selected-value display |
| QPushButton | Provides Plot, Clear, Previous, and Next actions |
| QChartView | Displays the chart |
| QLineSeries | Stores and displays the plotted data points |
| currentIndex | Tracks the currently selected data point |

## 3. Application Functionality

1. The user enters six values between 0 and 50 in the Input tab.
2. The Plot button reads the values and displays them on the Chart tab.
3. The Clear button empties all input fields and removes plotted values.
4. The Previous and Next buttons allow navigation between plotted data points.
5. The selected point's value is displayed in a non-editable text field.
