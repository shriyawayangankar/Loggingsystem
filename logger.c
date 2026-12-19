#include "logger.h"
#include "config.h"
#include <stdio.h>
#include <time.h>
#include <string.h>

static int get_level_value(const char *level) {
    if (strcmp(level, "ERROR") == 0) return 1;
    if (strcmp(level, "WARNING") == 0) return 2;
    if (strcmp(level, "INFO") == 0) return 3;
    return 3;
}

void log_message(const char *level, const char *message) {
    // If logging is OFF in config.h, do nothing
    if (!ENABLE_LOGGING) return;

    // If level is higher than allowed, skip it
    // LOG_LEVEL 1 = only ERROR, 2 = ERROR+WARNING, 3 = ALL
    if (get_level_value(level) > LOG_LEVEL) return;

    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        printf("Error opening log file!\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", t);

    fprintf(file, "[%s] [%s] %s\n", timestamp, level, message);
    fclose(file);
}

void log_info(const char *message) {
    log_message("INFO", message);
}

void log_warning(const char *message) {
    log_message("WARNING", message);
}

void log_error(const char *message) {
    log_message("ERROR", message);
}
