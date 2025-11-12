# Project Euler Solutions

[![LICENSE](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE.md)
[![CONTACT](https://img.shields.io/badge/contact-michael.yao%40pennmedicine.upenn.edu-blue)](mailto:michael.yao@pennmedicine.upenn.edu)

Sharing my personal C++14 solutions to Problems 1-100 from [Project Euler](http://projecteuler.net/).

## Commands

A Dockerfile is provided. You can build the image by running

```bash
docker build -t cpp .
```

and then start a container by running

```bash
docker run -it --rm -v $(pwd):/workspace cpp
```

To solve a particular problem number `xxx` between `001` and `100` (inclusive), you can run

```bash
bash solve.sh xxx
```

To solve all the problems between `001` and `100` (inclusive), you can run

```bash
bash solve.sh
```

## Contact

Questions and comments are welcome. Suggestions can be submitted through GitHub issues. Contact information is linked below.

[michael.yao@pennmedicine.upenn.edu](mailto:michael.yao@pennmedicine.upenn.edu)

## License

This repository is MIT licensed (see [LICENSE](LICENSE)).
