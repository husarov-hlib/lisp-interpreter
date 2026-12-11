#include "builtin.h"
#include "env.h"
#include "error.h"
#include "eval.h"
#include "intern.h"
#include "value.h"


static const char *keyword_define;
static const char *keyword_lambda;
static const char *keyword_if;
static const char *keyword_and;
static const char *keyword_or;
static const char *keyword_quote;
static const char *keyword_begin;


static void intern_keywords() {
    keyword_define = intern_string("define");
    keyword_lambda = intern_string("lambda");
    keyword_if     = intern_string("if");
    keyword_and    = intern_string("and");
    keyword_or     = intern_string("or");
    keyword_quote  = intern_string("quote");
    keyword_begin  = intern_string("begin");
}


static bool is_keyword(Value *value, const char *keyword) {
    return value->type == VALUE_SYMBOL && value->symbol == keyword;
}

static Value *expect_n_operands(Value *expr, int n) {
    Value *operands = cdr(expr);
    int count = length(operands);

    if (count == n)
        return operands;

    error_at(expr->span, "expected %d operands, got %d", n, count);
}

static Value *expect_at_least_n_operands(Value *expr, int n) {
    Value *operands = cdr(expr);
    int count = length(operands);

    if (count >= n)
        return operands;

    error_at(expr->span, "expected at least %d operands, got %d", n, count);
}

static Value *expect_symbol(Value *expr) {
    if (expr->type == VALUE_SYMBOL)
        return expr;

    error_at(expr->span, "expected a symbol");
}

static Value *expect_list_of_symbols(Value *expr) {
    Value *tail = expr;
    for (; is_cons(tail); tail = cdr(tail))
        expect_symbol(car(tail));

    if (is_nil(tail))
        return expr;

    error_at(expr->span, "expected a list of symbols");
}


static Value *eval_symbol(Value *expr, Env *env) {
    Value *value = env_lookup(env, expr);

    if (value == NULL)
        error_at(expr->span, "symbol not defined");

    return value;
}

static Value *eval_define_variable(Value *expr, Env *env) {
    Value *operands = expect_n_operands(expr, 2);

    Value *variable = expect_symbol(first(operands));
    Value *value = eval(second(operands), env);

    return env_define(env, variable, value);
}

static Value *eval_define_function(Value *expr, Env *env) {
    Value *operands = expect_at_least_n_operands(expr, 2);

    Value *signature = expect_list_of_symbols(first(operands));
    Value *variable = first(signature);
    Value *parameters = rest(signature);
    Value *body = rest(operands);

    return env_define(env, variable, make_closure(env, parameters, body));
}

static Value *eval_define(Value *expr, Env *env) {
    Value *operands = expect_at_least_n_operands(expr, 2);

    switch (first(operands)->type) {
        case VALUE_SYMBOL: return eval_define_variable(expr, env);
        case VALUE_CONS:   return eval_define_function(expr, env);
        default:           error_at(first(operands)->span, "expected a symbol or a function signature");
    }
}

static Value *eval_lambda(Value *expr, Env *env) {
    Value *operands = expect_at_least_n_operands(expr, 2);

    Value *parameters = expect_list_of_symbols(first(operands));
    Value *body = rest(operands);

    return make_closure(env, parameters, body);
}

static Value *eval_if(Value *expr, Env *env) {
    Value *operands = expect_n_operands(expr, 3);

    Value *test = eval(first(operands), env);

    return is_truthy(test) ? eval(second(operands), env)
                           : eval(third(operands), env);
}

static Value *eval_and(Value *expr, Env *env) {
    Value *operands = expect_n_operands(expr, 2);

    return is_truthy(eval(first(operands), env)) ? eval(second(operands), env)
                                                 : make_boolean(false, NO_SPAN);
}

static Value *eval_or(Value *expr, Env *env) {
    Value *operands = expect_n_operands(expr, 2);

    Value *value = eval(first(operands), env);
    return is_truthy(value) ? value : eval(second(operands), env);
}

static Value *eval_quote(Value *expr) {
    Value *operands = expect_n_operands(expr, 1);

    return first(operands);
}

static Value *eval_sequence(Value *list, Env *env) {
    if (is_nil(list))
        return nil(NO_SPAN);

    Value *value = eval(car(list), env);

    return is_nil(cdr(list)) ? value : eval_sequence(cdr(list), env);
}

static Value *eval_each(Value *list, Env *env) {
    if (is_nil(list))
        return nil(NO_SPAN);

    Value *value = eval(car(list), env);
    Value *rest = eval_each(cdr(list), env);

    return cons(value, rest, NO_SPAN);
}

static Value *apply_closure(Closure closure, Value *arguments, Value *call_expr) {
    expect_n_operands(call_expr, length(closure.parameters));

    Env *env = make_env(closure.env);
    env_define_many(env, closure.parameters, arguments);

    return eval_sequence(closure.body, env);
}

static Value *eval_call(Value *expr, Env *env) {
    Value *function = eval(car(expr), env);
    Value *arguments = eval_each(cdr(expr), env);

    switch (function->type) {
        case VALUE_BUILTIN: return function->builtin(arguments, expr);
        case VALUE_CLOSURE: return apply_closure(function->closure, arguments, expr);
        default:            error_at(car(expr)->span, "not a valid function");
    }
}

static Value *eval_form(Value *expr, Env *env) {
    Value *operator = car(expr);

    return is_keyword(operator, keyword_define) ? eval_define(expr, env)
         : is_keyword(operator, keyword_lambda) ? eval_lambda(expr, env)
         : is_keyword(operator, keyword_if)     ? eval_if(expr, env)
         : is_keyword(operator, keyword_and)    ? eval_and(expr, env)
         : is_keyword(operator, keyword_or)     ? eval_or(expr, env)
         : is_keyword(operator, keyword_quote)  ? eval_quote(expr)
         : is_keyword(operator, keyword_begin)  ? eval_sequence(cdr(expr), env)
                                                : eval_call(expr, env);
}

Value *eval(Value *expr, Env *env) {
    switch (expr->type) {
        case VALUE_SYMBOL:  return eval_symbol(expr, env);
        case VALUE_CONS:    return eval_form(expr, env);
        default:            return expr;
    }
}

void eval_program(Value *program) {
    Env *env = make_env(NULL);
    define_builtins(env);
    intern_keywords();

    for (Value *rest = program; !is_nil(rest); rest = cdr(rest))
        eval(car(rest), env);
}
