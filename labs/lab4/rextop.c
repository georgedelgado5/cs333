/* George Delgado
 * gdelgado@pdx.edu
 * cs333
 * lab4
 *
 *  The purpose of this program is to create a "top"-like utility.
 *
*/

#include <stdio.h>
#include <stdlib.h>
//man stdint.h(7posix) for uint_t types
#include <stdint.h>
#include <getopt.h>
#include <string.h>
#include <stdbool.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
//man times(3type) and man clock_gettime(2) used for timespec struct
#include <time.h>
//man poll(2) used for poll
#include <poll.h>
//man signal(2) used for signal ALSO, see man signal(7) for more on signal values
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
    bool is_verbose = false;
    bool to_monitor = false;
    int interval = DEFAULT_INTERVAL;
    int count = DEFAULT_COUNT;
    int width = DEFAULT_WIDTH;

    struct sigaction act = { 0 };
    struct termios original_termios;
    struct termios new_termios;
    struct timespec now;
    struct itimerspec timerspec;
    int timer_fd = -1;
    struct pollfd fds[NUM_OF_FDS];

    {
        int opt = 0;

        while((opt = getopt(argc, argv, OPTIONS)) != -1)
        {
            switch(opt)
            {
                case MONITOR:
                    to_monitor = true;
                    break;
                case INTERVAL:
                    if(0 == sscanf(optarg, "%d", &interval))
                    {
                        interval = DEFAULT_INTERVAL;
                    }
                    break;
                case COUNT:
                    if(0 == sscanf(optarg, "%d", &count)) 
                    {
                        count = FALLBACK_COUNT;
                    }
                    break;
                case WIDTH:
                    if(0 == sscanf(optarg, "%d", &width))
                    {
                        width = DEFAULT_WIDTH;
                    }
                    break;
                case VERBOSE:
                    is_verbose = true;
                    break;
                case HELP:
                    help(argv[0]);
                    exit(EXIT_SUCCESS);
                default:
                    help(argv[0]);
                    fprintf(stderr, "Invalid command line option...\n");
                    exit(EXIT_FAILURE);
                    break;
            }
        }
    }

    if(optind < argc)
    {
        fprintf(stderr, "\nToo many arguments provided...");
        exit(EXIT_FAILURE);
    }

    if(is_verbose)
    {
        printf("interval: %-d\n", interval);
        printf("count   : %-d\n", count);
        printf("width   : %-d\n", width);
    }

    if(interval > MAX_INTERVAL)
    {
        interval = MAX_INTERVAL;
    }

    if(width > DEFAULT_WIDTH)
    {
        width = DEFAULT_WIDTH;
    }
    
    //set up signals after getopt loop -> see man sigaction(2)
    act.sa_handler = handle_signals;
    //must call sigaction to register SIGQUIT and SIGINT signals
    sigaction(SIGINT, &act, NULL);
    sigaction(SIGQUIT, &act, NULL);

    //configure 'q' to quit instead of ctrl+C (^C)
    //termios stuff from lab instructions...
    tcgetattr(STDIN_FILENO, &original_termios);
    new_termios = original_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    new_termios.c_cc[VMIN] = 1;
    new_termios.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
    
    //set timer stuff from lab instructions...
    clock_gettime(CLOCK_REALTIME, &now);
    timerspec.it_value.tv_sec = now.tv_sec + 1;
    timerspec.it_value.tv_nsec = now.tv_nsec;
    timerspec.it_interval.tv_sec = interval;
    timerspec.it_interval.tv_nsec = 0;
    timer_fd = timerfd_create(CLOCK_REALTIME, 0);

    //file descriptor stuff from lab instructions...
    fds[STDIN_FILENO].fd = STDIN_FILENO;
    fds[STDIN_FILENO].events = POLLIN;
    fds[TIMERFD_NO].fd = timer_fd;
    fds[TIMERFD_NO].events = POLLIN;
    
    if(timer_fd == -1)
    {
        fprintf(stderr, "\nFailed to create time file descriptor...");
        exit(EXIT_FAILURE);
    }
    timerfd_settime(timer_fd, TFD_TIMER_ABSTIME, &timerspec, NULL);

    //set up poll
    {
        int ret;
        int counter = 0;

        //only if count = 0 -> don't stop
        if(count == DEFAULT_COUNT)
        {
            counter = -1;
        }

        while(keep_running)
        {
            //check if we have met counter
            if(counter == count)
            {
                printf(CLEAR_SCREEN);
                break;
            }

            //returns the number of file descriptors that are available to read without blocking. 
            ret = poll(fds, NUM_OF_FDS, TIMEOUT_PARAM);
            //the following section is used for "ctrl+C"; instead of quitting, we keep the loop running and run the system() command
            //handle_signals updates sigint to true for us to call on system() command, we then immediately reset sigint
            if(ret < 0)
            {
                //if signal is SIGINT, call the `system()` function using `system(COWSAY_CMD)`
                //  Can be checked with "sigint" variable set in the signal handler
                //  IMPORTANT: the "sigint" variable must be reset
                if(sigint)
                {
                    system(COWSAY_CMD);
                    sigint = false;
                }
            }

            //a timeout occurred with the call to `poll()`.
            //  This should NEVER occur in your code -> "TIMEOUT_PARAM" was specified for the timeout parameter
            //      see rextop.h for TIMEOUT_PARAM
            if(ret == 0)
            {
                //receive timeout notifications from `timerfd` 
                fprintf(stderr, "\nA timeout occurred...");
                close(timer_fd);
                tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
                exit(EXIT_FAILURE);
            }

            //one or more file descriptors monitored by `poll()` are ready to have a value `read()`
            //the following section is used for 'q' as a quit method; whereas the handle_signals method handles "ctrl+\"
            if(ret > 0)
            {
                FILE *file = NULL;
                char key[BUFLEN] = {'\0'};
                
                //check if STDIN_FILENO is ready for read
                if(fds[STDIN_FILENO].revents & POLLIN)
                {
                    //only read '1' byte
                    if(-1 == read(STDIN_FILENO, &key, 1))
                    {
                        fprintf(stderr, "\nFailed to read from stdin");
                        tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
                        exit(EXIT_SUCCESS);
                    }

                    //if signal is SIGQUIT, the signal handler will set "keep_running" variable to false and will get checked at the top of the while loop
                    if(strcmp(key, QUIT) == 0)
                    {
                        keep_running = false;
                    }
                }

                //check if `timerfd` went off
                if(fds[TIMERFD_NO].revents & POLLIN)
                {
                    //per Chaney, nothing to do with read data because we already know the timer went off
                    char *cmd = CMD_ALL;
                    char buffer[MAX_BUFLEN] = {'\0'};
                    
                    //clear data
                    uint64_t expirations = 0; 
                    if(-1 == read(timer_fd, &expirations, sizeof(expirations)))
                    {
                        fprintf(stderr, "\nFailed to read timerfd...");
                        close(timer_fd);
                        tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
                        exit(EXIT_FAILURE);
                    }
                    
                    //clear screen
                    printf(CLEAR_SCREEN);

                    //process command output in a `popen()` loop
                    //`popen()` loop
                    //1. call `popen` with either CMD_ME or CMD_ALL
                    //  - depends on command line option "-m"
                    //2. process data from stream
                    //  - Chaney used simple while loop with `fgets()`
                    //3. call `pclose()` on the stream returned from `popen()`
                    //  - IMPORTANT: forgetting to do this WILL result in memory leaks

                    if(to_monitor)
                    {
                        cmd = CMD_ME;
                    }

                    if((file = popen(cmd, "r")) != NULL)
                    {
                        while((fgets(buffer, MAX_BUFLEN, file)) != NULL)
                        {
                            if(strlen(buffer) > (size_t) width)
                                    {
                                        buffer[width] = '\n';
                                        buffer[width + 1] = '\0';
                                    }
                                    //add width option formatting here
                                    printf("%s", buffer);
                        }
                        pclose(file);
                    }
                }

            }
            //increment counter
            if(count != DEFAULT_COUNT)
            {
                ++counter;
            }
        }
    }

    //reset terminal attributes back to initial settings - per Chaney's lab instructions
    tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
    exit(EXIT_SUCCESS);
}

void handle_signals(int sig)
{
    if(sig == SIGQUIT)
    {
        keep_running = false;
    }
    if(sig == SIGINT)
    {
        sigint = true;
    }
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
