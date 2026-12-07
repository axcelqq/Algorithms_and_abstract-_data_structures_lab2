#include "expression.h"
#include "stack.h"
#include <cctype>
#include <string>

static int precedence(const std::string& op) { // функция возвращает приоритет оператора (чем больше число, тем выше приоритет)
    if (op == "u") return 3;          // унарный минус
    if (op == "*") return 2;
    if (op == "+" || op == "-") return 1;
    return 0;
}

// применяется верхний оператор из стека ops к двум верхним числам из стека values
static bool applyTop(Stack& values, Stack& ops) {
    if (ops.size == 0) return false;

    std::string op = peek(ops);
    pop(ops);

    if (op == "u") {
        if (values.size < 1) return false;
        int a = std::stoi(peek(values));
        pop(values);
        push(values, std::to_string(-a));
        return true;
    }

    if (values.size < 2) return false;

    int b = std::stoi(peek(values));
    pop(values);

    int a = std::stoi(peek(values));
    pop(values);

    int res = 0;
    if (op == "+") res = a + b;
    else if (op == "-") res = a - b;
    else if (op == "*") res = a * b;
    else return false;

    push(values, std::to_string(res));
    return true;
}

bool evaluateExpression(const std::string& s, int& result) {
    Stack values, ops;  // два стека: для чисел и для операторов
    initStack(values);
    initStack(ops);

    const int PREV_NONE     = 0;
    const int PREV_OPERAND  = 1;
    const int PREV_OPERATOR = 2;
    const int PREV_LPAREN   = 3;
    const int PREV_RPAREN   = 4;
    int prev = PREV_NONE;

    bool ok = true;

    for (std::size_t i = 0; i < s.size() && ok; ) {
        char c = s[i];

        if (c == ' ') {
            ++i;
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(c))) {
            if (prev == PREV_OPERAND || prev == PREV_RPAREN) {
                ok = false;
                break;
            }

            std::size_t j = i;
            while (j < s.size() && std::isdigit(static_cast<unsigned char>(s[j]))) {
                ++j;
            }

            std::string num = s.substr(i, j - i);
            push(values, num);
            prev = PREV_OPERAND;
            i = j;
        }
        else if (c == '(') {
            if (prev == PREV_OPERAND || prev == PREV_RPAREN) {
                ok = false;
                break;
            }
            push(ops, "(");
            prev = PREV_LPAREN;
            ++i;
        }
        else if (c == ')') {
            if (prev != PREV_OPERAND && prev != PREV_RPAREN) {
                ok = false;
                break;
            }

            while (ops.size > 0 && peek(ops) != "(") {
                if (!applyTop(values, ops)) {
                    ok = false;
                    break;
                }
            }

            if (!ok) break;

            if (ops.size == 0 || peek(ops) != "(") {
                ok = false;
                break;
            }

            pop(ops); // удаляем '('
            prev = PREV_RPAREN;
            ++i;
        }
        else if (c == '+' || c == '-' || c == '*') {
            bool unary = (c != '*') &&
                         (prev == PREV_NONE || prev == PREV_OPERATOR || prev == PREV_LPAREN);

            if (unary) {
                if (c == '-') {
                    push(ops, "u"); // унарный минус
                }
                // унарный плюс просто игнорируем
                prev = PREV_OPERATOR;
                ++i;
            }
            else {
                if (prev != PREV_OPERAND && prev != PREV_RPAREN) {
                    ok = false;
                    break;
                }

                std::string op(1, c);

                while (ops.size > 0 &&
                       peek(ops) != "(" &&
                       precedence(peek(ops)) >= precedence(op)) {
                    if (!applyTop(values, ops)) {
                        ok = false;
                        break;
                    }
                }

                if (!ok) break;

                push(ops, op);
                prev = PREV_OPERATOR;
                ++i;
            }
        }
        else {
            ok = false;
            break;
        }
    }

    if (ok && prev != PREV_OPERAND && prev != PREV_RPAREN) {
        ok = false;
    }

    if (ok) {
        while (ops.size > 0) {
            if (peek(ops) == "(") {
                ok = false;
                break;
            }
            if (!applyTop(values, ops)) {
                ok = false;
                break;
            }
        }
    }

    if (ok && values.size == 1) {
        result = std::stoi(peek(values));
    }
    else {
        ok = false;
    }

    destroyStack(values);
    destroyStack(ops);

    return ok;
}