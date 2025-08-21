<p align="center"><img src="https://github.com/RenzoAlessandro/UCSP-Assets/blob/main/HashedcubesParallel/banner-ph.png?raw=true" width=1000></p>

# Parallel Hashedcubes

The interactive exploration and visualization of large spatio-temporal data sets in real time has become an increasingly complex and relevant task with the passage of time, this is mainly due to the increase in both volume and dimensionality. One of the current solutions is the Hashedcubes, a modern indexing methodology for querying and exporing such data sets. Hashedcubes uses a hierarchical partial ordering scheme combined with the notion of pivots which require the only increase in memory. However, one of the disadvantages in the construction of this methodology is the time required to perform the hierarchical ordering, which increases as the number of the added dimensions. It is for this reason that we propose a new method to build the Hashedcubes that makes use of all the computational capacity available, such as parallelism, through task independence and dynamic load balancing to perform the ordering of the Hashedcubes in each available thread.

## 1. Code composition

| Name                                                                          | Purpose                                                                                 |
| ----------------------------------------------------------------------------- | --------------------------------------------------------------------------------------- |
| [`data`](https://github.com/RogerPA/hashedcubes-threads/tree/main/data)       | Synthetic and real-world multidimensional `.nds` dataset.                               |
| [`include`](https://github.com/RogerPA/hashedcubes-threads/tree/main/include) | Header files of dynarray.                                                               |
| [`schemas`](https://github.com/RogerPA/hashedcubes-threads/tree/main/schemas) | Schemas, each `.json` file specifies the dimensions, the value of the bins and offsets. |
| [`source`](https://github.com/RogerPA/hashedcubes-threads/tree/main/source)   | Source files.                                                                           |

## 2. Building

### 2.1 Prerequisites

Parallel Hashedcubes requires `boost 1.70` or higher.

#### 2.1.1 Build and Install Boost Library Binary

Issue the following commands:

```bash
cd path/to/boost_1_70_0
./bootstrap.sh --help
```

Invoke `./bootstrap.sh` again without the `--help` option in your system's `/usr/local/` directory:

```bash
./bootstrap.sh --prefix=path/to/installation/prefix
```

To install:

```bash
./b2 install
```

Some platform-specific configurations need to be prepared so that the system can find Boost and load it when Parallel Hashedcubes is run:

```bash
export BOOST_ROOT=path/to/installation/prefix
```

### 2.2 Build with cmake

All commands are executed in the root directory of Parallel Hashedcubes. Run CMake with `-B` and `-S` signatures to specify the source and build trees and generate a buildsystem:

```bash
cmake -B "build" -S .
```

After generating a buildsystem one may use the corresponding native build tool to build the project. In the build folder run `make` directly:

```bash
make
```

Finally, run the project:

```bash
./hashedcubes-threads
```

## 3. Authors

- [@RenzoAlessandro](https://github.com/RenzoAlessandro)
- [@RogerPA](https://github.com/RogerPA)
