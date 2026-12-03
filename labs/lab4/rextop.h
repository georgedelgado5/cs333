/* George Delgado
 * gdelgado@pdx.edu
 * cs333
 * lab4
 *
 * Includes source code from Chaney's header file
*/

#pragma once

#ifndef _REXTOP_H
#define _REXTOP_H

//********************************* copied from Chaney's rextop.h file ************************************
//*********************************************************************************************************
// This is the value you pass to printf() to clear the screen each time
// before an display update.
# define CLEAR_SCREEN "\033[2J\033[H"


# define UPTIME        "echo -n 'uptime' ; uptime ;"
# define PS_COLS        "user:15,pid,ppid,thcount,ni,pri,psr,cuu,stat,cmd "
# define PS_SORT       " --sort=-cuu "
# define PROC_ALL      "-eo"
# define PROC_ME       "-xo"
# define PS_ALL        "ps " PROC_ALL PS_COLS PS_SORT
# define PS_ME         "ps " PROC_ME PS_COLS PS_SORT
# define NO_ROOT       "| grep -ve '^root'"
# define LINES_DEFAULT "25"
# define HEAD_N        "| head -n " LINES_DEFAULT

# define CMD_ALL       UPTIME PS_ALL NO_ROOT HEAD_N
# define CMD_ME        UPTIME PS_ME NO_ROOT HEAD_N


# define COWSAY_BIN   "/usr/games/cowsay "
# define COWSAY_CHAR  " -f vader "
# define COWSAY_SAY   " -W 45 I wasted time, and now doth time waste me. For now hath time made me his numbering clock... Richard II, Act V, Scene 5"
//# define COWSAY_SAY   " These aren't the droids you're looking for."
# define COWSAY_CMD   COWSAY_BIN COWSAY_CHAR COWSAY_SAY
//*********************************************************************************************************
//*********************************************************************************************************

#define MONITOR 'm'
#define INTERVAL 'i'
#define COUNT 'c'
#define WIDTH 'w'
#define VERBOSE 'v'
#define HELP 'h'
#define OPTIONS "i:c:w:vhm"

//add defualt values
#define QUIT "q"
#define BUFLEN 10
#define MAX_BUFLEN 6000 //from Chaney
#define DEFAULT_NUM_PROC 25 
#define DEFAULT_INTERVAL 2 //seconds
#define MAX_INTERVAL 10 //from Chaney              
#define DEFAULT_COUNT 0 //don't stop
#define FALLBACK_COUNT 5 //copied from Chaney's header file                    
#define DEFAULT_WIDTH 100

#define NUM_OF_FDS 2
#define TIMERFD_NO 1
#define TIMEOUT_PARAM -1

//user defined methods
void help(char *);
void handle_signals(int);
#endif // _REXTOP_H
