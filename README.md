# Example on how to use Dear ImGui
## with glfw and OpenGL
tutorial made for me by me, because I set this up often, but maybe someone will find this useful
> [!NOTE]
> in here I used chocolatey and conan, as well as download_backends.py to download missing files, but all this you can do in other ways



## Useful links
- [conan tutorial](https://docs.conan.io/2/tutorial/consuming_packages/the_flexibility_of_conanfile_py.html)
- [imgui tutorial](https://thescienceofcode.com/imgui-quickstart/)



# Getting started and so on
## 1. install cmake and conan
### 1.1. install cmake
```
choco install cmake
```
> [!TIP]
> in conanfile.py change cmake version i guess

### 1.2. install conan
```
choco install conan
```
> [!IMPORTANT]
> or you can use pip
```
pip install conan
```

### 1.3. detect conan profile
```
conan profile detect --force
```

## 2. install dependencies
### 2.1. download imgui backends (my python script)
```
python download_backends.py
```
### 2.2. install rest of dependencies by conan
```
conan install . --output-folder=build --build=missing
```
```
cd build
```
```
.\conanbuild.bat
```
> [!WARNING]
> idk what this does; never bothered to find out, maybe you will

## 3. build
```
cmake .. -G "Visual Studio 17 2022" -DCMAKE_TOOLCHAIN_FILE="conan_toolchain.cmake"
```
> [!NOTE]
> this works for me, but set your compiler here
```
cmake --build . --config Release
```

## 4. run
### 4.1. run main program
```
.\Release\ImGuiSetupTutorial.exe
```

## 5. deactivate conan
```
.\deactivate_conanbuild.bat
```
> [!WARNING]
> again - idk what this does; never bothered to find out, maybe you will 


# Also CLion settings for running in IDE
> [!NOTE]
> this as well set up to suit your needs and setup

also check the ***Enable profile*** checkbox

### Name
```
Release
```

### Build type
```
Release
```

### Toolchain
```
Visual Studio
```

### Generator
```
Visual Studio 17 2022
```

### CMake options
```
-G "Visual Studio 17 2022"
-DCMAKE_TOOLCHAIN_FILE="path_to_repo/imgui_setup/build/conan_toolchain.cmake"
```

### Build directory
```
build
```

rest is unchanged
