##
## EPITECH PROJECT, 2025
## Raytracer
## File description:
## Makefile
##

all:
	@mkdir -p build
	@cmake -S . -B build -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Release
	@cmake --build build --config Release -- -s --no-print-directory

debug:
	@mkdir -p build
	@cmake -S . -B build -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug
	@cmake --build build --config Debug -- -s --no-print-directory

clean:
	@rm -rf build
	@rm -rf lib

fclean: clean
	@rm -f raytracer

re: fclean all

.PHONY: all clean fclean re
