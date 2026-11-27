/* George Delgado
 * gdelgado@pdx.edu
 * cs333
 * lab3
*/

#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <string.h>
#include <stdbool.h>
#include <sys/stat.h>
#include <fcntl.h>
//man times(3type) and man clock_gettime(2) used for timespec struct
#include <time.h>
//man poll(2) used for poll
#include <poll.h>
//man signal(2) used for signal
#include <signal.h>
//man timerfd_create(2) for timerfd
#include <sys/timerfd.h>
//man termios(3) for termios
#include <termios.h>
#include <unistd.h>
//self created header file
#include "rextop.h"

//global variables
volatile sig_atomic_t keep_running = true;
volatile sig_atomic_t sigint = false;

int main(int argc, char *argv[])
{
    //bool is_verbose = false;
    int interval = DEFAULT_INTERVAL;
    int count = DEFAULT_COUNT;
    int width = DEFAULT_WIDTH;
    {
        int opt = 0;

        while((opt = getopt(argc, argv, OPTIONS)) != -1)
        {
            switch(opt)
            {
                case MONITOR:
                    //add method of checking
                    break;
                case INTERVAL:
                    sscanf(optarg, "%d", &interval);
                    break;
                case COUNT:
                    sscanf(optarg, "%d", &count);
                    break;
                case WIDTH:
                    sscanf(optarg, "%d", &width);
                    break;
                case VERBOSE:
                    //is_verbose = true;
                    break;
                case HELP:
                    help(argv[0]);
                    exit(EXIT_FAILURE);
                default:
                    help(argv[0]);
                    fprintf(stderr, "Invalid command line option...\n");
                    exit(EXIT_FAILURE);
                    break;
            }
        }
    }

    if(argc < 1)
    {
        fprintf(stderr, "\nNo arguments provided...");
        exit(INVALID_CMD_OPTION);
    }

    if(optind < argc)
    {
        fprintf(stderr, "\nToo many arguments provided...");
        exit(INVALID_CMD_OPTION);
    }

    //set up signals after getopt loop

    //set up poll
    //will call to poll within loop until condition is met
    {
        //set a counter variable
        //int display_count = 0;
        /*
        while(keep_running)
        {
            //add a sigint catch to identify if the user typed the letter 'q'
            if(sigint)
            {
                //do things
                //AND set keep_running to false
                //keep_running = false;
            }
            //do things
            //increment display counter
        //    ++display_count;

            //call to poll to monitor file descriptors
            //poll();
            {

            }
        }
        */
    }

    //temp print statement
    fprintf(stdout, "\nThe following values arguments have been provided:");
    fprintf(stdout, "\n\t interval: %d, count: %d, width: %d\n", interval, count, width);
}

void help(char *prog_name)
{
    printf("Usage: %s -[%s]", prog_name, OPTIONS);
    printf("\n\t\t-m\t\tonly show your processes, instead of all processes");
    printf("\n\t\t-i #\t\tset the refresh interval, in seconds. Default is 2.");
    printf("\n\t\t-c #\t\tset the count of how many times the output will refressh before exiting. Default is 0 (don't stop)");
    printf("\n\t\t-w #\t\tset the width of texxt to display. Default is 100.");
    printf("\n\t\t-v\t\tminimal verbose output, to stderr");
    printf("\n\t\t-h\t\tdisplay this amazing help and exit");
    printf("\n");
}
