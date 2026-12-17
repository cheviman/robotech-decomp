# pl_mpeg

`pl_mpeg.h`: PL_MPEG, an MPEG-1 video decoder, MP2 audio decoder and MPEG-PS demuxer in one C header, by
Dominic Szablewski (https://github.com/phoboslab/pl_mpeg). MIT: the header says so in its first lines
(`SPDX-License-Identifier: MIT`); `LICENSE` here is the MIT licence's text with its author.

- Taken from: https://raw.githubusercontent.com/phoboslab/pl_mpeg/master/pl_mpeg.h
- On: 17-12-2026 (21:23 UTC)
- Size: 141,424 bytes, 4,439 lines
- SHA-256: `3a8cb30c83c2a1147719c30fe0c8b93da2987aa43140077c575b39aaa75fc2c9`
  (of the file as taken, with LF line ends, as git stores it: `git show HEAD:third_party/pl_mpeg/pl_mpeg.h |
  sha256sum`; a checkout with CRLF line ends hashes otherwise)
- Not changed. Only the raw file was taken, not the repository: the year of its `LICENSE` file is not in
  the header, so it is left out of the copyright line here.

The port uses it in `src/movie/movie_mpeg1.c`, the movie interface's backend for the movies
`tools/assets/movies.py` turns the disc's Bink files into. CMakeLists.txt builds that backend when this
header is here (and `src/movie/movie_none.c`, no movies, when it is not).
