#!/bin/bash

#primes
#cs333
#particpants:
#   - George Delgado
#   - Vepa Babayev
#   - Trinh Le
#   - Adrian Wilson
#
#Create a bash script (called primes.bash) that uses the factor command and outputs the prime numbers from 2 to the upper bound. The default upper bound is 100. If a value is given on the command line, that becomes the upper bound. The script from #1 might be helpful here.

ubound=100 #default upper bound
lbound=2 #lower bound
input=$1 #user defined upper bound

if [ -z ${input} ]; then #input not given
    echo "The default upper bound set is 100"
    input=$ubound #set input to default upper bound
elif [ $input -lt $lbound ]; then #input is less than 2
    echo "Input must be greater than 2"
    exit 1 #exit OR you could add a loop that asks for user input until given
fi

for val in `seq ${lbound} ${input}` #loop through lower bound to input(or default); where val is the iterator value
do
    output=(`factor $val`) #I guess we need to use "()" around a command to store the output; otherwise, it runs the actual command
    if [ "${#output[@]}" -eq 2 ]; then
        echo `factor $val`
    fi
done
