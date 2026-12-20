/* main.c: carapace COMMAND ... : find the command and run it. */
#include <stdio.h>
#include <string.h>
#include "carapace.h"

static int help(void)
{
    puts("carapace: the door between this computer and Claude\n\n"
         "  carapace task [show]              show Claude's task, and run it only if you type y\n"
         "  carapace report [FILE] | setup    send a report to your reports repo (setup: your GitHub token, once)\n"
         "  carapace-update                   get the newest Golem (a separate script)\n\n"
         "  -v  also show each command it runs     -y  answer yes without asking");
    return 0;
}

int main(int argc, char **argv)
{
    struct { const char *name; int (*run)(int, char **); } cmds[] = {
        { "task", cmd_task }, { "report", cmd_report },
    };
    while (argc > 1 && argv[1][0] == '-' && argv[1][1] && !argv[1][2]) {
        if (argv[1][1] == 'v') verbose = 1;
        else if (argv[1][1] == 'y') yes_to_all = 1;
        else break;
        argv++, argc--;
    }
    if (argc < 2 || !strcmp(argv[1], "help") || !strcmp(argv[1], "--help"))
        return help();
    settings_load();
    for (size_t i = 0; i < sizeof cmds / sizeof cmds[0]; i++)
        if (!strcmp(argv[1], cmds[i].name))
            return cmds[i].run(argc - 1, argv + 1);
    fprintf(stderr, "carapace: no command '%s' (try: carapace help)\n", argv[1]);
    return 1;
}
