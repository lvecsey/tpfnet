
int process_script(FILE *script_fp) {

	int retval;

	char *line;
	size_t len;

	line = NULL;
	len = 0;

	while ((retval = getline(&line,&len,script_fp)) != -1) {

	}

	free(line);

	return 0;

}
