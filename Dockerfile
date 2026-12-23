FROM ubuntu:latest

RUN apt-get update && \
    apt-get install -y --no-install-recommends \
    build-essential \
    gcc \
    g++ \
    clang \
    valgrind \
    make \
    git \
    lcov

WORKDIR /workspace

CMD [ "bash" ]