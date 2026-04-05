#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <string>
#include "..//lab11.4/lab11.4.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestFileReadWriteAndChange)
		{
			const char* testfile = "test_zodiac.dat";

			ofstream out(testfile, ios::binary);
			out.close();

			fstream f(testfile, ios::binary | ios::in | ios::out);
			Assert::IsTrue(f.is_open(), L"Файл не вдалося відкрити для тестування");

			Zodiac z1 = { "Shevchenko", "Scorpio", {10, 11, 1990} };
			Zodiac z2 = { "Franko", "Virgo", {27, 8, 1856} };

			fWrite(f, 0, z1);
			fWrite(f, 1, z2);

			Zodiac read1 = fRead(f, 0);
			Zodiac read2 = fRead(f, 1);

			Assert::AreEqual("Shevchenko", read1.surname_name);
			Assert::AreEqual("Scorpio", read1.sign);
			Assert::AreEqual(1990, read1.birthday[2]);

			Assert::AreEqual("Franko", read2.surname_name);
			Assert::AreEqual("Virgo", read2.sign);
			Assert::AreEqual(1856, read2.birthday[2]);

			fChange(f, 0, 1);

			Zodiac swapped1 = fRead(f, 0);
			Zodiac swapped2 = fRead(f, 1);

			Assert::AreEqual("Franko", swapped1.surname_name);
			Assert::AreEqual("Shevchenko", swapped2.surname_name);

			f.close();
			remove(testfile);
		}
	};
}