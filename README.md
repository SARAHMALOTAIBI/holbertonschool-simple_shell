# Simple Shell (`hsh`)

A UNIX command-line interpreter written in C (`gnu89`) as part of the Holberton School low-level programming curriculum.

## Compilation

gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh

## Usage

### Interactive Mode

./hsh
($) /bin/ls
hsh main.c shell.c
($) exit

### Non-Interactive Mode

echo "/bin/ls" | ./hsh

## Style & Quality Checks

- Betty style (`betty-style.pl` and `betty-doc.pl`)
- Memory leak verification with `valgrind`

## Authors

- Sarah Aldajani — Tasks 0 to 3
- Joud Naseer — Tasks 4 to 6
