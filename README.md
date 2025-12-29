# Minishell

A simple Unix shell written in C.

## Features:

- Built-in commands: cd, echo, env, exit, export, unset, pwd
- Supports pipes (|) and redirections (<, >, >>)
- Environment variable expansion
- Basic signal handling

## Build:

Compile the shell

```
make
```

Remove object files

```
make clean
```

Remove object files and executable

```
make fclean
```

Rebuild everything

```
make re
```

## Run:

Start the shell

```
./minishell
```

Test for memory leaks with Valgrind:

```
make test
```
