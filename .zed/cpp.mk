default_flags := -std=c++23 -DLOCAL -fsanitize=undefined
run_flags := -O2 -pipe
debug_flags := -O0 -g
mode_flags := $($(MODE)_flags)

# Rebuild when the dependency file is missing or the build flags change.
program: $(MAKEFILE_LIST) $(if $(wildcard program.d),program.d,force)
	@touch program.start
	@cache_dir=$$(pwd) && cd "$$ZED_WORKTREE_ROOT" && \
		g++ $(default_flags) $(mode_flags) \
		-MD -MP -MF "$$cache_dir/program.d.tmp" -MT program \
		"$$ZED_FILE" -o "$$cache_dir/program.tmp"
	# Changes made during compilation must remain newer than the result.
	touch -r program.start program.d.tmp program.tmp
	mv -f program.d.tmp program.d
	mv -f program.tmp program

.PHONY: force
-include program.d
