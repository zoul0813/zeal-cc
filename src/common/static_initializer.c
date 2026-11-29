#include "static_initializer.h"
#include "ast_format.h"
#include "ast_io.h"
#include "parser.h"

typedef struct {
    uint16_t bits;
    bool is_unsigned;
} integer_t;

static int8_t binary(uint8_t op, integer_t* left, const integer_t* right, bool evaluated) {
    uint16_t a = left->bits, b = right->bits;
    bool uns = left->is_unsigned || right->is_unsigned;
    if (op != OP_SHL && op != OP_SHR) left->is_unsigned = uns;

    switch (op) {
        case OP_ADD: left->bits = a + b; break;
        case OP_SUB: left->bits = a - b; break;
        case OP_MUL: left->bits = (unsigned)a * b; break;
        case OP_AND: left->bits = a & b; break;
        case OP_OR: left->bits = a | b; break;
        case OP_XOR: left->bits = a ^ b; break;
        case OP_SHL:
        case OP_SHR:
            if (b >= 16) return evaluated ? -1 : 0;
            left->bits = op == OP_SHL ? (unsigned)a << b : (unsigned)a >> b;
            break;
        case OP_DIV:
        case OP_MOD: {
            if (!b) return evaluated ? -1 : 0;
            bool neg_a = !uns && (a & 0x8000u);
            bool neg_b = !uns && (b & 0x8000u);
            if (neg_a) a = 0u - a;
            if (neg_b) b = 0u - b;
            left->bits = op == OP_DIV ? a / b : a % b;
            if (op == OP_DIV ? neg_a != neg_b : neg_a) left->bits = 0u - left->bits;
            break;
        }
        default:
            left->is_unsigned = false;
            if (op == OP_LAND) left->bits = a && b;
            else if (op == OP_LOR) left->bits = a || b;
            else {
                /* Bias the sign bits to compare signed words in unsigned order. */
                if (!uns) { a ^= 0x8000u; b ^= 0x8000u; }
                switch (op) {
                    case OP_EQ: left->bits = a == b; break;
                    case OP_NE: left->bits = a != b; break;
                    case OP_LT: left->bits = a < b; break;
                    case OP_LE: left->bits = a <= b; break;
                    case OP_GT: left->bits = a > b; break;
                    case OP_GE: left->bits = a >= b; break;
                    default: return -1;
                }
            }
    }
    return 0;
}

static int8_t integer_expr(uint8_t tag, integer_t* result, bool evaluated);

static int8_t unary(uint8_t op, integer_t* result, bool evaluated) {
    if (integer_expr(ast_read_u8(), result, evaluated) < 0) return -1;
    switch (op) {
        case OP_NEG: result->bits = 0u - result->bits; break;
        case OP_NOT: result->bits = ~result->bits; break;
        case OP_LNOT: result->bits = !result->bits; result->is_unsigned = false; break;
        default: return -1;
    }
    return 0;
}

static int8_t integer_expr(uint8_t tag, integer_t* result, bool evaluated) {
    if (AST_IS_CONSTANT(tag)) {
        result->bits = ast_read_u16();
        result->is_unsigned = tag == AST_TAG_UNSIGNED_CONSTANT || result->bits > INT16_MAX;
        return 0;
    }
    if (tag == AST_TAG_BINARY_OP) {
        uint8_t op = ast_read_u8();
        integer_t right;
        if (integer_expr(ast_read_u8(), result, evaluated) < 0) return -1;
        bool skip = (op == OP_LAND && !result->bits) || (op == OP_LOR && result->bits);
        if (integer_expr(ast_read_u8(), &right, evaluated && !skip) < 0) return -1;
        return binary(op, result, &right, evaluated);
    }
    if (tag == AST_TAG_UNARY_OP) return unary(ast_read_u8(), result, evaluated);
    return -1;
}

int8_t read_static_initializer(static_initializer_t* init) {
    uint8_t tag = ast_read_u8();
    if (tag == AST_TAG_STRING_LITERAL || tag == AST_TAG_IDENTIFIER) {
        init->kind = tag == AST_TAG_STRING_LITERAL ? INIT_STRING : INIT_ARRAY_NAME;
        init->value = ast_read_u16();
        return 0;
    }
    integer_t result;
    if (tag == AST_TAG_UNARY_OP) {
        uint8_t op = ast_read_u8();
        if (op == OP_ADDR) {
            if (ast_read_u8() != AST_TAG_IDENTIFIER) return -1;
            init->kind = INIT_ADDRESS;
            init->value = ast_read_u16();
            return 0;
        }
        if (unary(op, &result, true) < 0) return -1;
    } else if (integer_expr(tag, &result, true) < 0) return -1;
    init->kind = INIT_INTEGER;
    init->value = result.bits;
    return 0;
}
