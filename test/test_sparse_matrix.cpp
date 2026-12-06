#include "tmatrix.h"

#include <gtest.h>
#include <sstream>

// --- Конструкторы ---

TEST(SparseMatrixCoo, can_create_sparse_matrix_with_positive_dimensions)
{
	ASSERT_NO_THROW(SparseMatrixCoo<int> sm(5, 5));
}

TEST(SparseMatrixCoo, throws_when_create_sparse_matrix_with_negative_rows)
{
	ASSERT_ANY_THROW(SparseMatrixCoo<int> sm(-1, 5));
}

TEST(SparseMatrixCoo, throws_when_create_sparse_matrix_with_negative_cols)
{
	ASSERT_ANY_THROW(SparseMatrixCoo<int> sm(5, -1));
}

TEST(SparseMatrixCoo, can_create_from_dense_matrix)
{
	TDynamicMatrix<int> m(3);
	m[0][0] = 1; m[0][1] = 0; m[0][2] = 3;
	m[1][0] = 0; m[1][1] = 5; m[1][2] = 0;
	m[2][0] = 7; m[2][1] = 0; m[2][2] = 9;

	SparseMatrixCoo<int> sm(m);
	EXPECT_EQ(static_cast<size_t>(3), sm.rows());
	EXPECT_EQ(static_cast<size_t>(3), sm.cols());
	EXPECT_EQ(static_cast<size_t>(5), sm.values()); // 5 ненулевых элементов
	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 3; j++)
			EXPECT_EQ(m[i][j], sm(i, j));
}

TEST(SparseMatrixCoo, from_dense_matrix_skips_zeros)
{
	TDynamicMatrix<int> m(2);
	m[0][0] = 1; m[0][1] = 0;
	m[1][0] = 0; m[1][1] = 0;

	SparseMatrixCoo<int> sm(m);
	sm.set_element(0, 0, 1);
	EXPECT_EQ(static_cast<size_t>(1), sm.values());
}

// --- Доступ к элементам ---

TEST(SparseMatrixCoo, can_get_nonzero_element)
{
	SparseMatrixCoo<int> sm(3, 3);
	sm.set_element(1, 2, 2);
	EXPECT_EQ(2, sm(1, 2));
}

TEST(SparseMatrixCoo, returns_zero_for_missing_element)
{
	SparseMatrixCoo<int> sm(3, 3);
	sm.set_element(0, 0, 1);
	EXPECT_EQ(0, sm(1, 2));
}

TEST(SparseMatrixCoo, can_get_element_via_at)
{
	SparseMatrixCoo<int> sm(3, 3);
	sm.set_element(2, 2, 5);
	EXPECT_EQ(5, sm.at(2, 2));
}

TEST(SparseMatrixCoo, throws_at_out_of_range)
{
	SparseMatrixCoo<int> sm(3, 3);
	ASSERT_ANY_THROW(sm.at(3, 0));
	ASSERT_ANY_THROW(sm.at(0, 3));
}

// --- Добавление элементов ---

TEST(SparseMatrixCoo, can_set_element)
{
	SparseMatrixCoo<int> sm(3, 3);
	sm.set_element(1, 1, 5);
	EXPECT_EQ(5, sm(1, 1));
	EXPECT_EQ(static_cast<size_t>(1), sm.values());
}

TEST(SparseMatrixCoo, can_update_existing_element)
{
  SparseMatrixCoo<int> sm(3, 3);
  sm.set_element(1, 1, 5);
  sm.set_element(1, 1, 10);
  EXPECT_EQ(10, sm(1, 1));
  EXPECT_EQ(static_cast<size_t>(1), sm.values()); // не дублируется
}

TEST(SparseMatrixCoo, throws_set_element_out_of_range)
{
  SparseMatrixCoo<int> sm(3, 3);
  ASSERT_ANY_THROW(sm.set_element(3, 0, 1));
  ASSERT_ANY_THROW(sm.set_element(0, 3, 1));
}

