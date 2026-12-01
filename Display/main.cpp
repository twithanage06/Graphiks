#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QDebug>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QTimer>
#include <QScrollBar>
#include <QGridLayout>


#include <exception>
#include <string>
#include <valarray>
#include <vector>

#include "tokeniser.hpp"
#include "parser.hpp"
#include "evaluator.hpp"
#include "math_expression.hpp"

double calculate(const std::string& equation) {
    auto tokens = tokenise(equation);

    Parser parser(tokens);
    auto tree = parser.parse();

    return evaluator(*tree);
}

int main(int argc, char *argv[]){
    QApplication app(argc, argv);
    //Makes calculator_window
    QWidget calculator_window;
    //Make test keyboard window
    QWidget keyboard_window;

    calculator_window.setStyleSheet(R"(
    QWidget {
        background-color: white;
    }

    QLineEdit {
        background-color: white;
        color: black;
    }

    QLabel {
        color: black;
    }
    )");

    keyboard_window.setStyleSheet(R"(
    QWidget {
        background-color: white;
    }

    QLineEdit {
        background-color: white;
        color: black;
    }

    QLabel {
        color: black;
    }
    )");
    
    calculator_window.setWindowTitle("Graphiks");
    calculator_window.resize(450,300);

    keyboard_window.setWindowTitle("Keyboard");
    keyboard_window.resize(450,300);

    /*CALCULATOR WINDOW*/

    //Splits the calculator_window into vertical stacks for widgets
    QVBoxLayout *layout = new QVBoxLayout(&calculator_window);
    
    //Calculation history
    QScrollArea *scroll = new QScrollArea(&calculator_window);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    QWidget *history = new QWidget();
    QVBoxLayout *historyLayout = new QVBoxLayout(history);
    historyLayout->setAlignment(Qt::AlignTop);
    scroll->setWidget(history);
    auto tokens = tokenise("root(8+19,2)");
    Parser parser(tokens);
    auto tree = parser.parse();

    MathExpression *mathDemo1 = new MathExpression(std::move(tree), history);

    historyLayout->addWidget(mathDemo1);


    //Inputbox
    QLineEdit *input = new QLineEdit(&calculator_window);
    input->setPlaceholderText("Enter an expression...");
    layout->addWidget(scroll, 1);
    layout->addWidget(input);

    //Gets the text from the input box and outputs the relevant information to the history box
    auto renderExpression = [input, historyLayout, scroll]() {
        //Get the text
        QString expression = input->text();

        //Convert it to a regular string so tokeniser can use it
        std::string equation = expression.toStdString();

        //This shows the expression
        QLabel *expressionLabel = new QLabel(expression);
        historyLayout->addWidget(expressionLabel);

        //Make a label for answer and align it to the right
        QString output;

        try {
            double answer = calculate(equation);
            output = QString::number(answer);
            input->clear();
        }
        catch (const std::exception& e) {
            output = QString("Error: %1").arg(e.what());
        }
        QLabel *resultLabel = new QLabel(output);
        resultLabel->setAlignment(Qt::AlignRight);
        historyLayout->addWidget(resultLabel);

        //Make the scrollbar follow the equations instead of staying at the top
        QTimer::singleShot(0, scroll, [scroll]() {
            auto bar = scroll->verticalScrollBar();
            bar->setValue(bar->maximum());
        });

        //For debugging
        //qDebug() << expression;
    };
    //Helper to keep the scrollbar down
    QScrollBar *bar = scroll->verticalScrollBar();
    QObject::connect(bar, &QScrollBar::rangeChanged, scroll, [bar](int min, int max) {
        bar->setValue(max);
    });

    QObject::connect(input, &QLineEdit::returnPressed, &calculator_window, renderExpression);


    /*KEYBOARD*/
    QVBoxLayout *keyboard_layout = new QVBoxLayout(&keyboard_window);
    QGridLayout *keypad = new QGridLayout();
    keyboard_layout->addLayout(keypad);

    QPushButton *b9 = new QPushButton("9");
    QPushButton *b8 = new QPushButton("8");
    QPushButton *b7= new QPushButton("7");
    QPushButton *b6 = new QPushButton("6");
    QPushButton *b5 = new QPushButton("5");
    QPushButton *b4 = new QPushButton("4");
    QPushButton *b3 = new QPushButton("3");
    QPushButton *b2 = new QPushButton("2");
    QPushButton *b1= new QPushButton("1");
    QPushButton *b0 = new QPushButton("0");
    QPushButton *plus = new QPushButton("+");
    QPushButton *subtract = new QPushButton("-");
    QPushButton *multiply = new QPushButton("*");
    QPushButton *divide = new QPushButton("/");
    QPushButton *evaluate = new QPushButton("=");

    for (QPushButton *button : {b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, plus, subtract, multiply, divide, evaluate}) {
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    }

    keypad->addWidget(b9, 0, 2);
    keypad->addWidget(b8, 0, 1);
    keypad->addWidget(b7, 0, 0);
    keypad->addWidget(b6, 1, 2);
    keypad->addWidget(b5, 1, 1);
    keypad->addWidget(b4, 1, 0);
    keypad->addWidget(b3, 2, 2);
    keypad->addWidget(b2, 2, 1);
    keypad->addWidget(b1, 2, 0);
    keypad->addWidget(b0, 3, 1);

    keypad->addWidget(plus, 0, 3);
    keypad->addWidget(subtract, 1, 3);
    keypad->addWidget(multiply, 2, 3);
    keypad->addWidget(divide, 3, 3);
    keypad->addWidget(evaluate, 3, 0);

    for (QPushButton *button : {b0, b1, b2, b3, b4, b5, b6, b7, b8, b9,plus,subtract,multiply,divide}) {
        QObject::connect(button, &QPushButton::clicked, [input, button]() {
            input->insert(button->text());
        });
    }

    QObject::connect(evaluate, &QPushButton::clicked, &calculator_window, renderExpression);

    calculator_window.show();
    keyboard_window.show();
    return app.exec();
}