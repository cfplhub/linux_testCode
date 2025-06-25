cc=g++
#LD=-DMYSELF
.PHONY:all
all:calServer calClient

calClient:calClient.cc
	$(cc) -o $@ $^ -std=c++11 -ljsoncpp  -Wno-deprecated-declarations # ${LD}

calServer:calServer.cc
	$(cc) -o $@ $^ -std=c++11 -ljsoncpp -Wno-deprecated-declarations #${LD}

.PHONY:clean
clean:
	rm -f calServer calClient
