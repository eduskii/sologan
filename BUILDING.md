# Build SOLOGAN 1.0.2

Follow [Felucca build prerequisites](Source/BUILDING.md) for the JieLi toolchain, AC79 SDK and Python dependencies. Set JIELI_TOOLCHAIN and AC79_SDK to their absolute paths. From the repository root run

```sh
cd Source
sh experimental.sh
```

The SOLOGAN build profile produces `build/SOLOGAN-1.0.2.fwsc` with identity `FM-1_973010002`. The shipped binary is available separately. No private recordings or factory backup files are needed to compile. See [installation](INSTALLATION.md).
