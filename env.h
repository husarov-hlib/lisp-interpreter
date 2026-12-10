#ifndef ENV_H
#define ENV_H

#include "value.h"

typedef struct Binding {
    Value *variable;
    Value *value;
    struct Binding *next;
} Binding;

typedef struct Env {
    Binding *bindings;
    struct Env *parent;
} Env;

Env *make_env(Env *parent);
Value *env_lookup(Env *env, Value *variable);
Value *env_define(Env *env, Value *variable, Value *value);
void env_define_many(Env *env, Value *variables, Value *values);

#endif
