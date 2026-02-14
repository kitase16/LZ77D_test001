#include <iostream>
#include <cstdint>
#include <vector>
#include <cstdlib>
#include <algorithm>

struct Recode {
	std::int16_t PN = 0;//posi to newer static. nega to older dynamic. 0 and 1 as resurved. so use 2 and after by posinega. 0 can be multiple.
	std::int16_t D[128] = {};//basicary byte as 8bit. -1 as BANPEI. -2 and after is nega dic land. maybe 1 as self. maybe 0 as skip seq max 127 count + (-1). so PN = 0 as raw.
	std::int16_t Rot = 0;//maybe 0 as 1. 1 as 1. 2 as 2. after as after.
};

struct LZ77D {
	std::vector<Recode> EncodedData;
	std::vector<std::uint16_t> Sequence;
	// Placeholder for the actual LZ77D encoding logic
};


std::vector<std::uint8_t> MKData(std::size_t N, int seed = 0) {
	std::srand(seed);
	std::vector<std::uint8_t> Vec;

	for (std::size_t i = 0; i < N; i++) {
		Vec.push_back((std::uint8_t)(std::rand() % 256));
	}
	return Vec;
}

LZ77D LZ77D_enc(const std::vector<std::uint8_t>& Vec) {

	LZ77D LZ;
	// Placeholder for the actual LZ77D encoding logic	

	std::vector<std::uint8_t> B;
	B.resize(1 << 8);

	std::uint16_t Index = 0;
	for (auto& o : Vec) {
		if (B[o] == 0) {
			B[Index++] = o;
		}
	}

	std::uint16_t Index2 = 0;
	Recode recode;

	for (auto& o : B) {
		recode.PN = 2+Index2++;
		recode.D[0] = o;
		recode.D[1] = -1;
		recode.Rot = 1;
		LZ.EncodedData.push_back(recode);
	}

	for (auto& o : Vec) {
		for (auto& oo : LZ.EncodedData) {
			if (o == oo.D[0]) {
				LZ.Sequence.push_back(oo.PN);
				break;
			}
		}
	}

	return LZ;
}


int main() {
	std::vector<std::uint8_t> Data = MKData(1000 ,42);
	LZ77D LZ = LZ77D_enc(Data);

	for (auto& o : LZ.EncodedData) {
		std::cout << "PN: " << o.PN << ", D[0]: " << o.D[0] << ", D[1]: " << o.D[1] << ", Rot: " << o.Rot << std::endl;
	}

	return 0;
}