savedcmd_list.mod := printf '%s\n'   list.o | awk '!x[$$0]++ { print("./"$$0) }' > list.mod
