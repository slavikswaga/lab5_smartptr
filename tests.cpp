#include <gtest/gtest.h>
#include "Unique_ptr.hpp"
#include "Shared_prt.hpp"

static int g_count_delete = 0;

static void Mydeleter(int* p){
    ++g_count_delete;
    delete p;
}

TEST(unique_ptr, constructor_without_ptr) {
    Unique_ptr<int> p;
    EXPECT_EQ(p.get(), nullptr);
    EXPECT_FALSE(static_cast<bool>(p));
}

TEST(unique_ptr, constructor_with_ptr) {
    Unique_ptr<int> p(new int(67));
    EXPECT_EQ(*p, 67);
}

TEST(unique_ptr, destroy_on_scope_exit)
{
    g_count_delete = 0;
    {
        Unique_ptr<int, decltype(&Mydeleter)> p(new int(1), &Mydeleter);
    }
    EXPECT_EQ(g_count_delete, 1);
}

TEST(unique_ptr, copy_constructors) {
    static_assert(!std::is_copy_constructible_v<Unique_ptr<int>>);
    static_assert(!std::is_copy_assignable_v<Unique_ptr<int>>);
    EXPECT_TRUE(true);
}

TEST(unique_ptr, move)
{
    Unique_ptr<int> first(new int(67));
    int* ptr = first.get();

    Unique_ptr<int> second(std::move(first));

    EXPECT_EQ(second.get(), ptr);
    EXPECT_EQ(first.get(), nullptr);
}

TEST(unique_ptr, get_test)
{
    int* ptr = new int(67);
    Unique_ptr<int> uniq_ptr(ptr);
    EXPECT_EQ(uniq_ptr.get(), ptr);
}

TEST(unique_ptr, release_test)
{
    Unique_ptr<int> uniq_ptr(new int(67));
    int* ptr = uniq_ptr.release();

    EXPECT_NE(ptr, nullptr);
    EXPECT_EQ(uniq_ptr.get(), nullptr);
    EXPECT_EQ(*ptr, 67);
    delete ptr;
}

TEST(unique_ptr, reset_test1)
{
    g_count_delete = 0;
    Unique_ptr<int, decltype(&Mydeleter)> uniq_ptr(new int(52), &Mydeleter);

    uniq_ptr.reset(new int(42));

    EXPECT_EQ(g_count_delete, 1);
    EXPECT_EQ(*uniq_ptr, 42);
}

TEST(unique_ptr, reset_test2)
{
    g_count_delete = 0;
    Unique_ptr<int, decltype(&Mydeleter)> p(new int(1917), &Mydeleter);

    p.reset();

    EXPECT_EQ(g_count_delete, 1);
    EXPECT_EQ(p.get(), nullptr);
}

TEST(unique_ptr, swap_test)
{
    Unique_ptr<int> a(new int(25));
    Unique_ptr<int> b(new int(52));
    int* ptra = a.get();
    int* ptrb = b.get();

    a.swap(b);

    EXPECT_EQ(a.get(), ptrb);
    EXPECT_EQ(b.get(), ptra);
    EXPECT_EQ(*a, 52);
    EXPECT_EQ(*b, 25);
}

TEST(unique_ptr, bool_test1)
{
    Unique_ptr<int> uniq_ptr;
    EXPECT_FALSE(static_cast<bool>(uniq_ptr));
}

TEST(unique_ptr, bool_test2)
{
    Unique_ptr<int> uniq_ptr(new int(777));
    EXPECT_TRUE(static_cast<bool>(uniq_ptr));
}

TEST(unique_ptr, test_operator)
{
    Unique_ptr<int> a(new int(52));
    *a = 67;
    EXPECT_EQ(*a, 67);
}

TEST(unique_ptr, arrow_test)
{
    Unique_ptr<std::string> uniq_ptr(new std::string("siiuuuuu"));
    EXPECT_EQ(uniq_ptr->size(), 8);
    EXPECT_EQ(*uniq_ptr, "siiuuuuu");
}

TEST(unique_ptr, throw_test)
{
    g_count_delete = 0;
    using Ptr = Unique_ptr<int, decltype(&Mydeleter)>;
    EXPECT_ANY_THROW({
        Ptr p(new int(67), &Mydeleter);
        throw std::runtime_error("error");
    });

    EXPECT_EQ(g_count_delete, 1);
}

TEST(shared_ptr, constructor_without_ptr) {
    Shared_ptr<int> p;
    EXPECT_EQ(p.get(), nullptr);
    EXPECT_EQ(p.use_count(), 0);
    EXPECT_FALSE(static_cast<bool>(p));
}

TEST(shared_ptr, constructor_with_ptr) {
    Shared_ptr<int> p(new int(67));
    EXPECT_EQ(*p, 67);
    EXPECT_EQ(p.use_count(), 1);
    EXPECT_TRUE(static_cast<bool>(p));
}

