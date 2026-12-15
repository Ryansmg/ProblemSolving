.PHONY: help clean

help:
	@printf '%s\n' 'Use make clean to clear the Zed Run and Debug build caches.'

clean:
	@mkdir -p build
	flock -x build rm -rf -- build/run build/debug
