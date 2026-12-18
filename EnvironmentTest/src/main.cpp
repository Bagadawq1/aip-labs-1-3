#include <climits>
#include <iostream>

int main()
{
    std::cout << "EnvironmentTest OK\n";

#if defined(__clang__)
    std::cout << "Compiler: Clang " << __clang_version__ << '\n';
#elif defined(_MSC_VER)
    std::cout << "Compiler: MSVC " << _MSC_VER << '\n';
#elif defined(__GNUC__)
    std::cout << "Compiler: GCC " << __GNUC__ << '.'
              << __GNUC_MINOR__ << '.' << __GNUC_PATCHLEVEL__ << '\n';
#else
    std::cout << "Compiler: unknown\n";
#endif

    std::cout << "__cplusplus: " << __cplusplus << '\n';
#ifdef NDEBUG
    std::cout << "Build: Release\n";
#else
    std::cout << "Build: Debug\n";
#endif
    std::cout << "Pointer size: " << sizeof(void*) * CHAR_BIT << " bits\n";
    return 0;
}
