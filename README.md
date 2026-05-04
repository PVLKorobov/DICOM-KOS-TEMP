# How to build
## Installing dependencies
### With vcpkg
1. Open powershell in project directory
2. Run commands one by one to install vcpkg locally
```
git clone https://github.com/microsoft/vcpkg
cd vcpkg
bootstrap-vcpkg.bat
```
3. Install DMCTK amd SQLite by running
```
vcpkg install dcmtk sqlite3
```
4. Run to configure Visual Studio project access to the installed libraries
```
vcpkg integrate install
```