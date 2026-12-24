/* Additional stage for the fTPM/IMA test initramfs. */
#include <errno.h>
#include <fcntl.h>
#include <net/if.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <sys/mount.h>
#include <sys/socket.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <unistd.h>

static int
start_loopback(void)
{
    struct ifreq ifr = { .ifr_name = "lo" };
    int fd, rc;

    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
	return -1;
    }
    rc = ioctl(fd, SIOCGIFFLAGS, &ifr);
    if (!rc) {
	ifr.ifr_flags |= IFF_UP;
	rc = ioctl(fd, SIOCSIFFLAGS, &ifr);
    }
    close(fd);
    return rc;
}

int
epm_guest(const char *which)
{
    int fd, status;
    pid_t pid;

    /* Keep stdout and stderr on the IMA helper's /dev/kmsg descriptors. */
    fd = open("/keystone-driver.ko", O_RDONLY);
    if (fd < 0 || syscall(SYS_finit_module, fd, "", 0)) {
	perror("Keystone module");
	return 1;
    }
    close(fd);
    if (mount("proc", "/proc", "proc", 0, NULL) && errno != EBUSY) {
	perror("proc");
	return 1;
    }
    if (which[1] == '4' && start_loopback()) {
	perror("loopback");
	return 1;
    }

    if (!access("/epm-pool", F_OK)) {
	setenv("EPM_MODE", "pool", 1);
    } else {
	setenv("EPM_MODE", "baseline", 1);
    }
    pid = fork();
    if (!pid) {
	execl("/usr/bin/python3.13", "python3.13", "-B", "-S", "-u",
	      "/opt/epm/run.py", "--mode", getenv("EPM_MODE"), which,
	      "--tls", "/opt/tls_sample", (char *)NULL);
	perror("exec python");
	_exit(127);
    }
    if (pid < 0 || waitpid(pid, &status, 0) != pid || !WIFEXITED(status)) {
	return 1;
    }
    return WEXITSTATUS(status);
}
