#include "pch.h"
#include "CppUnitTest.h"
#include "../ПКР РІ-13 Резниченко ЛР-3.11 с/ПКР РІ-13 Резниченко ЛР-3.11 с.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			// Arrange (Підготовка даних)
			string expectedPhone = "+380501234567";
			string expectedName = "Ivanov Ivan";

			// Act (Дія)
			Node* resultNode = createNode(expectedPhone, expectedName);

			// Assert (Перевірка результатів)
			Assert::IsNotNull(resultNode); // Перевіряємо, чи виділилася пам'ять
			Assert::AreEqual(expectedPhone, resultNode->data.phoneNumber); // Чи збігається номер
			Assert::AreEqual(expectedName, resultNode->data.fullName);   // Чи збігається ім'я
			Assert::IsNull(resultNode->next); // Чи вказує наступний елемент на nullptr

			// Clean up (Очищення пам'яті після тесту)
			delete resultNode;
		}
	};
}
