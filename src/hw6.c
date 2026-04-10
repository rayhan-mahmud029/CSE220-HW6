// Name: Rezwan Mahmud
// Student ID: 117681350

#include "../include/hw6.h"

// check if character is word boundary
bool is_boundary(char c) {
    return isspace(c) || ispunct(c) || c == '\0';
}

int main(int argc, char *argv[]) {

    // 1. check minimum arguments
    if (argc < 7){
        return MISSING_ARGUMENT;
    }
    
    // variables to store command line arguments
    char *search = NULL;
    char *replace = NULL;
    char *line_range = NULL;

    bool wildcard = false;

    char *infile = argv[argc - 2];
    char *outfile = argv[argc - 1];

    // flags to track duplicates
    bool s_flag = false, r_flag = false, l_flag = false, w_flag = false;

    // flags to track missing values
    bool s_missing = false, r_missing = false, l_missing = false;

    // 2. parse command line arguments with getopt
    opterr = 0;
    optind = 1;

    int opt;
    while ((opt = getopt(argc, argv, ":s:r:l:w")) != -1) {

        if (opt == 's') {

            if (s_flag) return DUPLICATE_ARGUMENT;
            s_flag = true;

            if (optarg == NULL || optarg[0] == '-') {
                s_missing = true;
            } else {
                search = optarg;
            }
        }

        else if (opt == 'r') {

            if (r_flag) return DUPLICATE_ARGUMENT;
            r_flag = true;

            if (optarg == NULL || optarg[0] == '-') {
                r_missing = true;
            } else {
                replace = optarg;
            }
        }

        else if (opt == 'l') {

            if (l_flag) return DUPLICATE_ARGUMENT;
            l_flag = true;

            if (optarg == NULL || optarg[0] == '-') {
                l_missing = true;
            } else {
                line_range = optarg;
            }
        }

        else if (opt == 'w') {

            if (w_flag) return DUPLICATE_ARGUMENT;
            w_flag = true;

            wildcard = true;
        }

        else if (opt == ':') {

            if (optopt == 's') {
                if (s_flag) return DUPLICATE_ARGUMENT;
                s_flag = true;
                s_missing = true;
            }

            else if (optopt == 'r') {
                if (r_flag) return DUPLICATE_ARGUMENT;
                r_flag = true;
                r_missing = true;
            }

            else if (optopt == 'l') {
                if (l_flag) return DUPLICATE_ARGUMENT;
                l_flag = true;
                l_missing = true;
            }
        }

        // ignore unknown options and their behavior silently
    }

    // 3. check input file
    FILE *in = fopen(infile, "r");
    if (in == NULL) {
        return INPUT_FILE_MISSING;
    }

    // 4. check output file
    FILE *out = fopen(outfile, "w");
    if (out == NULL) {
        fclose(in);
        return OUTPUT_FILE_UNWRITABLE;
    }

    // 5. check -s argument
    if (!s_flag || s_missing || search == NULL) {
        fclose(in); fclose(out);
        return S_ARGUMENT_MISSING;
    }

    // 6. check -r argument
    if (!r_flag || r_missing || replace == NULL) {
        fclose(in); fclose(out);
        return R_ARGUMENT_MISSING;
    }

    // default line range
    long start = 1;
    long end = 1000000;

    // 7. validate -l
    if (l_flag) {

        if (l_missing || line_range == NULL) {
            fclose(in); fclose(out);
            return L_ARGUMENT_INVALID;
        }

        char temp[100];
        strcpy(temp, line_range);

        char *a = strtok(temp, ",");
        char *b = strtok(NULL, ",");

        if (a == NULL || b == NULL) {
            fclose(in); fclose(out);
            return L_ARGUMENT_INVALID;
        }

        start = strtol(a, NULL, 10);
        end   = strtol(b, NULL, 10);

        if (start == 0 || end == 0 || start > end) {
            fclose(in); fclose(out);
            return L_ARGUMENT_INVALID;
        }
    }

    // 8. wildcard validation
    if (wildcard && search != NULL)  {

        int star_count = 0;

        for (int i = 0; search[i]; i++) {
            if (search[i] == '*') star_count++;
        }

        if (star_count != 1) {
            fclose(in); fclose(out);
            return WILDCARD_INVALID;
        }

        if (!(search[0] == '*' || search[strlen(search) - 1] == '*')) {
            fclose(in); fclose(out);
            return WILDCARD_INVALID;
        }
    }

    // 9. process file
    char line[MAX_LINE];
    int line_num = 1;

    while (fgets(line, MAX_LINE, in)) {

        if (line_num >= start && line_num <= end) {

            char new_line[1000];
            new_line[0] = '\0';

            // normal replace
            if (!wildcard) {

                char *pos = line;
                char *match;

                while ((match = strstr(pos, search)) != NULL) {
                    strncat(new_line, pos, match - pos);
                    strcat(new_line, replace);
                    pos = match + strlen(search);
                }

                strcat(new_line, pos);
            }

            // wildcard replace
            else {

                int i = 0;
                int len = strlen(line);

                bool is_prefix = (search[strlen(search) - 1] == '*');
                bool is_suffix = (search[0] == '*');

                char key[50];

                if (is_prefix) {
                    strncpy(key, search, strlen(search) - 1);
                    key[strlen(search) - 1] = '\0';
                } else {
                    strcpy(key, search + 1);
                }

                while (i < len) {

                    if (isalnum(line[i])) {

                        int start_idx = i;

                        while (i < len && isalnum(line[i])) i++;

                        int word_len = i - start_idx;

                        char word[100];
                        strncpy(word, &line[start_idx], word_len);
                        word[word_len] = '\0';

                        bool match = false;

                        if (is_prefix) {
                            if (strncmp(word, key, strlen(key)) == 0)
                                match = true;
                        }

                        else if (is_suffix) {
                            int wl = strlen(word);
                            int kl = strlen(key);

                            if (wl >= kl && strcmp(word + (wl - kl), key) == 0)
                                match = true;
                        }

                        if (match) {
                            strcat(new_line, replace);
                        } else {
                            strncat(new_line, word, word_len);
                        }
                    }
                    else {
                        strncat(new_line, &line[i], 1);
                        i++;
                    }
                }
            }

            fputs(new_line, out);
        }
        else {
            fputs(line, out);
        }

        line_num++;
    }

    // close files
    fclose(in);
    fclose(out);

    return 0;
}