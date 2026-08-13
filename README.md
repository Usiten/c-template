# C Project Template
I've built this project bootstrap so many times, now there's a template


## How To Use
```bash
cc -o nob nob.c
./nob
./nob -help

# Pass arguments to the executable if it is ran from the build system
./nob -run -- Foo
Hello, Foo!

# Pass additional C Flags
# Comma separated if multiple flags are passed in one '-f' 
./nob -compiler gcc -f -Wall,-Wextra -f -stc=c11

# Disable a flag with the / syntax. Will type check and parse the option but will use the default value
# Very useful to quickly disable one or more options without deleting them completely from the command line
./nob -/compiler gcc 

# For instance, it allows to diable a block of C Flags. 
# E.g: Will disable '-Wall -Wextra -pedantic' but still pass -std=c11
./nob -/f -Wall,-Wextra,-pedantic -f -stc=c11
```

## Dependencies

[flag.h](https://github.com/tsoding/flag.h/tree/master) and [nob.h](https://github.com/tsoding/nob.h/tree/master), courtesy of [Tsoding](https://github.com/tsoding) under MIT License.
[stb_ds.h](https://github.com/nothings/stb/blob/master/stb_ds.h) courtesy of [Nothings](https://github.com/nothings/) under MIT License.
For more information on individual licenses, see each file own declaration.