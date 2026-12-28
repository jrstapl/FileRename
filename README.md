# FileRename
A small C++ command line utility for renaming files in a directory. Provides option for recursive search and removing the matched pattern. 

Pattern is matched exactly as provided, there is no regular expression matching.

*Requires C++17*
Building:

Requires Cmake. 

```bash
git clone https://github.com/jrstapl/FileRename.git
cd FileRename
cmake -S . -B build
cmake --build build
```

Installing:
It is recommended that you use an install prefix which does not require elevated permissions for install. This would typically be a `.local` folder in your user directory which is already on your path.

For example, on Windows:
```powershell
cmake --install .\build --prefix C:\Users\<username>\.local
```

Alternatively, if you do not have a `.local` folder and do not wish to create one, you may have a bin folder already in your AppData directory. Otherwise, you can install using the default prefix, which will be `C:\Program Files\FileRename`, and you can add this folder to your path.

On Linux, you likely will have a user/.local folder which would be:
```bash
cmake --install ./build --prefix /home/<username>/.local
```

The default prefix on linux is `/usr/local` which may require elevated permissions depending on your system. 


Usage:
```bash
fr -d <input directory> -p <pattern to find in filenames> -t <pattern to replace in names> [Optional: -r (recursive) -v (verbose) --remove (remove the matched pattern from the filename) --dry-run (print out filename, but do not perform rename)]
```

Usage Notes:
- It is generally recommended to `--dry-run` before you perform the rename to ensure that you do not leave your files in a mangled state.
- If `--remove` is provided, any argument passed to `-t` will be ignored.
