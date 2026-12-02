#include <assert.h>
#include <stdlib.h>

#include "env.h"
#include "span.h"
#include "value.h"


Env *make_env(Env *parent) {
    Env *env = malloc(sizeof(Env));

    env->parent = parent;
    env->bindings = NULL;

    return env;
}

Value *env_lookup(Env *env, Value *symbol) {
    for (Env *frame = env; frame != NULL; frame = frame->parent)
        for (Binding *binding = frame->bindings; binding != NULL; binding = binding->next)
            if (span_equals(binding->symbol->span, symbol->span))
                return binding->value;

    return NULL;
}

Value *env_define(Env *env, Value *symbol, Value *value) {
    Binding *binding = malloc(sizeof(Binding));

    binding->symbol = symbol;
    binding->value = value;
    binding->next = env->bindings;

    env->bindings = binding;

    return value;
}

void env_define_many(Env *env, Value *symbols, Value *values) {
    assert(length(symbols) == length(values));

    for (; !is_nil(symbols); symbols = cdr(symbols), values = cdr(values))
        env_define(env, car(symbols), car(values));
}
