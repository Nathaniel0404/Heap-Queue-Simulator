#pragma once
#include <math.h>

#include <iostream>
using namespace std;

#ifndef HEAPHPP
#define HEAPHPP

#define DEFAULTHEAPSIZE 1023
template <class T>
void my_swap(T& a, T& b){
  T temp = a;
  a = b;
  b = temp;
}

template <class T>
class Heap {
 protected:
  T* _heap;
  int _size;

 public:
  Heap() : _size {0} { _heap = new T[DEFAULTHEAPSIZE];}

  int size() const {
    // TODO: implement this
    return _size;
  }

  bool empty() const {
    // TODO: implement this
    if (_size == 0) {
    return true;
    }
    return false;
  }
  void insert(const T&);
  T extractMax();
  T peekMax() const;
  void printHeapArray() const;
  void printTree() const;
  void changeKey(const T& from, const T& to);
  void deleteItem(const T&);
  void bubbleUp(int index);
  void bubbleDown(int index);
  bool isInTree(int index);
  bool isBigger(int a, int b);
  T checkValue(int index);
  int findItem(T value);

  ~Heap() { delete[] _heap; };
};

int left(int index){
  return index * 2 + 1;
}

int right(int index){
  return index * 2 + 2;
}

int parent(int index){
  return floor((index - 1) / 2);
}
template<class T>
bool Heap<T>::isBigger(int a, int b){
  if (_heap[a] > _heap[b]) {
    return true;
  }
  return false;
}
template<class T>
void Heap<T>::bubbleUp(int index){
  T item = _heap[index];
  while (index > 0 && item > _heap[parent(index)]) {
    my_swap(_heap[index], _heap[parent(index)]);
    index = parent(index);
  }
}
template<class T>
bool Heap<T>::isInTree(int index){
  if (index <= _size - 1) {
    return true;
  }
  return false;
}
template<class T>
T Heap<T>::checkValue(int index){
  return _heap[index];
}
template<class T>
void Heap<T>::bubbleDown(int index){
  T item = _heap[index];
  while ((isInTree(left(index)) && !(item > _heap[left(index)])) || (isInTree(right(index)) && !(item > _heap[right(index)]))) {
    if (!isInTree(right(index)) || _heap[left(index)] > _heap[right(index)]) {
      my_swap(_heap[index], _heap[left(index)]);
      index = left(index);
    } else {
      my_swap(_heap[index], _heap[right(index)]);
      index = right(index);
    }
  }
}

template <class T>
void Heap<T>::insert(const T& item) {
  // TODO: implement this
  int level = _size;
  _heap[level] = item;
  
    bubbleUp(level);
  

  _size += 1;
}

template <class T>
T Heap<T>::extractMax() {
  // TODO: implement this
  if (_size == 0) {
    throw std::out_of_range("Heap is empty");
  }
  T max = _heap[0];
  my_swap(_heap[0], _heap[_size-1]);
  _size -= 1;
  bubbleDown(0);
  return max;
}

template <class T>
T Heap<T>::peekMax() const {
  // TODO: What happens if the heap is empty?
  if (_size == 0) {
    throw std::out_of_range("Heap is empty!");
  }
  return _heap[0];
};

template <class T>
void Heap<T>::printHeapArray() const {
  for (int i = 0; i < size(); i++) {
    cout << _heap[i] << " ";
  }
  cout << endl;
}

template<class T>
int Heap<T>::findItem(T value){
  int index;
  bool isInHeap = true;
  
  for (int i = 0; i < _size; i++) {
    if (_heap[i] == value) {
      index = i;
      break;
    } else if (i == _size - 1) {
      isInHeap = false;
    }
  }
  if (_size == 0 || !isInHeap) {
    throw std::out_of_range("Item is not found!");
  }
  return index;
}

template <class T>
void Heap<T>::changeKey(const T& from, const T& to) {
  // TODO: implement this
  
  bool isInHeap = true;
  int index = findItem(from);
  _heap[index] = to;
  if (_heap[index] > _heap[parent(index)]) {
    bubbleUp(index);
  } else {
    bubbleDown(index);
  }
}

template <class T>
void Heap<T>::deleteItem(const T& x) {
  // TODO: implement this
  int index = findItem(x);
  my_swap(_heap[index], _heap[_size - 1]);
  _size -= 1;
  bubbleDown(index);
}

template <class T>
void Heap<T>::printTree() const {
  int parity = 0;
  if (size() == 0) return;
  int space = pow(2, 1 + (int)log2f(size())), i;
  int nLevel = (int)log2f(size()) + 1;
  int index = 0, endIndex;
  int tempIndex;

  for (int l = 0; l < nLevel; l++) {
    index = 1;
    parity = 0;
    for (i = 0; i < l; i++) index *= 2;
    endIndex = index * 2 - 1;
    index--;
    tempIndex = index;
    while (index < size() && index < endIndex) {
      for (i = 0; i < space - 1; i++) cout << " ";
      if (index == 0)
        cout << "|";
      else if (parity)
        cout << "\\";
      else
        cout << "/";
      parity = !parity;
      for (i = 0; i < space; i++) cout << " ";
      index++;
    }
    cout << endl;
    index = tempIndex;
    while (index < size() && index < endIndex) {
      for (i = 0; i < (space - 1 - ((int)log10(_heap[index]))); i++)
        cout << " ";
      cout << _heap[index];
      for (i = 0; i < space; i++) cout << " ";
      index++;
    }

    cout << endl;
    space /= 2;
  }
}

#endif
