define pv
    call print_value($arg0)
    call (void) fflush(0)
    echo \n
end

define ps
    set $value = env_lookup($arg0, make_symbol(intern_string("$arg1"), NO_SPAN))
    if $value
        pv $value
    else
        echo unbound\n
    end
end

define pe
    set $frame = $arg0
    while $frame
        set $binding = $frame->bindings
        while $binding
            call print_value($binding->variable)
            call (void) printf(" = ")
            pv $binding->value
            set $binding = $binding->next
        end
        echo --\n
        set $frame = $frame->parent
    end
end

define ev
    set $value = eval(car(parse_program($arg0)), env)
    pv $value
end
