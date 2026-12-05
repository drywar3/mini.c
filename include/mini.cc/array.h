#pragma once

#include <mini.c/array.h>
#include <mini.c/default_allocator.h>

namespace mini
{
    template<typename T>
    struct array_iter {
        T *begin_;
        T *end_;

        array_iter(T *array) : begin_(array), end_(array + mini_array_count(array)) {}

        T *begin() { return begin_; }
        T *end()   { return end_; }

        const T *begin() const { return begin_; }
        const T *end()   const { return end_; }
    };

    template<typename T>
    array_iter<T> iterate(T *array) { return array_iter(array); }

    template<typename T>
    struct Array {
        MINI_ARRAY(T) base_ = nullptr;

        Array(Mini_Allocator allocator)
            : base_(MINI_ARRAY_INIT(allocator, T))
        {

        }

        Array() = default;

        static Array init_cap(Mini_Allocator allocator, usize initial_capacity)
        {
            Array arr;
            arr.base_ = MINI_ARRAY_INIT_CAP(allocator, initial_capacity, T);
            return arr;
        }

        bool is_null() const { return base_ == nullptr; }

        void destroy()
        {
            if (base_) mini_array_destroy(base_);
        }

        usize count() const
        {
            MINI_ASSERT(base_ != nullptr,);
            return mini_array_count(base_);
        }

        usize capacity() const
        {
            MINI_ASSERT(base_ != nullptr,);
            return MINI_ARRAY_HDR(base_)->capacity;
        }

        array_iter<T> iter()
        {
            MINI_ASSERT(base_ != nullptr,);
            return iterate(base_);
        }

        array_iter<const T> iter() const
        {
            MINI_ASSERT(base_ != nullptr,);
            return iterate((const T*)base_);
        }

        usize append(T item)
        {
            MINI_ASSERT(base_ != nullptr,);
            mini_array_append(base_, item);
            return count() - 1;
        }

        void append_range(const T *items, usize count)
        {
            MINI_ASSERT(base_ != nullptr,);
            usize index = this->count();
            insert(items, count, index);
        }

        void extend(const Array<T> &other)
        {
            append_range(other.data(), other.count());
        }

        T pop()
        {
            MINI_ASSERT(base_ != nullptr,);
            T last = operator[](count() - 1);
            remove(count() - 1);
            return last;
        }

        void insert(T item, usize index)
        {
            MINI_ASSERT(base_ != nullptr,);
            mini_array_insert(base_, item, index);
        }

        void insert(const T *items, usize count, usize index)
        {
            MINI_ASSERT(base_ != nullptr,);
            mini_array_insert_range(base_, index, items, count);
        }

        void remove(usize index)
        {
            MINI_ASSERT(base_ != nullptr,);
            mini_array_remove(base_, index);
        }

        void clear()
        {
            MINI_ASSERT(base_ != nullptr,);
            mini_array_clear(base_);
        }

        T &operator[](usize index)
        {
            MINI_ASSERT(base_ != nullptr,);
            MINI_ASSERT(index < count(), "Invalid index (%zu). count (%zu)", index, count());
            return base_[index];
        }

        const T &operator[](usize index) const
        {
            MINI_ASSERT(base_ != nullptr,);
            MINI_ASSERT(index < count(), "Invalid index (%zu). count (%zu)", index, count());
            return base_[index];
        }

        T &last() { return operator[](count() - 1); }
        const T &last() const { return operator[](count() - 1); }

        usize empty() const { return count() == 0; }

        T *data() { return base_; }
        const T *data() const { return base_; }

        Mini_Allocator allocator() const { return MINI_ARRAY_HDR(base_)->allocator; }

        template<typename Fn>
        T *find_first(Fn fn)
        {
            for (auto &x : iter()) {
                if (fn(x)) return &x;
            }
            return nullptr;
        }
    };


    template<typename T>
    Array<T> arr_from_range(const T *items, usize count, Mini_Allocator allocator = mini_default_allocator())
    {
        Array<T> arr{allocator};
        arr.append_range(items, count);
        return arr;
    }

} // namespace mini
