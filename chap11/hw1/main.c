#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

void (*signal(int signo, void (*handler)(int)))(int)
{
    struct sigaction act, oldact;

    act.sa_handler = handler;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;

    if (sigaction(signo, &act, &oldact) < 0)
        return SIG_ERR;

    return oldact.sa_handler;
}

void alarmHandler(int signo)
{
    write(STDOUT_FILENO, "Wake up\n", 8);
    _exit(0);
}

int main()
{
    int i = 1;

    signal(SIGALRM, alarmHandler);
    alarm(5);

    while (1)
    {
        sleep(1);
        printf("%d second\n", i++);
        fflush(stdout);
    }

    return 0;
}
