#include "pch.h"
#include "CppUnitTest.h"
#include "../lab7_3_rec/lab7_3_rec.cpp"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestRecursiveFunctions)
		{
			int rowTest[] = { -10, 4, 3, 6, 0 };
			int sum = CalcCharacteristic(rowTest, 5, 0);
			Assert::AreEqual(10, sum);

			int k = 2; 
			int n = 2; 
			int** a = new int* [k];
			for (int i = 0; i < k; i++)
				a[i] = new int[n];

			a[0][0] = 20; a[0][1] = 0;

			a[1][0] = 2;  a[1][1] = 5;

			int count = CountCols(a, k, n, 0);
			Assert::AreEqual(1, count);

			SortMatrix(a, k, n, 0);

			Assert::AreEqual(2, a[0][0]);
			Assert::AreEqual(20, a[1][0]);


			for (int i = 0; i < k; i++)
				delete[] a[i];
			delete[] a;
		}
	};
}