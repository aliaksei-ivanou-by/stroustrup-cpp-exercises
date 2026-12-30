#include <cstring>
#include <cstdint>
#pragma once
#include <iostream>
#include <fstream>

void encipher(
	const std::uint32_t* const v,
	std::uint32_t* const w,
	const std::uint32_t* const k)
{
	static_assert(sizeof(std::uint32_t) == 4, "Wrong size of long for TEA");

	std::uint32_t y = v[0];
	std::uint32_t z = v[1];
	std::uint32_t sum = 0;
	const std::uint32_t delta = 0x9E3779B9;

	for (std::uint32_t n = 32; n-- > 0; )
	{
		y += (z << 4 ^ z >> 5) + z ^ sum + k[sum & 3];
		sum += delta;
		z += (y << 4 ^ y >> 5) + y ^ sum + k[sum >> 11 & 3];
	}
	w[0] = y;
	w[1] = z;
}

void decipher(
	const std::uint32_t* const v,
	std::uint32_t* const w,
	const std::uint32_t* const k)
{
	static_assert(sizeof(std::uint32_t) == 4, "Wrong size of long for TEA");

	std::uint32_t y = v[0];
	std::uint32_t z = v[1];
	std::uint32_t sum = 0xC6EF3720;
	const std::uint32_t delta = 0x9E3779B9;

	for (std::uint32_t n = 32; n-- > 0; )
	{
		z -= (y << 4 ^ y >> 5) + y ^ sum + k[sum >> 11 & 3];
		sum -= delta;
		y -= (z << 4 ^ z >> 5) + z ^ sum + k[sum & 3];
	}
	w[0] = y;
	w[1] = z;
}

void messageSent(
	const std::string& infile,
	const std::string& outfile,
	std::string& key)
{
	const int nchar = 2 * sizeof(std::uint32_t);
	const int kchar = 2 * nchar;

	while (key.size() < kchar)
	{
		key += '0';
	}

	std::ifstream inf(infile.c_str());
	std::ofstream outf(outfile.c_str());
	if (!inf || !outf)
	{
		throw std::runtime_error("Wrong file name");
	}

	std::uint32_t k[4];
	std::memcpy(k, key.data(), sizeof k);
	std::uint32_t outptr[2];
	std::uint32_t inptr[2]{};
	char* inbuf = reinterpret_cast<char*>(inptr);
	int count = 0;

	while (inf.get(inbuf[count]))
	{
		outf << std::hex;
		if (++count == nchar)
		{
			encipher(inptr, outptr, k);
			outf << std::setw(8) << std::setfill('0') << outptr[0] << ' '
				<< std::setw(8) << std::setfill('0') << outptr[1] << ' ';
			count = 0;
		}
	}

	if (count)
	{
		while (count != nchar)
		{
			inbuf[count++] = '0';
		}
		encipher(inptr, outptr, k);
		outf << outptr[0] << ' ' << outptr[1] << ' ';
	}
}

void messageReceive(
	const std::string& infile,
	const std::string& outfile,
	std::string& key)
{
	const int nchar = 2 * sizeof(std::uint32_t);
	const int kchar = 2 * nchar;

	while (key.size() < kchar)
	{
		key += '0';
	}

	std::ifstream inf(infile.c_str());
	std::ofstream outf(outfile.c_str());
	if (!inf || !outf)
	{
		throw std::runtime_error("Wrong file name");
	}

	std::uint32_t k[4];
	std::memcpy(k, key.data(), sizeof k);
	std::uint32_t inptr[2];
	char outbuf[nchar + 1];
	outbuf[nchar] = 0;
	std::uint32_t outptr[2];
	inf.setf(std::ios_base::hex, std::ios_base::basefield);

	while (inf >> inptr[0] >> inptr[1])
	{
		decipher(inptr, outptr, k);
		std::memcpy(outbuf, outptr, nchar);
		outf << outbuf;
	}
}