TEST(SparseMatrixCoo, can_add_multiple_elements)
{
  SparseMatrixCoo<int> sm(3, 3);
  sm.set_element(0, 0, 1);
  sm.set_element(1, 1, 2);
  sm.set_element(2, 2, 3);
  EXPECT_EQ(static_cast<size_t>(3), sm.values());
  EXPECT_EQ(1, sm(0, 0));
  EXPECT_EQ(2, sm(1, 1));
  EXPECT_EQ(3, sm(2, 2));
}

// --- Операции ---

TEST(SparseMatrixCoo, can_add_sparse_matrices)
{
  SparseMatrixCoo<int> sm1(3, 3);
  sm1.set_element(0, 0, 1);
  sm1.set_element(1, 1, 2);

  SparseMatrixCoo<int> sm2(3, 3);
  sm2.set_element(0, 0, 10);
  sm2.set_element(2, 2, 30);

  SparseMatrixCoo<int> res = sm1 + sm2;
  EXPECT_EQ(11, res(0, 0));
  EXPECT_EQ(2, res(1, 1));
  EXPECT_EQ(30, res(2, 2));
}
TEST(SparseMatrixCoo, comparison) {
	SparseMatrixCoo<int> sm1(3, 3);
	sm1.set_element(0, 0, 1);
	sm1.set_element(1, 1, 2);
	SparseMatrixCoo<int> sm2(3, 3);
	sm2.set_element(0, 0, 1);
	sm2.set_element(1, 1, 2);
	SparseMatrixCoo<int> sm3 = sm1 + sm2;
	EXPECT_EQ(sm1, sm2);
	EXPECT_NE(sm1, sm3);
	EXPECT_NE(sm2, sm3);
}

// --- Ввод/вывод ---

TEST(SparseMatrixCoo, can_write_sparse_matrix)
{
  SparseMatrixCoo<int> sm(3, 3);
  sm.set_element(0, 0, 1);
  sm.set_element(1, 1, 2);
  sm.set_element(2, 2, 3);

  std::stringstream sstr;
  sstr << sm;
  std::string result = sstr.str();

  EXPECT_NE(result.find("1"), std::string::npos);
  EXPECT_NE(result.find("2"), std::string::npos);
  EXPECT_NE(result.find("3"), std::string::npos);
}

TEST(SparseMatrixCoo, can_read_sparse_matrix)
{
	SparseMatrixCoo<int> sm(3, 3);

	std::stringstream sstr;
	sstr << "1 0 3 0 5 0 7 0 9";
	sstr >> sm;

	EXPECT_EQ(static_cast<size_t>(5), sm.values());
	EXPECT_EQ(1, sm(0, 0));
	EXPECT_EQ(5, sm(1, 1));
	EXPECT_EQ(9, sm(2, 2));
}

TEST(SparseMatrixCoo, reads_zeros_correctly)
{
  SparseMatrixCoo<int> sm(2, 2);

  std::stringstream sstr;
  sstr << "0 0 0 0";
  sstr >> sm;

  EXPECT_EQ(static_cast<size_t>(0), sm.values());
}

// --- Граничные случаи ---

TEST(SparseMatrixCoo, empty_sparse_matrix_returns_zero)
{
  SparseMatrixCoo<int> sm(5, 5);
  EXPECT_EQ(0, sm(0, 0));
  EXPECT_EQ(0, sm(4, 4));
}

TEST(SparseMatrixCoo, single_element_matrix)
{
  SparseMatrixCoo<int> sm(1, 1);
  sm.set_element(0, 0, 1);
  EXPECT_EQ(1, sm(0, 0));
  EXPECT_EQ(static_cast<size_t>(1), sm.values());
}

TEST(SparseMatrixCoo, rows_and_cols_return_correct_values)
{
  SparseMatrixCoo<int> sm(10, 20);
  EXPECT_EQ(static_cast<size_t>(10), sm.rows());
  EXPECT_EQ(static_cast<size_t>(20), sm.cols());
}

// ---Запись/Чтение
TEST(SparseMatrixCoo, can_write_matrix) {
	SparseMatrixCoo<int> sm(5, 6);
	sm.set_element(3, 4, 1);
	sm.set_element(4, 5, 2);
	std::string expected =
		"0 0 0 0 0 0 \n0 0 0 0 0 0 \n0 0 0 0 0 0 \n0 0 0 0 1 0 \n0 0 0 0 0 2 \n";

	std::stringstream sstr;
	sstr << sm;
	EXPECT_EQ(expected, sstr.str());

}

