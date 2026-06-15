Note: If you download your own version of linux (that is not my prepackaged version), you'll roughly want to install in the terminal the following software using the commands below (Note: You can combine these on one line to make it shorter -- i.e. `sudo apt install -y gdb vim tmux curl` ....

```
# Consider somethings such as changing:
# 'resolution' of the Virtual Machine display

# Install some common tools
sudo apt update -y
sudo apt install -y build-essential
sudo apt install -y vim
# Optionally create a ~/.vimrc
# set number
# set tabstop=4
# set shiftwidth=4
# set expandtab
# set autoindent
sudo apt install -y tmux
sudo apt install -y git
sudo apt install -y tree
sudo apt install -y gdb
sudo apt install -y valgrind
sudo apt install -y pkg-config
sudo apt install -y curl

# Web browser
sudo apt install -y firefox

# Additional Text Editor
sudo apt install -y kate

# Install C++ Tools
sudo apt install -y cmake
sudo apt install -y cppcheck
sudo apt install -y cppman

# Install graphics libraries
sudo apt install -y libsdl2-dev
sudo apt install -y mesa-utils

# Install D Compiler
wget https://downloads.dlang.org/releases/2.x/2.109.1/dmd_2.109.1-0_amd64.deb
sudo dpkg -i dmd_2.109.1-0_amd64.deb

# Note for arm based machines you'll want 'ldc' compiler
# curl -fsS https://dlang.org/install.sh | bash -s ldc

# Useful libraries specifically for DLang
sudo apt install -y libgtk-3-dev
```
