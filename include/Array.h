#pragma once
#include <cstdlib>
#include <utility>

template<typename T>
class Array final {
private:
    T* data_;
    int size_;
    int capacity_;

    void grow();
public:


    // Конструкторы и деструкторы
    Array();
    explicit Array(int capacity);
    ~Array();

    // Копирование и перемещение
    Array(const Array& other);
    Array& operator=(const Array& other);
    Array(Array&& other) noexcept;
    Array& operator=(Array&& other) noexcept;

    // Основные методы
    int insert(const T& value);
    int insert(int index, const T& value);
    void remove(int index);

    const T& operator[](int index) const;
    T& operator[](int index);
    int size() const;

    // Итератор
    class Iterator {
    private:
        T* data_;
        int size_;
        int index_;
        bool reverse_;
    public:
        Iterator(T* data, int size, int index, bool reverse);

        const T& get() const;
        void set(const T& value);
        void next();
        bool hasNext() const;


        T& operator*() const;
        Iterator& operator++();
        Iterator operator++(int);

        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;


        // для лабы 3
        Iterator operator+(int offset) const;
        Iterator operator-(int offset) const;

        int operator-(const Iterator& other) const;

        Iterator& operator--();
        Iterator operator--(int);

        bool operator<(const Iterator& other) const;
        bool operator>(const Iterator& other) const;
        bool operator<=(const Iterator& other) const;
        bool operator>=(const Iterator& other) const;
    };


    // Константный итератор
    class ConstIterator {
    private:
        const T* data_;
        int size_;
        int index_;
        bool reverse_;
    public:
        ConstIterator(const T* data, int size, int index, bool reverse);

        const T& get() const;
        void next();
        bool hasNext() const;

        const T& operator*() const;
        ConstIterator& operator++();
        ConstIterator operator++(int);

        bool operator==(const ConstIterator& other) const;
        bool operator!=(const ConstIterator& other) const;
    };

    Iterator iterator();
    ConstIterator iterator() const;
    Iterator reverseIterator();
    ConstIterator reverseIterator() const;


    Iterator begin();
    Iterator end();
    ConstIterator begin() const;
    ConstIterator end() const;
    ConstIterator cbegin() const;
    ConstIterator cend() const;
};



// КОНСТРУКТОРЫ И ДЕСТРУКТОРЫ
template<typename T>
Array<T>::Array()
{
    capacity_ = 8;
    size_ = 0;
    data_ = static_cast<T*>(malloc(capacity_ * sizeof(T)));
    if (!data_) throw std::bad_alloc();
}

template<typename T>
Array<T>::Array(int capacity) {
    capacity_ = (capacity < 0) ? 8 : capacity;
    size_ = 0;
    data_ = static_cast<T*>(malloc(capacity_ * sizeof(T)));
    if (!data_) throw std::bad_alloc();
}


template<typename T>
Array<T>::~Array() {
    for (int i = 0; i < size_; ++i) data_[i].~T();

    free(data_);

    data_ = nullptr;
}

// КОПИРОВАНИЕ
template<typename T>
Array<T>::Array(const Array<T>& other) : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ > 0) {
        data_ = static_cast<T*>(malloc(sizeof(T) * capacity_));
        if (!data_) throw std::bad_alloc();

        int constructed = 0;
        try {
            for (int i = 0; i < size_; ++i) {
                new (&data_[i]) T(other.data_[i]);
                ++constructed;
            }
        }
        catch (...) {
            for (int i = 0; i < constructed; ++i) data_[i].~T();
            free(data_);
            throw;
        }
    }
}


template<typename T>
Array<T>& Array<T>::operator=(const Array<T>& other) {
    if (this != &other) {
        Array<T> tmp(other);
        std::swap(data_, tmp.data_);
        std::swap(size_, tmp.size_);
        std::swap(capacity_, tmp.capacity_);
    }
    return *this;
}

