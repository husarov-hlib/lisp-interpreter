#include <assert.h>
#include <stdlib.h>

#include "env.h"
#include "value.h"


Env *make_env(Env *parent) {
    Env *env = malloc(sizeof(Env));
    env->parent = parent;
    env->bindings = NULL;

    return env;
}

Value *env_lookup(Env *env, Value *variable) {
    for (Env *frame = env; frame != NULL; frame = frame->parent)
        for (Binding *binding = frame->bindings; binding != NULL; binding = binding->next)
            if (binding->variable->symbol == variable->symbol)
                return binding->value;

    return NULL;
}

Value *env_define(Env *env, Value *variable, Value *value) {
    Binding *binding = malloc(sizeof(Binding));
    binding->variable = variable;
    binding->value = value;
    binding->next = env->bindings;

    env->bindings = binding;

    return value;
}

void env_define_many(Env *env, Value *variables, Value *values) {
    assert(length(variables) == length(values));

    for (; !is_nil(variables); variables = cdr(variables), values = cdr(values))
        env_define(env, car(variables), car(values));
}
