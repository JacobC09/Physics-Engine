from BobTheBuilder import Project

project = Project(
    name="Physics Engine",
    show_commands=False,
    clear_output=True,
)

project.configure(
    sources=["src/**/*.cpp", "vendor/rlImGui/rlImGui.cpp"],
    includes=["include", "vendor/rlImGui"],
    definitions=["NO_FONT_AWESOME"],
    vcpkg_host_triplet="x64-windows",
    vcpkg_packages=["imgui", "raylib"],
    libraries=["raylib", "imgui*.lib"],
    color=True
)

project.cli()