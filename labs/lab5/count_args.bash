#!/bin/bash

#count_args
#cs333
#particpants:
#   - George Delgado
#   - Vepa Babayev
#   - Trinh Le
#   - Adrian Wilson
#
# Create a script called count_args.bash that will have an exit value based on the number command line arguments for the script. If there are 0 command line arguments, the exit value should be 1. If there is 1 command line argument, the exit value should be 2. If there are exactly 2 command line arguments, the exit value should be 0. Any other number of command line arguments should cause an exit value of 3.

case $# in
    0)
        echo "1"
        exit 1
        ;;
    1)
        echo "2"
        exit 2
        ;;
    2)
        echo "0"
        exit 0
        ;;
    *)
        echo "3"
        exit 3
        ;;
esac
