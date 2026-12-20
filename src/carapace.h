/* carapace.h: the names every file of Carapace shares.
   Carapace is the door between this computer and Claude: tasks come in (only after your y),
   reports go out. It's kept apart from Mask, which is the map and the saves. */
#ifndef CARAPACE_H
#define CARAPACE_H

#define PATH 4096
#define LINE 1024

/* ---- say.c: talking to the person ---- */
void say(const char *fmt, ...);   /* a normal message                    */
void warn(const char *fmt, ...);  /* something to know; work goes on     */
int  fail(const char *fmt, ...);  /* something went wrong; returns 1     */
int  ask(const char *fmt, ...);   /* yes or no; returns 1 for yes        */
extern int yes_to_all;            /* -y: answer yes without asking       */

/* ---- run.c: running other programs (curl, sha256sum, sh) ---- */
extern int dry_run;
extern int verbose;               /* -v: also show each command it runs  */
int run(const char *prog, ...);
int run_argv(char *const argv[]);
int run_capture(char *const argv[], char *out, int size);
int run_lines(char *const argv[], void (*each)(const char *line, void *data), void *data);

/* ---- settings.c: /etc/carapace.conf (or $CARAPACE_CONF) ---- */
struct settings {
    char reports[LINE];  /* the reports repo, OWNER/NAME (tasks and reports) */
    char github[LINE];   /* GitHub's API address                          */
};
extern struct settings S;
int settings_load(void);
int exists(const char *path);

/* ---- the commands, one file each ---- */
int cmd_task(int argc, char **argv);     /* task.c   */
int cmd_report(int argc, char **argv);   /* report.c */

#endif
