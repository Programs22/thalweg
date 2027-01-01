# Finds the libraries that the desktop app needs. Each folder that uses the app includes this file,
# because libraries found in the top folder can hide the ones that the library tests find.
find_package(Qt6 CONFIG REQUIRED COMPONENTS Widgets)
find_package(
    VTK 9.3 CONFIG REQUIRED
    COMPONENTS GUISupportQt InteractionStyle RenderingCore RenderingOpenGL2)
