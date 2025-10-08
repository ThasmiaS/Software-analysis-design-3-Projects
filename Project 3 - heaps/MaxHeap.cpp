#include "MaxHeap.h"

template <class Comparable> 
MaxHeap<Comparable>::MaxHeap(): current_size_(0),max_size_(100000){}
template <class Comparable> 
MaxHeap<Comparable>::MaxHeap(const Comparable arr[], int size): current_size_(size),max_size_(100000)
    {
        if(size > max_size_) 
            throw std::overflow_error("Overflow, when making heap");

        for (int i=1; i <= current_size_; i++)
            array_[i] = arr[i-1];
            
        heapify();
    }

template <class Comparable> 
void MaxHeap<Comparable>::insert(const Comparable& new_item)
    {
         if (current_size_ >= max_size_) 
            throw std::overflow_error("Overflow, when inserting");

        // Percolate up
        int hole = ++current_size_;
        while (hole > 1 && new_item > array_[hole /2]) //moving item up tree if > its parent
        {
            array_[hole] = array_[hole/2];
            hole = hole /2;
        }

        array_[hole] = new_item;
    }

template <class Comparable> 
void MaxHeap<Comparable>::percolateDown(int hole)
    {
        int child ;
        Comparable temp = array_[hole]; // copy the element for later insertion
        while (2* hole <= current_size_) 
        {
            child = hole * 2; // left child of hole
            if (child != current_size_ && array_[child + 1] > array_[child])
                // right child exists and > left , so make larger right child its index
                child ++;
            if(array_[child] > temp) //move larger child up into hole
                array_[hole] = array_[child];
            else break; // both children are < hole
            // move hole down to the child that was moved up
            hole = child;
        }
        array_[hole] = temp; //put temp in correct positon
    }

template <class Comparable> 
Comparable MaxHeap<Comparable>::deleteMax() //delete root = max in maxheap
    {
        if (current_size_ <= 0) 
            throw std::underflow_error("Underflow, when making heap");
        
        Comparable popped=array_[1];
        array_[1] = array_[current_size_];
        current_size_--;
        percolateDown(1);
        return popped; //returns deleted customer
    }

template <class Comparable> 
void MaxHeap<Comparable>::heapify()
    {
        for ( int i = current_size_/2; i > 0; i--) //percolate down eveything exluding leaves
            percolateDown(i);
    }

template <class Comparable> 
int MaxHeap<Comparable>::getSize()
    {
        return current_size_;
    }
    
template <class Comparable> 
void MaxHeap<Comparable>::print()
    {
        for(int i = 1; i <= current_size_; i++)
           std::cout<<array_[i]<<" ";
        
        std::cout<<std::endl;
    }

