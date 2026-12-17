# Features
- Architectural ECS


Building:

```cmd
cmake -S . -B build/windows
```

Build the tests:

```cmd
cmake --build build\windows --target unit_tests --config Debug
```

Run the tests:

```cmd
ctest --test-dir build\windows -C Debug --output-on-failure
```
