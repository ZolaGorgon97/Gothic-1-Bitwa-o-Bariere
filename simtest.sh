cd /e/Claude/gothic-rts; /e/Claude/tools/zig017/zig-x86_64-windows-0.17.1/zig.exe c++ -target x86_64-windows-gnu -O2 -o build/simtest.exe src/simtest.cpp 2>&1 | grep -E 'error' | head
for m in ${MAPY:-0 1 2 3 4}; do for s in 1 2 3 4 5 6; do (timeout 50 build/simtest.exe $m $s > build/s$m$s.txt 2>&1; echo "exit $?" >> build/s$m$s.txt) & done; done; wait
tail -qn2 build/s[0-4][1-6].txt | paste - -
