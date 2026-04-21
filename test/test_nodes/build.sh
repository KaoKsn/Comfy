if [ "$1" == 'clean' ]; then
    rm -f test_nodes
else
    gcc -Wall -Wextra -pedantic -g -O2 ./test_nodes.c ../../src/bt.c ../../src/util.c -o test_nodes
fi
