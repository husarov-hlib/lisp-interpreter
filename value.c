#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "value.h"


static Value *make_value(ValueType type, Span span) {
    Value *value = malloc(sizeof(Value));
    value->type = type;
    value->span = span;

    return value;
}

Value *make_number(double number, Span span) {
    Value *value = make_value(VALUE_NUMBER, span);
    value->number = number;

    return value;
}

Value *make_boolean(bool boolean, Span span) {
    Value *value = make_value(VALUE_BOOLEAN, span);
    value->boolean = boolean;

    return value;
}

Value *make_string(const char *string, Span span) {
    Value *value = make_value(VALUE_STRING, span);
    value->string = string;

    return value;
}

Value *make_symbol(const char *symbol, Span span) {
    Value *value = make_value(VALUE_SYMBOL, span);
    value->symbol = symbol;

    return value;
}

Value *make_closure(Env *env, Value *parameters, Value *body) {
    Value *value = make_value(VALUE_CLOSURE, NO_SPAN);
    value->closure.env = env;
    value->closure.parameters = parameters;
    value->closure.body = body;

    return value;
}

Value *make_builtin(Builtin *builtin) {
    Value *value = make_value(VALUE_BUILTIN, NO_SPAN);
    value->builtin = builtin;

    return value;
}

Value *cons(Value *car, Value *cdr, Span span) {
    Value *value = make_value(VALUE_CONS, span);
    value->cons.car = car;
    value->cons.cdr = cdr;

    return value;
}

Value *nil(Span span) {
    return make_value(VALUE_NIL, span);
}


Value *car(Value *value) {
    assert(is_cons(value));
    return value->cons.car;
}

Value *cdr(Value *value) {
    assert(is_cons(value));
    return value->cons.cdr;
}

Value *first(Value *list) {
    return car(list);
}

Value *second(Value *list) {
    return car(cdr(list));
}

Value *third(Value *list) {
    return car(cdr(cdr(list)));
}

Value *rest(Value *list) {
    return cdr(list);
}

int length(Value *list) {
    if (is_nil(list))
        return 0;

    return 1 + length(cdr(list));
}


bool is_cons(Value *value) {
    return value->type == VALUE_CONS;
}

bool is_nil(Value *value) {
    return value->type == VALUE_NIL;
}

static bool is_false(Value *value) {
    return value->type == VALUE_BOOLEAN && value->boolean == false;
}

bool is_truthy(Value *value) {
    return !is_false(value);
}


static void print_cons(Value *value) {
    print_value(car(value));

    if (is_cons(cdr(value))) {
        printf(" ");
        print_cons(cdr(value));
    } else if (!is_nil(cdr(value))) {
        printf(" . ");
        print_value(cdr(value));
    }
}

void print_value(Value *value) {
    switch (value->type) {
        case VALUE_NUMBER:
            printf("%.15g", value->number);
            break;
        case VALUE_BOOLEAN:
            printf("%s", value->boolean ? "#t" : "#f");
            break;
        case VALUE_STRING:
            printf("%s", value->string);
            break;
        case VALUE_SYMBOL:
            printf("%s", value->symbol);
            break;
        case VALUE_NIL:
            printf("()");
            break;
        case VALUE_CONS:
            printf("("); print_cons(value); printf(")");
            break;
        case VALUE_CLOSURE:
            printf("#<closure "); print_value(value->closure.parameters); printf(">");
            break;
        case VALUE_BUILTIN:
            printf("#<builtin>");
            break;
    }
}