// ПРИСВАИВАНИЕ
template<typename T>
Array<T>::Array(Array<T>&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

template<typename T>
Array<T>& Array<T>::operator=(Array<T>&& other) noexcept {
    if (this != &other) {
        for (int i = 0; i < size_; ++i) data_[i].~T();
        free(data_);

        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}


//РАСШИРЕНИЕ МАССИВА
template<typename T>
void Array<T>::grow() {
    long long proposed = (capacity_ == 0) ? 8LL
        : static_cast<long long>(capacity_) * 2;
    if (proposed > std::numeric_limits<int>::max())
        throw std::length_error("Array capacity overflow");
    int newCapacity = static_cast<int>(proposed);

    T* newData = static_cast<T*>(malloc(sizeof(T) * newCapacity));
    if (!newData) throw std::bad_alloc();

    int constructed = 0;
    try {
        for (int i = 0; i < size_; ++i) {
            new (&newData[i]) T(std::move_if_noexcept(data_[i]));
            ++constructed;
        }
    }
    catch (...) {
        for (int i = 0; i < constructed; ++i) newData[i].~T();
        free(newData);
        throw;
    }

    for (int i = 0; i < size_; ++i) data_[i].~T();
    free(data_);

    data_ = newData;
    capacity_ = newCapacity;
}

// ВСТАВКА
template<typename T>
int Array<T>::insert(const T& value) {
    if (size_ == capacity_) grow();

    new (&data_[size_]) T(value);
    return size_++;
}

//ВСТАВКА ПО ИНДЕКСУ
template<typename T>
int Array<T>::insert(int index, const T& value) {
    if (size_ == capacity_) grow();

    for (int i = size_; i > index; --i) {
        new (&data_[i]) T(std::move_if_noexcept(data_[i - 1]));
        data_[i - 1].~T();
    }

    new (&data_[index]) T(value);
    ++size_;
    return index;
}


//УДАЛЕНИЕ
template<typename T>
void Array<T>::remove(int index) {
    for (int i = index; i < size_ - 1; ++i) {
        data_[i].~T();
        new (&data_[i]) T(std::move_if_noexcept(data_[i + 1]));
    }
    data_[size_ - 1].~T();
    --size_;
}


//ОПЕРАТОРЫ
template<typename T>
const T& Array<T>::operator[](int index) const {
    return data_[index];
}

template<typename T>
T& Array<T>::operator[](int index) {
    return data_[index];
}

template<typename T>
int Array<T>::size() const {
    return size_;
}



// ИТЕРАТОР
template<typename T>
Array<T>::Iterator::Iterator(T* data, int size, int index, bool reverse)
    : data_(data), size_(size), index_(index), reverse_(reverse) {
}

template<typename T>
const T& Array<T>::Iterator::get() const { return data_[index_]; }

template<typename T>
void Array<T>::Iterator::set(const T& value) { data_[index_] = value; }

template<typename T>
void Array<T>::Iterator::next() {
    if (reverse_) --index_;
    else          ++index_;
}

template<typename T>
bool Array<T>::Iterator::hasNext() const {
    return reverse_ ? (index_ > 0) : (index_ < size_ - 1);
}

template<typename T>
T& Array<T>::Iterator::operator*() const { return data_[index_]; }

template<typename T>
typename Array<T>::Iterator& Array<T>::Iterator::operator++() {
    next();
    return *this;
}

template<typename T>
typename Array<T>::Iterator Array<T>::Iterator::operator++(int) {
    Iterator tmp = *this;
    next();
    return tmp;
}

template<typename T>
bool Array<T>::Iterator::operator==(const Iterator& other) const {
    return data_ == other.data_ && index_ == other.index_ && reverse_ == other.reverse_;
}

template<typename T>
bool Array<T>::Iterator::operator!=(const Iterator& other) const {
    return !(*this == other);
}

template<typename T>
typename Array<T>::Iterator Array<T>::Iterator::operator+(int offset) const {
    int actual_offset = reverse_ ? -offset : offset;
    return Iterator(data_, size_, index_ + actual_offset, reverse_);
}

template<typename T>
typename Array<T>::Iterator Array<T>::Iterator::operator-(int offset) const {
    int actual_offset = reverse_ ? -offset : offset;
    return Iterator(data_, size_, index_ - actual_offset, reverse_);
}

template<typename T>
int Array<T>::Iterator::operator-(const Iterator& other) const {
    return index_ - other.index_;
}

template<typename T>
typename Array<T>::Iterator& Array<T>::Iterator::operator--() {
    --index_;
    return *this;
}

template<typename T>
typename Array<T>::Iterator Array<T>::Iterator::operator--(int) {
    Iterator tmp = *this;
    --index_;
    return tmp;
}

template<typename T>
bool Array<T>::Iterator::operator<(const Iterator& other) const {
    return index_ < other.index_;
}

template<typename T>
bool Array<T>::Iterator::operator>(const Iterator& other) const {
    return index_ > other.index_;
}

template<typename T>
bool Array<T>::Iterator::operator<=(const Iterator& other) const {
    return index_ <= other.index_;
}

template<typename T>
bool Array<T>::Iterator::operator>=(const Iterator& other) const {
    return index_ >= other.index_;
}



// КОНСТАНТНЫЙ ИТЕРАТОР
template<typename T>
Array<T>::ConstIterator::ConstIterator(const T* data, int size, int index, bool reverse)
    : data_(data), size_(size), index_(index), reverse_(reverse) {
}

template<typename T>
const T& Array<T>::ConstIterator::get() const {
    return data_[index_];
}

template<typename T>
void Array<T>::ConstIterator::next() {
    if (reverse_) --index_;
    else          ++index_;
}

template<typename T>
bool Array<T>::ConstIterator::hasNext() const {
    return reverse_ ? (index_ > 0) : (index_ < size_ - 1);
}

template<typename T>
const T& Array<T>::ConstIterator::operator*() const {
    return data_[index_];
}

template<typename T>
typename Array<T>::ConstIterator& Array<T>::ConstIterator::operator++() {
    next();
    return *this;
}

template<typename T>
typename Array<T>::ConstIterator Array<T>::ConstIterator::operator++(int) {
    ConstIterator tmp = *this;
    next();
    return tmp;
}

template<typename T>
bool Array<T>::ConstIterator::operator==(const ConstIterator& other) const {
    return data_ == other.data_ && index_ == other.index_ && reverse_ == other.reverse_;
}

template<typename T>
bool Array<T>::ConstIterator::operator!=(const ConstIterator& other) const {
    return !(*this == other);
}



//ИТЕРАТОРЫ ОБЫЧНЫЕ И КОНСТАНТНЫЕ, ПРЯМЫЕ И РЕВЕРСИВНЫЕ
template<typename T>
typename Array<T>::Iterator Array<T>::iterator() {
    return Iterator(data_, size_, 0, false);
}

template<typename T>
typename Array<T>::Iterator Array<T>::reverseIterator() {
    return Iterator(data_, size_, size_ - 1, true);
}

template<typename T>
typename Array<T>::ConstIterator Array<T>::iterator() const {
    return ConstIterator(data_, size_, 0, false);
}

template<typename T>
typename Array<T>::ConstIterator Array<T>::reverseIterator() const {
    return ConstIterator(data_, size_, size_ - 1, true);
}


// range-for
template<typename T>
typename Array<T>::Iterator Array<T>::begin() {
    return Iterator(data_, size_, 0, false);
}

template<typename T>
typename Array<T>::Iterator Array<T>::end() {
    return Iterator(data_, size_, size_, false);
}

template<typename T>
typename Array<T>::ConstIterator Array<T>::begin() const {
    return ConstIterator(data_, size_, 0, false);
}

template<typename T>
typename Array<T>::ConstIterator Array<T>::end() const {
    return ConstIterator(data_, size_, size_, false);
}

template<typename T>
typename Array<T>::ConstIterator Array<T>::cbegin() const {
    return ConstIterator(data_, size_, 0, false);
}

template<typename T>
typename Array<T>::ConstIterator Array<T>::cend() const {
    return ConstIterator(data_, size_, size_, false);
}