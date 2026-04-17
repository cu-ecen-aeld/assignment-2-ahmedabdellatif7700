#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <syslog.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Error: two arguments required\n");
    return 1;
  }

  const char *writefile = argv[1];
  const char *writestr = argv[2];

  openlog("writer", 0, LOG_USER);

  syslog(LOG_DEBUG, "Writing %s to %s", writestr, writefile);

  int fd = open(writefile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd == -1) {
    syslog(LOG_ERR, "Error: could not open file %s: %s", writefile,
           strerror(errno));
    closelog();
    return 1;
  }

  ssize_t len = strlen(writestr);
  ssize_t written = write(fd, writestr, len);
  if (written != len) {
    syslog(LOG_ERR, "Error: could not write file %s: %s", writefile,
           strerror(errno));
    close(fd);
    closelog();
    return 1;
  }

  if (close(fd) == -1) {
    syslog(LOG_ERR, "Error: could not close file %s: %s", writefile,
           strerror(errno));
    closelog();
    return 1;
  }

  closelog();
  return 0;
}
