# Global AddressSanitizer + UndefinedBehaviorSanitizer (includes LeakSanitizer on Linux).
if(EMBER_SANITIZE)
  if(MSVC)
    message(WARNING "EMBER_SANITIZE is only wired up for Clang/GCC; ignoring on MSVC.")
  else()
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all)
    add_link_options(-fsanitize=address,undefined)
  endif()
endif()
