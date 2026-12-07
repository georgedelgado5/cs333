#!/bin/bash

#George Delgado
#Vepa Babayev
#Trinh Le
#

show_help()
{
    printf "%s" "$0" && printf " [-h] [-b <begin>] [-e <end>] [-v]\n"
    printf "Today's date is %s\n" "$(date)"
}

beg=1
end=10
while getopts "he:b:v" OPT
do
    case "${OPT}" in
        h)
            show_help
            exit 0
            ;;
        b)
            if [ $((OPTARG)) -lt 1 ]; then
                continue
            else
                beg=${OPTARG}
            fi
            ;;
        e)
            if [ $((OPTARG)) -gt 100 ]; then
                show_help
            else
                end=${OPTARG}
            fi
            ;;
        v)
            printf "Begin value = " && printf "%s       " "$beg" && printf "End value = " && printf "%s\n" "$end"
            ;;
    esac
done

for val in `seq ${beg} ${end}`
do
    ./aphid "$((val))"
    status=$?
    case "$((status))" in
        0)
            echo "${val} was successful"
            ;;
        1)
            #this is not complete; needs fixing
            if [ "$((beg))" -eq 1 ]; then
                echo "$((val)) returned $((status))"
            fi
            #echo "No argument provided..."
            ;;
        2)
            #echo "Invalid argument..."
            ;;
        3)
            #echo "Program failed..."
            ;;
    esac
done




