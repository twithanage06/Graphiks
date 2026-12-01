#pragma once

#include <QWidget>
#include <QPainter>
#include <QPaintEvent>
#include <QFontMetricsF>
#include <QSizePolicy>

#include <algorithm>
#include <cmath>
#include <memory>
#include <utility>

#include "ast.hpp"

/*This file was made entirely with chatgpt but dw i know what it did (kinda)*/

class MathExpression : public QWidget {
private:
    std::unique_ptr<Node> expression;

    // Dimensions relative to the text baseline
    struct Dimensions {
        qreal width;
        qreal above;
        qreal below;
    };

    static constexpr qreal padding = 8;
    static constexpr qreal fractionGap = 6;
    static constexpr qreal exponentScale = 0.7;
    static constexpr qreal indexScale = 0.65;

    QString numberText(double value) const {
        return QString::number(value, 'g', 15);
    }

    bool isAdditive(NodeType type) const {
        return type == NodeType::Add ||
               type == NodeType::Subtract;
    }

    bool needsBrackets(NodeType parent,
                       NodeType child,
                       bool isRight) const {
        if (parent == NodeType::Multiply)
            return isAdditive(child);

        if (parent == NodeType::Subtract)
            return isRight && isAdditive(child);

        if (parent == NodeType::Add)
            return isRight && child == NodeType::Subtract;

        if (parent == NodeType::Negate)
            return isAdditive(child);

        if (parent == NodeType::Exponent && !isRight)
            return child == NodeType::Add || child == NodeType::Subtract || child == NodeType::Multiply || child == NodeType::Divide || child == NodeType::Negate || child == NodeType::Exponent;

        return false;
    }

    // Measure an operand, optionally with parentheses
    Dimensions measureOperand(const Node& node,
                              const QFontMetricsF& metrics,
                              bool brackets) const {
        Dimensions d = measure(node, metrics);

        if (brackets) {
            d.width += metrics.horizontalAdvance("(") +
                       metrics.horizontalAdvance(")");
        }

        return d;
    }

    // Recursively calculate the size of an AST node
    Dimensions measure(const Node& node,
                       const QFontMetricsF& metrics) const {
        qreal ascent = metrics.ascent();
        qreal descent = metrics.descent();

        if (node.type == NodeType::Number) {
            return {
                metrics.horizontalAdvance(numberText(node.value)),
                ascent,
                descent
            };
        }

        if (node.type == NodeType::Negate) {
            const Node* child = node.left
                              ? node.left.get()
                              : node.right.get();

            if (!child)
                return {metrics.horizontalAdvance("-"),
                        ascent, descent};

            bool brackets = needsBrackets(
                NodeType::Negate, child->type, true);

            Dimensions d = measureOperand(
                *child, metrics, brackets);

            return {
                metrics.horizontalAdvance("−") + d.width,
                std::max(ascent, d.above),
                std::max(descent, d.below)
            };
        }

        if (!node.left || !node.right)
            return {metrics.horizontalAdvance("?"),
                    ascent, descent};

        Dimensions left = measure(*node.left, metrics);
        Dimensions right = measure(*node.right, metrics);

        // Addition, subtraction and multiplication
        if (node.type == NodeType::Add ||
            node.type == NodeType::Subtract ||
            node.type == NodeType::Multiply) {

            bool leftBrackets = needsBrackets(
                node.type, node.left->type, false);

            bool rightBrackets = needsBrackets(
                node.type, node.right->type, true);

            left = measureOperand(*node.left, metrics,
                                  leftBrackets);
            right = measureOperand(*node.right, metrics,
                                   rightBrackets);

            QString symbol = node.type == NodeType::Add ? " + " :
                             node.type == NodeType::Subtract ? " − " :
                             " × ";

            return {
                left.width + metrics.horizontalAdvance(symbol) +
                    right.width,
                std::max({left.above, right.above, ascent}),
                std::max({left.below, right.below, descent})
            };
        }

        // Division as a stacked fraction
        if (node.type == NodeType::Divide) {
            return {
                std::max(left.width, right.width) + 12,
                left.above + left.below + fractionGap,
                right.above + right.below + fractionGap
            };
        }

        // Exponent as a raised, smaller expression
        if (node.type == NodeType::Exponent) {
            bool brackets = needsBrackets(
                NodeType::Exponent, node.left->type, false);

            left = measureOperand(*node.left, metrics, brackets);

            return {
                left.width + 2 + right.width * exponentScale,
                std::max(left.above,
                    left.above * 0.6 +
                    (right.above + right.below) * exponentScale),
                left.below
            };
        }

        // Root: left = radicand, right = degree
        if (node.type == NodeType::Root) {
            bool squareRoot =
                node.right->type == NodeType::Number &&
                node.right->value == 2;

            qreal indexWidth = squareRoot
                ? 0
                : right.width * indexScale + 3;

            return {
                indexWidth + 28 + left.width,
                std::max(left.above + 8,
                    squareRoot ? qreal(0) :
                    left.above * 0.55 +
                    right.above * indexScale),
                left.below + 4
            };
        }

        return {metrics.horizontalAdvance("?"),
                ascent, descent};
    }

    // Draw a child expression with optional parentheses
    void drawOperand(QPainter& painter,
                     const Node& node,
                     qreal x, qreal baseline,
                     const QFontMetricsF& metrics,
                     bool brackets) const {
        if (brackets) {
            painter.drawText(QPointF(x, baseline), "(");
            x += metrics.horizontalAdvance("(");
        }

        drawExpression(painter, node, x, baseline, metrics);

        if (brackets) {
            Dimensions d = measure(node, metrics);
            painter.drawText(
                QPointF(x + d.width, baseline), ")");
        }
    }

