cd /tmp
wget https://github.com/google/googletest/archive/release-1.12.1.tar.gz
tar -xf release-1.12.1.tar.gz
cd googletest-release-1.12.1
mkdir build && cd build
cmake ..
make -j$(nproc)
sudo make install
sudo ldconfig

