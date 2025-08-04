
shell: main.o defs.o builtin_defs.o
	@echo "making the shell"
	clang build/main.o build/defs.o build/builtin_defs.o -o shell

main.o : main.c
	@echo "making main"
	clang -c main.c -o build/main.o

defs.o : includes/defs.c
	@echo "making defs"
	clang -c includes/defs.c -o build/defs.o

builtin_defs.o : includes/commands/builtins/builtins_defs.c
	@echo "making builtin defs"
	clang -c includes/commands/builtins/builtins_defs.c -o build/builtin_defs.o
