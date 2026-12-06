# Conway's Game of Life

My own implementation of Conway's Game of Life.

Nothing really impressive, I just wanted to code something without any use of AI.

![showcase](./assets/showcase.gif)

## How to build

1. Clone the repo
```bash
git clone https://github.com/AdamBurdik/gol.git && cd gol
```

2. Build the project (linux)
```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

**How to build on windows?**

no idea, just use github action
