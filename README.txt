
This is some dumb PNG chunk parser.

It can show basic information about the chunks, like the type or length, and
for certain types of chunks, it can show more about the data part.


Example:

    $ ./png pattie.png
    Filename: pattie.png
    Signature: OK
    Chunk:
      Length: 13
      Type: IHDR
      Data:
        Width:              1310
        Height:             1965
        Bit depth:          8
        Color type:         2
        Compression method: 0
        Filter method:      0
        Interlace method:   0
      CRC: 2633812706

    (...)

    Chunk:
      Length: 0
      Type: IEND
      Data:
        -
      CRC: 2923585666