    // Recursively draw an AST node
    void drawExpression(QPainter& painter,
                        const Node& node,
                        qreal x, qreal baseline,
                        const QFontMetricsF& metrics) const {

        if (node.type == NodeType::Number) {
            painter.drawText(
                QPointF(x, baseline), numberText(node.value));
            return;
        }

        if (node.type == NodeType::Negate) {
            painter.drawText(QPointF(x, baseline), "−");

            const Node* child = node.left
                              ? node.left.get()
                              : node.right.get();

            if (child) {
                drawOperand(
                    painter, *child,
                    x + metrics.horizontalAdvance("−"),
                    baseline, metrics,
                    needsBrackets(NodeType::Negate,
                                  child->type, true));
            }
            return;
        }

        if (!node.left || !node.right) {
            painter.drawText(QPointF(x, baseline), "?");
            return;
        }

        Dimensions left = measure(*node.left, metrics);
        Dimensions right = measure(*node.right, metrics);

        //Inline arithmetic
        if (node.type == NodeType::Add ||
            node.type == NodeType::Subtract ||
            node.type == NodeType::Multiply) {

            bool leftBrackets = needsBrackets(
                node.type, node.left->type, false);
            bool rightBrackets = needsBrackets(
                node.type, node.right->type, true);

            left = measureOperand(*node.left, metrics,
                                  leftBrackets);

            QString symbol = node.type == NodeType::Add ? " + " :
                             node.type == NodeType::Subtract ? " − " :
                             " × ";

            drawOperand(painter, *node.left,
                        x, baseline, metrics, leftBrackets);

            qreal operatorX = x + left.width;
            painter.drawText(
                QPointF(operatorX, baseline), symbol);

            drawOperand(
                painter, *node.right,
                operatorX + metrics.horizontalAdvance(symbol),
                baseline, metrics, rightBrackets);
            return;
        }

        //Fraction
        if (node.type == NodeType::Divide) {
            qreal width = std::max(left.width, right.width) + 12;

            qreal numeratorX =
                x + (width - left.width) / 2;

            qreal denominatorX =
                x + (width - right.width) / 2;

            qreal numeratorBaseline =
                baseline - fractionGap - left.below;

            qreal denominatorBaseline =
                baseline + fractionGap + right.above;

            drawExpression(painter, *node.left,
                           numeratorX, numeratorBaseline, metrics);

            painter.drawLine(
                QPointF(x, baseline),
                QPointF(x + width, baseline));

            drawExpression(painter, *node.right,
                           denominatorX, denominatorBaseline, metrics);
            return;
        }

        //Exponent
        if (node.type == NodeType::Exponent) {
            bool brackets = needsBrackets(
                NodeType::Exponent, node.left->type, false);

            left = measureOperand(*node.left, metrics, brackets);

            drawOperand(painter, *node.left,
                        x, baseline, metrics, brackets);

            qreal powerBaseline =
                baseline - left.above * 0.6 -
                right.below * exponentScale;

            painter.save();
            painter.translate(x + left.width + 2, powerBaseline);
            painter.scale(exponentScale, exponentScale);

            drawExpression(
                painter, *node.right, 0, 0, metrics);

            painter.restore();
            return;
        }

        //Nth root
        if (node.type == NodeType::Root) {
            bool squareRoot =
                node.right->type == NodeType::Number &&
                node.right->value == 2;

            qreal indexWidth = squareRoot
                ? 0
                : right.width * indexScale + 3;

            qreal startX = x + indexWidth;
            qreal barX = startX + 18;
            qreal contentX = barX + 6;

            qreal topY = baseline - left.above - 7;
            qreal bottomY = baseline + left.below + 3;

            // Draw degree for non-square roots
            if (!squareRoot) {
                painter.save();
                painter.translate(
                    x, baseline - left.above * 0.55);
                painter.scale(indexScale, indexScale);

                drawExpression(
                    painter, *node.right, 0, 0, metrics);

                painter.restore();
            }

            // Draw radical
            painter.drawLine(
                QPointF(startX, bottomY - 8),
                QPointF(startX + 6, bottomY));

            painter.drawLine(
                QPointF(startX + 6, bottomY),
                QPointF(barX, topY));

            painter.drawLine(
                QPointF(barX, topY),
                QPointF(contentX + left.width + 4, topY));

            // Draw radicand inside the radical
            drawExpression(
                painter, *node.left,
                contentX, baseline, metrics);
            return;
        }

        painter.drawText(QPointF(x, baseline), "?");
    }

public:
    explicit MathExpression(
        std::unique_ptr<Node> root,
        QWidget *parent = nullptr)
        : QWidget(parent), expression(std::move(root)) {

        setMinimumHeight(50);
        setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    }

    QSize sizeHint() const override {
        if (!expression)
            return QSize(100, 50);

        QFontMetricsF metrics(font());
        Dimensions d = measure(*expression, metrics);

        return QSize(
            static_cast<int>(std::ceil(d.width + padding * 2)),
            std::max(50, static_cast<int>(
                std::ceil(d.above + d.below + padding * 2)))
        );
    }

protected:
    void paintEvent(QPaintEvent *) override {
        if (!expression)
            return;

        QPainter painter(this);

        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(
            palette().color(QPalette::WindowText), 1.5));

        QFontMetricsF metrics(painter.font());
        Dimensions d = measure(*expression, metrics);

        // Vertically centre the expression
        qreal baseline =
            (height() - d.above - d.below) / 2 + d.above;

        drawExpression(
            painter, *expression, padding, baseline, metrics);
    }
};