TEST(shared_ptr, copy_constructor) {
    Shared_ptr<int> first(new int(67));
    Shared_ptr<int> second(first);

    EXPECT_EQ(first.use_count(), 2);
    EXPECT_EQ(second.use_count(), 2);
    EXPECT_EQ(first.get(), second.get());
}

TEST(shared_ptr, move) {
    Shared_ptr<int> first(new int(67));
    int* ptr = first.get();

    Shared_ptr<int> second(std::move(first));

    EXPECT_EQ(second.get(), ptr);
    EXPECT_EQ(first.get(), nullptr);
    EXPECT_EQ(second.use_count(), 1);
    EXPECT_EQ(first.use_count(), 0);
}

TEST(shared_ptr, destroy_scope) {
    Shared_ptr<int> first(new int(52));
    {
        Shared_ptr<int> second(first);
        EXPECT_EQ(first.use_count(), 2);
    }
    EXPECT_EQ(first.use_count(), 1);
}

TEST(shared_ptr, last_owner_destroy) {
    
    {
        Shared_ptr<int> first(new int(67));
        {
            Shared_ptr<int> second(first);
            EXPECT_EQ(first.use_count(), 2);
        }
        EXPECT_EQ(first.use_count(), 1);
    }
    EXPECT_TRUE(true);
}

TEST(shared_ptr, get_test) {
    int* ptr = new int(67);
    Shared_ptr<int> shared_ptr(ptr);
    EXPECT_EQ(shared_ptr.get(), ptr);
}

TEST(shared_ptr, use_count_test) {
    Shared_ptr<int> a(new int(1));
    Shared_ptr<int> b(a);
    Shared_ptr<int> c(b);

    EXPECT_EQ(a.use_count(), 3);
    EXPECT_EQ(b.use_count(), 3);
    EXPECT_EQ(c.use_count(), 3);
}

TEST(shared_ptr, reset_test) {
    Shared_ptr<int> first(new int(42));
    Shared_ptr<int> second(first);
    EXPECT_EQ(first.use_count(), 2);

    first.reset();

    EXPECT_EQ(first.get(), nullptr);
    EXPECT_EQ(first.use_count(), 0);
    EXPECT_EQ(second.use_count(), 1);
}

TEST(shared_ptr, reset_with_ptr_test) {
    Shared_ptr<int> shared_ptr(new int(1));
    shared_ptr.reset(new int(42));

    EXPECT_NE(shared_ptr.get(), nullptr);
    EXPECT_EQ(*shared_ptr, 42);
    EXPECT_EQ(shared_ptr.use_count(), 1);
}

TEST(shared_ptr, swap_test) {
    Shared_ptr<int> a(new int(25));
    Shared_ptr<int> b(new int(52));
    int* ptra = a.get();
    int* ptrb = b.get();

    a.swap(b);

    EXPECT_EQ(a.get(), ptrb);
    EXPECT_EQ(b.get(), ptra);
    EXPECT_EQ(*a, 52);
    EXPECT_EQ(*b, 25);
    EXPECT_EQ(a.use_count(), 1);
    EXPECT_EQ(b.use_count(), 1);
}

TEST(shared_ptr, self_assignment) {
    Shared_ptr<int> first(new int(1));
    int* ptr = first.get();

    first = first;

    EXPECT_EQ(first.get(), ptr);
    EXPECT_EQ(first.use_count(), 1);
    EXPECT_EQ(*first, 1);
}

TEST(shared_ptr, copy_assignment) {
    Shared_ptr<int> first(new int(1));
    Shared_ptr<int> second(new int(2));

    first = second;

    EXPECT_EQ(first.get(), second.get());
    EXPECT_EQ(first.use_count(), 2);
    EXPECT_EQ(second.use_count(), 2);
    EXPECT_EQ(*first, 2);
}

TEST(shared_ptr, move_assignment) {
    Shared_ptr<int> first(new int(1));
    Shared_ptr<int> second(new int(2));
    int* ptr = second.get();

    first = std::move(second);

    EXPECT_EQ(first.get(), ptr);
    EXPECT_EQ(*first, 2);
    EXPECT_EQ(second.get(), nullptr);
    EXPECT_EQ(second.use_count(), 0);
    EXPECT_EQ(first.use_count(), 1);
}

TEST(shared_ptr, bool_test1) {
    Shared_ptr<int> uniq_ptr;
    EXPECT_FALSE(static_cast<bool>(uniq_ptr));
}

TEST(shared_ptr, bool_test2) {
    Shared_ptr<int> uniq_ptr(new int(777));
    EXPECT_TRUE(static_cast<bool>(uniq_ptr));
}

TEST(shared_ptr, test_operator) {
    Shared_ptr<int> first(new int(52));
    *first = 67;
    EXPECT_EQ(*first, 67);
}

TEST(shared_ptr, arrow_test) {
    Shared_ptr<std::string> uniq_ptr(new std::string("siiuuuuu"));
    EXPECT_EQ(uniq_ptr->size(), 8);
    EXPECT_EQ(*uniq_ptr, "siiuuuuu");
}