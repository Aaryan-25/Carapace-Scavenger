/* settings.c: Carapace's settings, from /etc/carapace.conf (or the file in $CARAPACE_CONF).
   Lines of  key = value, # for notes. Every setting has a default, so the file can be missing. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carapace.h"

struct settings S;

static char *trim(char *s)
{
    char *end;
    while (isspace((unsigned char)*s))
        s++;
    end = s + strlen(s);
    while (end > s && isspace((unsigned char)end[-1]))
        *--end = 0;
    return s;
}

int settings_load(void)
{
    const char *file = getenv("CARAPACE_CONF") ? getenv("CARAPACE_CONF") : "/etc/carapace.conf";
    char line[LINE], *eq, *key;
    int n = 0;
    FILE *f;

    snprintf(S.reports, sizeof S.reports, "Aaryan-25/golem-reports");
    snprintf(S.github,  sizeof S.github,  "https://api.github.com");
    if (!(f = fopen(file, "r")))
        return 0;
    while (fgets(line, sizeof line, f)) {
        n++;
        if (*trim(line) == '#' || !(eq = strchr(line, '=')))
            continue;
        *eq = 0;
        key = trim(line);
        if (!strcmp(key, "reports"))
            snprintf(S.reports, sizeof S.reports, "%s", trim(eq + 1));
        else if (!strcmp(key, "github"))
            snprintf(S.github, sizeof S.github, "%s", trim(eq + 1));
        else
            warn("carapace.conf line %d: unknown setting '%s'", n, key);
    }
    fclose(f);
    return 0;
}

/* Is there something at PATH? */
#include <sys/stat.h>
int exists(const char *path)
{
    struct stat st;
    return stat(path, &st) == 0;
}