TEST(SparseMatrixCoo, can_read_matrix) {
	SparseMatrixCoo<int> sm(7, 3);
	SparseMatrixCoo<int> expected(7, 3);
	expected.set_element(0, 0, 1);
	expected.set_element(3, 2, 2);

	std::stringstream sstr;
	std::string str =
		"1 0 0 \n0 0 0 \n0 0 0 \n0 0 2 \n0 0 0 \n0 0 0 \n0 0 0 \n";
	sstr << str;
	sstr >> sm;

	EXPECT_EQ(expected, sm);
}

//operator()
TEST(SparseMatrixCoo, operator_call_finds_first_element)
{
	SparseMatrixCoo<int> sm(3, 3);
	sm.set_element(0, 0, 5);
	EXPECT_EQ(5, sm(0, 0));   // lo == 0, совпадение с первым элементом
}

TEST(SparseMatrixCoo, operator_call_finds_last_element)
{
	SparseMatrixCoo<int> sm(3, 3);
	sm.set_element(0, 0, 1);
	sm.set_element(2, 2, 9);
	EXPECT_EQ(9, sm(2, 2));   // lo == data.size() - 1
}

TEST(SparseMatrixCoo, operator_call_on_empty_matrix)
{
	SparseMatrixCoo<int> sm(3, 3);
	EXPECT_EQ(0, sm(0, 0));   // lo == hi == 0, граница
	EXPECT_EQ(0, sm(2, 2));
}

TEST(SparseMatrixCoo, operator_call_returns_zero_when_position_between_entries)
{
	SparseMatrixCoo<int> sm(3, 3);
	sm.set_element(0, 0, 1);
	sm.set_element(0, 2, 3);   // (0,1) отсутствует между двумя элементами одной строки
	EXPECT_EQ(0, sm(0, 1));
}

TEST(SparseMatrixCoo, operator_call_returns_zero_when_position_after_all_entries)
{
	SparseMatrixCoo<int> sm(3, 3);
	sm.set_element(0, 0, 1);
	EXPECT_EQ(0, sm(2, 2));   // lo == data.size()
}

TEST(SparseMatrixCoo, operator_call_returns_zero_when_position_before_all_entries)
{
	SparseMatrixCoo<int> sm(3, 3);
	sm.set_element(1, 1, 1);
	EXPECT_EQ(0, sm(0, 0));   // lo == 0, но ключ не совпадает
}

TEST(SparseMatrixCoo, operator_call_negative_indices_return_zero)
{
	SparseMatrixCoo<int> sm(3, 3);
	sm.set_element(0, 0, 1);
	EXPECT_EQ(0, sm(-1, 0));
	EXPECT_EQ(0, sm(0, -1));
	EXPECT_EQ(0, sm(-1, -1));
}

//set_element
TEST(SparseMatrixCoo, set_element_to_zero_removes_entry)
{
	SparseMatrixCoo<int> sm(3, 3);
	sm.set_element(1, 1, 5);
	EXPECT_EQ(static_cast<size_t>(1), sm.values());
	sm.set_element(1, 1, 0);
	EXPECT_EQ(static_cast<size_t>(0), sm.values());
	EXPECT_EQ(0, sm(1, 1));
}

TEST(SparseMatrixCoo, set_element_zero_on_empty_does_nothing)
{
	SparseMatrixCoo<int> sm(3, 3);
	sm.set_element(1, 1, 0);   // явный ноль в пустую матрицу
	EXPECT_EQ(static_cast<size_t>(0), sm.values());
}

TEST(SparseMatrixCoo, set_element_keeps_sorted_order)
{
	SparseMatrixCoo<int> sm(3, 3);
	sm.set_element(2, 2, 3);
	sm.set_element(0, 0, 1);
	sm.set_element(1, 1, 2);
	sm.set_element(0, 2, 4);
	EXPECT_EQ(1, sm(0, 0));
	EXPECT_EQ(4, sm(0, 2));
	EXPECT_EQ(2, sm(1, 1));
	EXPECT_EQ(3, sm(2, 2));
	EXPECT_EQ(static_cast<size_t>(4), sm.values());
}

