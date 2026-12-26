# balans.sh nazwa seedy HART...: kazda frakcja z kazda, z obu stron mapy; wynik: wygrane / rozegrane mecze
cd /e/Claude/gothic-rts; n=$1; sd=$2; shift 2
/e/Claude/tools/zig017/zig-x86_64-windows-0.17.1/zig.exe c++ -target x86_64-windows-gnu -O2 -o build/bal/$n.exe src/simtest.cpp 2>&1 | grep error
for h in "$@"; do rm -f build/bal/${n}_${h}_*.txt; for s in $sd; do
for a in 0 1 2 3; do for b in 0 1 2 3; do [ $a = $b ] || for m in 0 1; do echo "$m $s $a${b}00"; done; done; done
for f in 012 120 201 013 130 301 023 230 302 123 231 312; do echo "2 $s ${f}0"; done
for f in 0123 1230 2301 3012 3210 2103 1032 0321; do echo "3 $s $f"; echo "4 $s $f"; done; done | HART=$h xargs -P 7 -L 1 sh -c 'FR=$3 timeout 120 build/bal/'$n'.exe $1 $2 > build/bal/'${n}_$h'_$1_$2_$3.txt 2>&1' x
awk -v h=$h 'function add(m,f){k=m<2?2:m==2?3:4;for(i=1;i<=k;i++){c=substr(f,i,1);g[c]++;x[c]+=1/k}} /KONIEC/{split(FILENAME,q,"_");m=q[3];f=substr(q[5],1,4);add(m,f);t++;if(match($0,/frakcja -?[0-9]+/)){z=substr($0,RSTART+8,RLENGTH-8)+0;if(z>=0)w[z]++;else nr++}if($0!~/bledy 0/)bl++} END{printf "HART %s: mecze %d, bledne %d, bez zwyciezcy %d |",h,t,bl,nr;for(i=0;i<4;i++)printf " f%d %d (oczek. %.0f)",i,w[i],x[i];print ""}' build/bal/${n}_${h}_*.txt; done
