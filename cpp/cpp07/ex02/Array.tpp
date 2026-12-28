#ifndef ARRAY_TPP
#define ARRAY_TPP

// Default constructor
template <typename T>
Array<T>::Array() : _data(NULL), _size(0)
{
}

// Size constructor
template <typename T>
Array<T>::Array(unsigned int n) : _data(NULL), _size(n)
{
    _data = new T[n]();
}

// Copy constructor
template <typename T>
Array<T>::Array(const Array& other) : _data(NULL), _size(other._size)
{
    if (_size > 0)
    {
        _data = new T[_size];
        for (unsigned int i = 0; i < _size; i++)
            _data[i] = other._data[i];
    }
}

// Assignment operator
template <typename T>
Array<T>& Array<T>::operator=(const Array& other)
{
    if (this == &other)
        return *this;

    delete[] _data;

    _size = other._size;
    _data = NULL;

    if (_size > 0)
    {
        _data = new T[_size];
        for (unsigned int i = 0; i < _size; i++)
            _data[i] = other._data[i];
    }
    return *this;
}

// Destructor
template <typename T>
Array<T>::~Array()
{
    delete[] _data;
}

// Non-const access
template <typename T>
T& Array<T>::operator[](unsigned int index)
{
    if (index >= _size)
        throw std::out_of_range("Index out of bounds");
    return _data[index];
}

// Const access
template <typename T>
const T& Array<T>::operator[](unsigned int index) const
{
    if (index >= _size)
        throw std::out_of_range("Index out of bounds");
    return _data[index];
}

// Size
template <typename T>
unsigned int Array<T>::size() const
{
    return _size;
}

#endif
