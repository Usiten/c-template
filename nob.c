#define NOB_EXPERIMENTAL_DELETE_OLD
#define NOB_IMPLEMENTATION
#include "./include/nob.h"

#define FLAG_IMPLEMENTATION
#include "./include/flag.h"

#define SRC_DIR "./src/"
#define BIN_DIR "./bin/"

static void usage_when_wrong_flag(FILE *stream, const char *program_name)
{
    flag_print_error(stream);
    fprintf(stream, "USAGE: %s [OPTIONS] [--] [CFLAGS]\n", program_name);
    fprintf(stream, "     | Run with '-help' flag for a list of available options\n");
}

static void usage(FILE *stream, const char *program_name)
{
    fprintf(stream, "USAGE: %s [OPTIONS] [--] [CFLAGS]\n", program_name);
    flag_print_options(stream);
    fprintf(stream, "TIPS: Use / to quickly disable an option but still parse/type check it. E.g: '%s -/compiler clang'\n", program_name);
}

int main(int argc, char** argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);
    
    const char *program_name = argv[0];

    bool *run           = flag_bool("run", false, "Run the output executable after successful build");
    bool *help          = flag_bool("help", false, "Print this help");
    bool *no_include    = flag_bool("noinclude", false, "Do not pass the includes path to the C compiler");
    char **compiler     = flag_str("compiler", "cc", "Which C compiler to use");   
    char **output       = flag_str("o", "main", "Output executable name");  
    Flag_List *cflags   = flag_list("f", "Additionals C compiler flags. Comma separated for multiples flags at once '-f flag1,flag2,...'"); 
 
    if (!flag_parse(argc, argv)) {
        usage_when_wrong_flag(stderr, program_name);
        exit(1);
    }

    argc = flag_rest_argc();
    argv = flag_rest_argv();
    
    if (*help) {
        usage(stdout, program_name);
        exit(0);
    }
    
    if (!mkdir_if_not_exists(BIN_DIR)) {
        exit(1);
    }
    
    Cmd build_cmd = {0};
    cmd_append(&build_cmd, *compiler);

    for (size_t i = 0; i < cflags->count; ++i) {
        const char *str = cflags->items[i];
        String_View sv = sv_from_cstr(str);
        
        while (sv.count > 0) {
            String_View flag = sv_chop_by_delim(&sv, ',');
            cmd_append(&build_cmd, temp_sprintf(SV_Fmt, SV_Arg(flag))); 
        }
    }

    char *output_exe_path = temp_sprintf("%s%s", BIN_DIR, *output);
    cmd_append(&build_cmd, "-o", output_exe_path);
    cmd_append(&build_cmd, SRC_DIR "main.c");
    
    if (!cmd_run(&build_cmd)) {
        exit(1);
    }

    if (*run) {
        Cmd run_cmd = {0};
        cmd_append(&run_cmd, output_exe_path);

        // Every args after -- in the ./nob OPTIONS ... -- ARGS
        while (argc) {
            const char *arg = shift(argv, argc);
            cmd_append(&run_cmd, arg); 
        }

        if (*no_include == false) {
            cmd_append(&run_cmd, "-I./include/"); 
        }

        if (!cmd_run(&run_cmd))
            exit(1);
    }

    return 0;
}