# 🛠️ Setup Guide for Different Platforms

This guide helps you set up the unit testing environment on various platforms and resolve common installation issues.

## 📋 Table of Contents
- [Ubuntu/Debian Setup](#ubuntudebian-setup)
- [Red Hat/CentOS/Fedora Setup](#red-hatcentosfedora-setup)
- [macOS Setup](#macos-setup)
- [Windows Setup (WSL)](#windows-setup-wsl)
- [Docker Setup](#docker-setup)
- [Troubleshooting](#troubleshooting)

## 🐧 Ubuntu/Debian Setup

### Standard Installation
```bash
# Update package lists
sudo apt-get update

# Install build tools and dependencies
sudo apt-get install -y build-essential cmake git

# Install Google Test
sudo apt-get install -y libgtest-dev

# Install coverage tools
sudo apt-get install -y lcov

# Verify installations
gcc --version
g++ --version
cmake --version
lcov --version
```

### If Google Test Libraries Are Missing
```bash
# Find Google Test source
find /usr -name "googletest" -type d 2>/dev/null

# If found in /usr/src/googletest, build it:
cd /usr/src/googletest
sudo cmake .
sudo make
sudo cp lib/*.a /usr/lib/ 2>/dev/null || sudo cp googlemock/lib*.a googletest/lib*.a /usr/lib/
```

### Alternative: Install from Source
```bash
# Download and build Google Test
cd /tmp
wget https://github.com/google/googletest/archive/release-1.12.1.tar.gz
tar -xf release-1.12.1.tar.gz
cd googletest-release-1.12.1

# Build and install
mkdir build && cd build
cmake ..
make -j$(nproc)
sudo make install
sudo ldconfig
```

## 🎩 Red Hat/CentOS/Fedora Setup

### Fedora
```bash
# Install development tools
sudo dnf groupinstall "Development Tools"
sudo dnf install cmake git

# Install Google Test
sudo dnf install gtest-devel gmock-devel

# Install coverage tools
sudo dnf install lcov
```

### CentOS/RHEL 8+
```bash
# Enable PowerTools/CodeReady repository
sudo dnf config-manager --enable powertools  # CentOS 8
# or
sudo subscription-manager repos --enable codeready-builder-for-rhel-8-x86_64-rpms  # RHEL 8

# Install packages
sudo dnf groupinstall "Development Tools"
sudo dnf install cmake git gtest-devel lcov
```

### CentOS/RHEL 7
```bash
# Install development tools
sudo yum groupinstall "Development Tools"
sudo yum install cmake3 git

# Google Test needs to be built from source
cd /tmp
wget https://github.com/google/googletest/archive/release-1.12.1.tar.gz
tar -xf release-1.12.1.tar.gz
cd googletest-release-1.12.1
mkdir build && cd build
cmake3 ..
make -j$(nproc)
sudo make install
```

## 🍎 macOS Setup

### Using Homebrew (Recommended)
```bash
# Install Homebrew if not installed
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Install dependencies
brew install cmake git googletest lcov

# Verify installations
gcc --version
cmake --version
```

### Using MacPorts
```bash
# Install MacPorts dependencies
sudo port install cmake git google-test lcov
```

### Manual Installation
```bash
# Install Xcode command line tools
xcode-select --install

# Build Google Test from source
cd /tmp
git clone https://github.com/google/googletest.git
cd googletest
mkdir build && cd build
cmake ..
make -j$(sysctl -n hw.ncpu)
sudo make install
```

## 🪟 Windows Setup (WSL)

### Install WSL2 with Ubuntu
```powershell
# Run in PowerShell as Administrator
wsl --install -d Ubuntu
# Restart computer when prompted
```

### Setup in WSL Ubuntu
```bash
# Update system
sudo apt-get update && sudo apt-get upgrade -y

# Install build tools
sudo apt-get install -y build-essential cmake git wget curl

# Install Google Test and coverage tools
sudo apt-get install -y libgtest-dev lcov

# Follow Ubuntu setup instructions above
```

### Alternative: Native Windows with MSYS2
```bash
# Install MSYS2 from https://www.msys2.org/

# In MSYS2 terminal:
pacman -S mingw-w64-x86_64-gcc
pacman -S mingw-w64-x86_64-cmake
pacman -S mingw-w64-x86_64-gtest
pacman -S git make
```

## 🐳 Docker Setup

### Quick Start with Docker
```bash
# Create Dockerfile
cat > Dockerfile << 'EOF'
FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    libgtest-dev \
    lcov \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace
EOF

# Build and run
docker build -t unit-testing-env .
docker run -it -v $(pwd):/workspace unit-testing-env
```

### Pre-built Docker Image
```bash
# Use existing Ubuntu development image
docker run -it -v $(pwd):/workspace ubuntu:22.04

# Inside container, install dependencies
apt-get update
apt-get install -y build-essential cmake git libgtest-dev lcov
```

## 🔧 Troubleshooting

### Google Test Not Found
**Error**: `fatal error: gtest/gtest.h: No such file or directory`

**Solutions**:
```bash
# 1. Check if headers are installed
find /usr -name "gtest.h" 2>/dev/null

# 2. If not found, install dev package
sudo apt-get install libgtest-dev  # Ubuntu/Debian
sudo dnf install gtest-devel       # Fedora
brew install googletest            # macOS

# 3. If still not working, add include path
export CPLUS_INCLUDE_PATH=/usr/include/gtest:$CPLUS_INCLUDE_PATH
```

### Google Test Libraries Not Found
**Error**: `/usr/bin/ld: cannot find -lgtest`

**Solutions**:
```bash
# 1. Check if libraries exist
find /usr -name "libgtest*" 2>/dev/null

# 2. Build from source if needed
cd /usr/src/googletest 2>/dev/null || cd /usr/src/gtest
sudo cmake .
sudo make
sudo cp lib/*.a /usr/lib/ 2>/dev/null || sudo cp *.a /usr/lib/

# 3. Or specify library path in Makefile
GTEST_LIBS = -L/usr/local/lib -lgtest -lgtest_main -pthread
```

### Coverage Tools Not Working
**Error**: `lcov: command not found`

**Solutions**:
```bash
# Install coverage tools
sudo apt-get install lcov           # Ubuntu/Debian
sudo dnf install lcov              # Fedora
brew install lcov                  # macOS

# Verify gcov is available (comes with GCC)
gcov --version
```

### Compilation Errors
**Error**: `error: 'std::make_unique' is not a member of 'std'`

**Solution**: Update C++ standard
```makefile
# In Makefile, change from C++11 to C++14 or C++17
CXXFLAGS = -Wall -Wextra -std=c++14 -pthread
```

### Permission Errors
**Error**: `Permission denied` when building Google Test

**Solutions**:
```bash
# 1. Use sudo for system-wide installation
sudo make install

# 2. Or install to user directory
cmake -DCMAKE_INSTALL_PREFIX=$HOME/local ..
make install

# 3. Then add to paths
export PATH=$HOME/local/bin:$PATH
export LD_LIBRARY_PATH=$HOME/local/lib:$LD_LIBRARY_PATH
export CPLUS_INCLUDE_PATH=$HOME/local/include:$CPLUS_INCLUDE_PATH
```

### Repository Issues (Ubuntu)
**Error**: `Repository 'https://ppa.launchpadcontent.net/...' does not have a Release file`

**Solutions**:
```bash
# 1. Update with --fix-missing
sudo apt-get update --fix-missing
sudo apt-get install -y libgtest-dev --fix-missing

# 2. Or remove problematic PPA
sudo add-apt-repository --remove ppa:problematic-ppa/name
sudo apt-get update

# 3. Use different sources
sudo apt-get install -y software-properties-common
sudo add-apt-repository universe
sudo apt-get update
```

## ✅ Verification Steps

### Test Your Setup
```bash
# 1. Check compiler
gcc --version && g++ --version

# 2. Check Google Test
echo '#include <gtest/gtest.h>' > test.cpp
echo 'TEST(Test, Works) { EXPECT_TRUE(true); }' >> test.cpp
g++ -std=c++14 test.cpp -lgtest -lgtest_main -pthread -o test
./test
rm test test.cpp

# 3. Check coverage tools
gcov --version && lcov --version

# 4. Test the tutorial
git clone https://github.com/yourusername/csv-processor-tutorial.git
cd csv-processor-tutorial
make && make sample && make run
cd unit_tests && make test
```

### Expected Output
```
[==========] Running 1 test from 1 test suite.
[----------] Global test environment set-up.
[----------] 1 test from Test
[ RUN      ] Test.Works
[       OK ] Test.Works (0 ms)
[----------] 1 test from Test (0 ms total)
[==========] 1 test from 1 test suite ran. (0 ms total)
[  PASSED  ] 1 test.
```

## 🆘 Getting Help

If you encounter issues not covered here:

1. **Check System Requirements**:
   - GCC 7+ or Clang 5+
   - CMake 3.10+
   - At least 1GB free space

2. **Search Existing Issues**:
   - Check GitHub Issues in this repository
   - Search Stack Overflow with relevant tags

3. **Create an Issue**:
   - Include your OS version and architecture
   - Copy full error messages
   - Show commands you ran
   - Include output of `gcc --version` and `cmake --version`

4. **Community Resources**:
   - Google Test documentation
   - Platform-specific forums
   - Development communities (Reddit, Discord)

Remember: Most setup issues are related to missing packages or incorrect paths. The troubleshooting section above covers 95% of common problems!
