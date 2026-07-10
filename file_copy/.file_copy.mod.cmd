savedcmd_file_copy.mod := printf '%s\n'   file_copy.o | awk '!x[$$0]++ { print("./"$$0) }' > file_copy.mod
