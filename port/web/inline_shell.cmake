# The page for emcc --shell-file: port/web/shell.html with its script
# (port/web/shell.ts, as tsc compiled it) put in, inline, in place of
# <script src="shell.js"></script>, so that the page stays one file beside
# dozerencore.js and .wasm and the script runs before the runtime's, as it
# always did.  Run by the build (port/CMakeLists.txt):
#
#   cmake -DTEMPLATE=shell.html -DJS=shell.js -DOUT=out.html -P inline_shell.cmake
foreach(v TEMPLATE JS OUT)
    if(NOT DEFINED ${v})
        message(FATAL_ERROR "inline_shell.cmake: -D${v}= is missing")
    endif()
endforeach()
set(tag "<script src=\"shell.js\"></script>")
file(READ "${TEMPLATE}" page)
file(READ "${JS}" js)
string(FIND "${page}" "${tag}" at)
if(at LESS 0)
    message(FATAL_ERROR "inline_shell.cmake: ${TEMPLATE} has no ${tag}")
endif()
string(FIND "${js}" "</script" end)
if(NOT end LESS 0)
    message(FATAL_ERROR "inline_shell.cmake: ${JS} has a </script in it, which would end the inline script")
endif()
string(REPLACE "${tag}" "<script>\n${js}</script>" page "${page}")
file(WRITE "${OUT}" "${page}")
