#!/usr/bin/bash

ARGS=$1

OUTDIR="docs"
mkdir -p $OUTDIR
for doc in \
  "0022_names" \
  "0042_words" \
  "0054_poker" \
  "0059_cipher" \
  "0067_triangle" \
  "0079_keylog" \
  "0081_matrix" \
  "0082_matrix" \
  "0083_matrix" \
  "0089_roman" \
  "0096_sudoku" \
  "0098_words" \
  "0099_base_exp" \
; do
  if [ ! -f "$OUTDIR/$doc.txt" ]; then
    wget -P $OUTDIR https://projecteuler.net/resources/documents/$doc.txt > /dev/null 2>&1
  fi
done

EXECDIR="bin"
mkdir -p $EXECDIR
make $ARGS > /dev/null 2>&1

for exe in $(find "$EXECDIR" -maxdepth 1 -type f -executable | sort); do
  echo -n "$exe: "
  "$exe"
done

make clean > /dev/null 2>&1
