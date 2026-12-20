/* report.c: send a report to your reports repo, so Claude can read what happened.
     carapace report setup     keep your GitHub token (once)
     carapace report           send a short report about this computer
     carapace report FILE      the same, with FILE added at the end (carapace task uses this)
   A report has: when, this computer's name and kernel, your saves, and FILE. Nothing from your home. */
#include <stdio.h>
#include <string.h>
#include <sys/utsname.h>
#include <time.h>
#include <unistd.h>
#include "carapace.h"

int gh_setup(void);
int gh_work_dir(void);
const char *gh_work(void);
int gh_put(const char *path, const char *file, const char *message);

/* Copy the file at FROM to the end of OUT. */
static void add_file(FILE *out, const char *from)
{
    char line[LINE];
    FILE *in = fopen(from, "r");
    if (!in) {
        fprintf(out, "(could not read %s)\n", from);
        return;
    }
    while (fgets(line, sizeof line, in))
        fputs(line, out);
    fclose(in);
}

/* Send FILE (or nothing extra) as a report. Used by carapace task too. */
int report_send(const char *extra)
{
    char name[128], when[32], path[PATH], body[PATH], message[160], host[64] = "computer";
    struct utsname u;
    time_t now = time(NULL);
    FILE *out;
    int code;

    if (gh_work_dir())
        return 1;
    gethostname(host, sizeof host - 1);
    strftime(when, sizeof when, "%Y-%m-%d_%H-%M-%S", localtime(&now));
    snprintf(name, sizeof name, "%s_%s", when, host);

    /* The report, written first to a file. */
    snprintf(body, sizeof body, "%s/report.txt", gh_work());
    out = fopen(body, "w");
    if (!out)
        return fail("could not write the report");
    fprintf(out, "== Carapace report: %s\n", name);
    if (uname(&u) == 0)
        fprintf(out, "== Kernel: %s %s %s\n", u.sysname, u.release, u.machine);
    fflush(out);
    {
        /* Mask's saves, if Mask is here: mask list, into the report */
        char *list_argv[] = { "mask", "list", NULL };
        int keep = dup(STDOUT_FILENO);
        fprintf(out, "== Saves (mask list)\n");
        fflush(out);
        dup2(fileno(out), STDOUT_FILENO);
        if (run_argv(list_argv) != 0)
            printf("(Mask isn't here, or has no saves)\n");
        fflush(stdout);
        dup2(keep, STDOUT_FILENO);
        close(keep);
    }
    if (extra) {
        fprintf(out, "== %s\n", strstr(extra, "task-result") ? "The task's result" : extra);
        add_file(out, extra);
    }
    fclose(out);

    /* Up it goes, as reports/NAME.txt. */
    snprintf(path, sizeof path, "reports/%s.txt", name);
    snprintf(message, sizeof message, "report %s", name);
    code = gh_put(path, body, message);
    unlink(body);
    if (code == 201 || code == 200) {
        say("sent: %s (in %s)", path, S.reports);
        return 0;
    }
    if (code == 0)
        return fail("couldn't send the report: no internet");
    return code < 0 ? 1 : fail("couldn't send the report (GitHub said %d)", code);
}

int cmd_report(int argc, char **argv)
{
    if (argc > 1 && strcmp(argv[1], "setup") == 0)
        return gh_setup();
    return report_send(argc > 1 ? argv[1] : NULL);
}
