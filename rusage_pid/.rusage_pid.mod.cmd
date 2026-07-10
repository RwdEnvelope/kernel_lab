savedcmd_rusage_pid.mod := printf '%s\n'   rusage_pid.o | awk '!x[$$0]++ { print("./"$$0) }' > rusage_pid.mod
