# mini-completer README

## Overview
mini-completer is a minimal, K&R-style C program that provides basic file name completion in the current directory. It reads a partial file name from standard input and outputs either the completion suffix (if there's a unique match) or a list of matching file names (one per line if multiple). This tool is designed for integration with shell completion systems, such as zsh, to enhance command line file tab-completion. It matches files case-sensitively and excludes dotfiles by default (as it skips names starting with '.' unless the partial does).

The program is lightweight, uses standard C libraries, and compiles with implicit int support for older compilers. It's ideal for simple, custom completion needs without relying on heavy frameworks.

## Compilation
Use clang or gcc, which handle implicit int in K&R code. Save the source as `min-completer.c`.

- Basic compile:
  ```
  cc -o min-completer min-completer.c
  ```

- Stricter compile (C89 compliance with warnings):
  ```
  cc -std=c89 -pedantic -Wall -o min-completer min-completer.c
  ```

If compilation fails (unlikely on modern systems like macOS), ensure you have the necessary headers from `<dirent.h>`, `<stdio.h>`, `<stdlib.h>`, and `<string.h>`.

## Usage
### Raw Testing
Pipe a partial file name to the executable from the directory you want to complete in. For example, to complete files starting with "fi":
```
echo "fi" | ./min-completer
```
- If one match: Outputs the suffix to append (e.g., "le.txt" becomes "le.txt").
- If multiple matches: Lists full names, one per line.
- If no matches: Outputs nothing and exits.

It handles the last word after a space as the partial (e.g., `echo "ls fi" | ./min-completer` completes "fi").

### Shell Integration (zsh Example)
Add the following to your `~/.zshrc` (replace `~/path/to/min-completer` with the actual path to the binary), then restart your shell or run `source ~/.zshrc`.

```zsh
Zsh_min_completer() {
  local reply
  reply=($(echo -n "$PREFIX" | ~/path/to/min-completer))
  if (( $#reply == 1 )); then
    compadd -P "$IPREFIX" -S "" -q "$reply[1]"
  elif (( $#reply > 1 )); then
    compadd -P "$IPREFIX" -S "" -d reply -a reply
  fi
}

zstyle ':completion:*' completer _min_completer _complete _ignored
```

This sets mini-completer as the primary completer for file names in zsh. For bash or other shells, a similar hook can be adapted—let me know if you need one.

## Customization
The current version matches your original spec exactly: case-sensitive, no dotfiles unless partial starts with '.', line-separated multiples, current directory only.

If you want modifications, specify exactly:
- Case-insensitive matching.
- Include dotfiles (hidden files).
- Space-separated output for multiples instead of line-separated.
- Different directory (e.g., for iCloud Drive at `~/Library/Mobile Documents/com~apple~CloudDocs/`).
- Bash integration hook.
- Other features like subdirectory recursion or file type filtering.

## Limitations
- Fixed buffers: MAX_LINE=1024, MAX_MATCHES=256, MAX_NAME=256—suitable for most use cases but not enormous directories.
- No error handling beyond opendir failure.
- Assumes POSIX-compliant systems (tested on macOS/Linux).

## Credits
Developed with assistance from Grok, created by xAI.

If this README needs tweaks or expansion (e.g., adding license info like MIT), just say the word, Phil.
