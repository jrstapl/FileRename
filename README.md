# FileRename
A small C++ command line utility for renaming files in a directory. Provides option for recursive search. 

*Requires C++17*

Usage:
```bash
fr -d <input directory> -p <pattern to find in filenames> -t <pattern to replace in names> (Optional: -r (recursive) -v (verbose) --dry-run (print out filename, but do not perform rename))
```