TEST(SparseMatrixCoo, set_element_same_position_many_times)
{
	SparseMatrixCoo<int> sm(3, 3);
	for (int i = 1; i <= 100; ++i)
		sm.set_element(1, 1, i);
	EXPECT_EQ(100, sm(1, 1));
	EXPECT_EQ(static_cast<size_t>(1), sm.values());
}

//operator+
TEST(SparseMatrixCoo, add_disjoint_matrices_merges_all)
{
	SparseMatrixCoo<int> a(3, 3), b(3, 3);
	a.set_element(0, 0, 1);
	a.set_element(2, 2, 3);
	b.set_element(0, 2, 2);
	b.set_element(2, 0, 4);
	auto c = a + b;
	EXPECT_EQ(static_cast<size_t>(4), c.values());
	EXPECT_EQ(1, c(0, 0));
	EXPECT_EQ(2, c(0, 2));
	EXPECT_EQ(4, c(2, 0));
	EXPECT_EQ(3, c(2, 2));
}

TEST(SparseMatrixCoo, add_cancelling_entries_produces_no_zero)
{
	SparseMatrixCoo<int> a(3, 3), b(3, 3);
	a.set_element(1, 1, 5);
	b.set_element(1, 1, -5);
	auto c = a + b;
	EXPECT_EQ(static_cast<size_t>(0), c.values());  // 5 + (-5) = 0, не должно остаться
	EXPECT_EQ(0, c(1, 1));
}

TEST(SparseMatrixCoo, add_with_empty_matrix_returns_copy)
{
	SparseMatrixCoo<int> a(3, 3), b(3, 3);
	a.set_element(0, 0, 7);
	a.set_element(2, 2, 9);
	auto c = a + b;
	EXPECT_EQ(a, c);
	EXPECT_EQ(static_cast<size_t>(2), c.values());
}

TEST(SparseMatrixCoo, add_two_empty_matrices)
{
	SparseMatrixCoo<int> a(3, 3), b(3, 3);
	auto c = a + b;
	EXPECT_EQ(static_cast<size_t>(0), c.values());
	EXPECT_EQ(0, c(1, 1));
}

TEST(SparseMatrixCoo, add_result_keeps_sorted_invariant)
{
	SparseMatrixCoo<int> a(3, 3), b(3, 3);
	a.set_element(2, 2, 1);
	a.set_element(0, 0, 2);
	b.set_element(1, 1, 3);
	b.set_element(0, 2, 4);
	auto c = a + b;
	std::stringstream sstr;
	sstr << c;
	std::string expected =
		"2 0 4 \n0 3 0 \n0 0 1 \n";
	EXPECT_EQ(expected, sstr.str());
}

TEST(SparseMatrixCoo, add_throws_on_dimension_mismatch)
{
	SparseMatrixCoo<int> a(3, 3), b(3, 4);
	ASSERT_ANY_THROW(a + b);
}

TEST(SparseMatrixCoo, add_throws_on_row_mismatch)
{
	SparseMatrixCoo<int> a(3, 3), b(4, 3);
	ASSERT_ANY_THROW(a + b);
}

TEST(SparseMatrixCoo, add_is_commutative)
{
	SparseMatrixCoo<int> a(3, 3), b(3, 3);
	a.set_element(0, 0, 1); a.set_element(1, 2, 2);
	b.set_element(0, 0, 10); b.set_element(2, 1, 20);
	EXPECT_EQ(a + b, b + a);
}

//сравнение
TEST(SparseMatrixCoo, equals_ignores_different_dimensions_with_same_entries)
{
	SparseMatrixCoo<int> a(3, 3), b(3, 4);
	// разные размеры, оба пустые — должны быть не равны
	EXPECT_NE(a, b);
}

TEST(SparseMatrixCoo, equals_on_empty_matrices)
{
	SparseMatrixCoo<int> a(3, 3), b(3, 3);
	EXPECT_EQ(a, b);
}

TEST(SparseMatrixCoo, equals_after_set_and_reset)
{
	SparseMatrixCoo<int> a(3, 3), b(3, 3);
	a.set_element(1, 1, 5);
	a.set_element(1, 1, 0); //пустая
	EXPECT_EQ(a, b);
}