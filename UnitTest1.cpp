#include "pch.h"
#include "CppUnitTest.h"
#include "../lab10.2 A.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestPhysicalSort)
		{
			vector<Student> a = {
				{"Іваненко", 2, ComputerScience, 5, 4, 5},
				{"Петренко", 1, Informatics, 3, 4, 4},
				{"Бондаренко", 2, MathEconomy, 4, 5, 3},
				{"Сидоренко", 1, ComputerScience, 5, 5, 5}
			};

			physicalSort(a);

			// Перевіряємо, що курси йдуть по зростанню
			Assert::AreEqual(1, a[0].course);
			Assert::AreEqual(1, a[1].course);
			Assert::AreEqual(2, a[2].course);
			Assert::AreEqual(2, a[3].course);
		}

		TEST_METHOD(TestBinarySearchFound)
		{
			vector<Student> a = {
				{"Іваненко", 2, ComputerScience, 5, 4, 5},
				{"Петренко", 1, Informatics, 3, 4, 4},
				{"Бондаренко", 2, MathEconomy, 4, 5, 3},
				{"Сидоренко", 1, ComputerScience, 5, 5, 5}
			};

			physicalSort(a);

			int pos = binarySearch(a, "Бондаренко", 2, MathEconomy);

			// Перевіряємо, що курс і спеціальність відповідають очікуваним
			Assert::AreEqual(2, a[pos].course);
			Assert::AreEqual((int)MathEconomy, (int)a[pos].spec);
		}

		TEST_METHOD(TestBinarySearchNotFound)
		{
			vector<Student> a = {
				{"Іваненко", 2, ComputerScience, 5, 4, 5},
				{"Петренко", 1, Informatics, 3, 4, 4}
			};

			physicalSort(a);

			int pos = binarySearch(a, "Сидоренко", 1, ComputerScience);

			Assert::AreEqual(-1, pos); // Студента немає
		}

		TEST_METHOD(TestIndexSort)
		{
			vector<Student> a = {
				{"Іваненко", 2, ComputerScience, 5, 4, 5},
				{"Петренко", 1, Informatics, 3, 4, 4},
				{"Бондаренко", 2, MathEconomy, 4, 5, 3},
				{"Сидоренко", 1, ComputerScience, 5, 5, 5}
			};

			vector<int> index(a.size());
			buildIndexArray(a, index);
			indexSort(a, index);

			// Перевіряємо, що індекси вказують на правильні курси
			Assert::AreEqual(1, a[index[0]].course); // перший курс 1
			Assert::AreEqual(1, a[index[1]].course); // другий курс 1
			Assert::AreEqual(2, a[index[2]].course); // перший курс 2
			Assert::AreEqual(2, a[index[3]].course); // другий курс 2
		}
	};
}