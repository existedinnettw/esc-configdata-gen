from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMake, cmake_layout, CMakeDeps


class esc_configdata_genRecipe(ConanFile):
    name = "esc-configdata-gen"
    version = "0.1"
    package_type = "application"

    # Optional metadata
    license = "MPL-2.0"
    author = "insleker <bkinnightskytw@gmail.com>"
    url = "https://github.com/existedinnettw/esc-configdata-gen"
    description = "ESC SII configdata generation"
    topics = ("SII", "EtherCAT")

    # Binary configuration
    settings = "os", "compiler", "build_type", "arch"

    # Sources are located in the same place as this recipe, copy them to the recipe
    exports_sources = "CMakeLists.txt", "src/*", "tests/*"

    def requirements(self):
        self.requires("argparse/[>=3.2 <4]")
        # with_toml=True
        self.requires("reflect-cpp/[>=0.25.0 <1]")
        self.test_requires("gtest/[>=1.18.0 <2]")
        # cmake 4.5 is the first release with non-experimental `import std`
        self.tool_requires("cmake/[>=4.5.1 <5]")
        # C++ modules need a Ninja generator
        self.tool_requires("ninja/[>=1.13.2 <2]")

    def configure(self):
        self.settings.compiler.cppstd = "23"
        # https://github.com/conan-io/conan/issues/13383#issuecomment-1460431823
        self.options["reflect-cpp/*"].with_toml = True

    def layout(self):
        cmake_layout(self)

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self, generator="Ninja")
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        cmake = CMake(self)
        cmake.install()
