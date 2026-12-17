import os

from conan import ConanFile
from conan.tools.cmake import CMake, CMakeToolchain, cmake_layout
from conan.tools.files import copy


class ChessEngineConan(ConanFile):
    name = "chess-engine"
    version = "1.2.0"
    license = "GPL-3.0-only"
    url = "https://github.com/ByteMe6/chess-engine"
    homepage = "https://github.com/ByteMe6/chess-engine"
    description = "Minimal chess engine in C++17 - move generation, validation and ASCII board rendering. STL only."
    topics = ("chess", "chess-engine", "board-game")
    package_type = "static-library"
    settings = "os", "arch", "compiler", "build_type"
    exports_sources = "CMakeLists.txt", "include/*", "src/*", "render/*", "LICENSE"

    def layout(self):
        cmake_layout(self)

    def generate(self):
        toolchain = CMakeToolchain(self)
        toolchain.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        cmake = CMake(self)
        cmake.install()
        copy(self, "LICENSE", self.source_folder, os.path.join(self.package_folder, "licenses"))

    def package_info(self):
        self.cpp_info.libs = ["chessEngine"]
