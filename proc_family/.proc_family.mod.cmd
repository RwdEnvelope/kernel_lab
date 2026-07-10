savedcmd_proc_family.mod := printf '%s\n'   proc_family.o | awk '!x[$$0]++ { print("./"$$0) }' > proc_family.mod
