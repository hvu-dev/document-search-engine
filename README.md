# XML-based file search engine using [TF-IDF](https://en.wikipedia.org/wiki/Tf%E2%80%93idf)

A simple and fast way search engine using Term Frequency - Inverse Document Frequency for XML-based files.

## Run instruction

1. Install `make`.
2. Run `make` to compile the source code
3. Put your files in `./data` and run `make run` or run `./SearchEngine <data_dir>`

The engine will index your files and waiting for commands. Currently, there are 2 commands: `find` and `exit`.

-   `find` is dedicated for searching term (or even a sentence), the engine will output the "matching score" along with the path of the file.

```
# Example
find glDisableVertexAttribArray
```

-   `exit` (or `Ctrl + C`) will exit the program.

## Reference:

-   [Tsoding Daily](https://www.youtube.com/watch?v=hm5xOJiVEeg)
