/**********************************************************************
** File:      squeue.cpp
** Project:   CMSC 341 Project 3, Spring 2025
** Author:    Christian Wilkins
** Date:      4/15/2025
** Section:   2
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the SQueue class.
**
**
***********************************************************************/
#include "squeue.h"

// Overloaded Constructor
// Makes a SQueue
SQueue::SQueue(prifn_t priFn, HEAPTYPE heapType, STRUCTURE structure) 
{
  // initialize variables
  m_heap = nullptr;
  m_size = 0;
  m_priorFunc = priFn;
  m_heapType = heapType;
  m_structure = structure;  
}


// SQueue destructor
// deletes the heap and all of its nodes
SQueue::~SQueue() 
{  
  // clear does all of the work
  clear();

  // delete the heap
  delete m_heap;

  // reinitialize member variables
  m_heap = nullptr;
  m_size = 0;
  m_priorFunc = nullptr;
}


// clear()
// clears the queue
void SQueue::clear() 
{
  // loop through heap popping top post until it is empty
  while (m_heap != nullptr) 
  {
    // pop top post from queue
    getNextPost();
  }    

  // reinitiallize member variables
  m_heap = nullptr;
  m_size = 0;
  m_priorFunc = m_priorFunc;
  m_heapType = MINHEAP;
  m_structure = SKEW;
}


// copy constructor
// creates a new copy squeue
SQueue::SQueue(const SQueue& rhs) 
{  
  // check for self assignment
  if (this == &rhs) 
  {
    return;
  }

  // copy the variables
  m_size = rhs.m_size;
  m_priorFunc = rhs.m_priorFunc;
  m_heapType = rhs.m_heapType;
  m_structure = rhs.m_structure;

  // rhs is not empty, then copy nodes
  if (rhs.m_heap != nullptr) 
  {
    // create a new heap
    m_heap = postOrderCopy(rhs.m_heap);
  }
  else 
  {
    m_heap = nullptr;
  }  
}


// overloaded assignment operator
// copies rhs queue to this one
SQueue& SQueue::operator=(const SQueue& rhs) 
{  
  // check for self assignment
  if (this == &rhs) 
  {
    return *this;
  }
  
  // clear the queue
  clear();

  // copy the variables
  m_size = rhs.m_size;
  m_priorFunc = rhs.m_priorFunc;
  m_heapType = rhs.m_heapType;
  m_structure = rhs.m_structure;

  // rhs is not empty, then copy nodes
  if (rhs.m_heap != nullptr) 
  {
    // create a new heap
    m_heap = postOrderCopy(rhs.m_heap);
  }
  else 
  {
    m_heap = nullptr;
  }  
  return *this;
}


// mergeWithQueue()
// merges two SQueues
void SQueue::mergeWithQueue(SQueue& rhs) 
{
  // check for self assignment
  if (this == &rhs) {
    return;
  }

  // if priority functions are different, throw an exception
  if (m_priorFunc != rhs.m_priorFunc) 
  {
    throw domain_error("Cannot merge queues with different priority functions.");
  }

  // if structures are different, throw an exception
  if (m_structure != rhs.m_structure) 
  {
    throw domain_error("Cannot merge queues with different data structures.");
  }

  // Merge the heaps, and leave rhs empty
  if (m_structure == SKEW)
  {
    // skewMerge
    m_heap = skewMerge(m_heap, rhs.m_heap);
    m_size += rhs.m_size;
    rhs.m_heap = nullptr;
    rhs.m_size = 0;
  }
  else if (m_structure == LEFTIST)
  {
    // leftistMerge
    m_heap = leftistMerge(m_heap, rhs.m_heap);
    m_size += rhs.m_size;
    rhs.m_heap = nullptr;
    rhs.m_size = 0;
  }
}


// leftistMerge()
// merges two leftist heaps
Post* SQueue::leftistMerge(Post* root, Post* rhsRoot) 
{
  // if either heap is empty, return the other heap
  if (root == nullptr) 
  {
    return rhsRoot;
  }
  else if (rhsRoot == nullptr) 
  {
    return root;
  }

  //if heap is a minHeap, check which node is smaller
  if (m_heapType == MINHEAP)
    if (m_priorFunc(*root) <= m_priorFunc(*rhsRoot)) 
    {
      // if left is empty just attach other root to it
      if (root->m_left == nullptr)
      {
        root->m_left = rhsRoot;
      }
      // if left is not empty, merge the right with the other root
      else
      {
        root->m_right = leftistMerge(root->m_right, rhsRoot);
        
        // if npl of left is less than right, swap them
        if (root->m_left->m_npl < root->m_right->m_npl)
        {
          Post* temp = root->m_left;
          root->m_left = root->m_right;
          root->m_right = temp;
        }

        // increment npl
        root->m_npl = root->m_right->m_npl + 1;
      }
      return root;
    }  
    // the other root is smaller, so merge the left with the other root
    else
    {
      return leftistMerge(rhsRoot, root);
    }

  //if heap is a maxHeap, check which node is larger
  else if (m_heapType == MAXHEAP)
    if (m_priorFunc(*root) >= m_priorFunc(*rhsRoot)) 
    {
      // if left is empty just attach other root to it
      if (root->m_left == nullptr)
      {
        root->m_left = rhsRoot;
      }
      else
      {
        root->m_right = leftistMerge(root->m_right, rhsRoot);
        // if npl of left is less than right, swap them
        if (root->m_left->m_npl < root->m_right->m_npl)
        {
          Post* temp = root->m_left;
          root->m_left = root->m_right;
          root->m_right = temp;
        }
        // increment npl
        root->m_npl = root->m_right->m_npl + 1;
      }
      return root;
    }  
    // the other root is larger, so merge the left with the other root
    else
    {
      return leftistMerge(rhsRoot, root);
    }
  else
  {
    return nullptr;
  }
  return nullptr;
}


// skewMerge()
// merges two skew heaps
Post* SQueue::skewMerge(Post* root, Post* rhsRoot) 
{
  // if either heap is empty, return the other heap
  if (root == nullptr) 
  {
    return rhsRoot;
  }
  else if (rhsRoot == nullptr) 
  {
    return root;
  }

  //if heap is a minHeap, check which node is smaller
  if (m_heapType == MINHEAP)
    if (m_priorFunc(*root) <= m_priorFunc(*rhsRoot)) 
    {
      // swap the children and merge
      Post* temp = root->m_right;
      root->m_right = root->m_left;
      root->m_left = skewMerge(rhsRoot, temp);
      return root;
    }
    // the other root is smaller, so merge the left with the other root
    else
    {
      return skewMerge(rhsRoot, root);
    }

  //if heap is a maxHeap, check which node is larger
  else if (m_heapType == MAXHEAP)
    if (m_priorFunc(*root) >= m_priorFunc(*rhsRoot)) 
    {
      // swap the children and merge
      Post* temp = root->m_right;
      root->m_right = root->m_left;
      root->m_left = skewMerge(rhsRoot, temp);
      return root;
    }
    // the other root is larger, so merge the left with the other root
    else
    {
      return skewMerge(rhsRoot, root);
    }
  else
  {
    return nullptr;
  }
  return nullptr;
}


// insertPost()
// inserts a post into the queue
bool SQueue::insertPost(const Post& post) 
{
  if (m_priorFunc(post) == 0) 
  {
    return false;
  }

  // if heap is empty, create root node
  if (m_heap == nullptr) 
  {
    m_heap = new Post(post.getPostID(), post.getNumLikes(), post.getConnectLevel(), 
    post.getPostTime(), post.getInterestLevel());
    m_size++;
    return true;
  } 

  // heap has at least one node
  else 
  {
    // Squeue to be merged with original SQueue
    SQueue mergeSqueue(m_priorFunc, m_heapType, m_structure);
    mergeSqueue.insertPost(post);
    mergeWithQueue(mergeSqueue);
    return true;
  } 
  // if it reaches here, which it shouldn't, return false
  return false;
}


// numPosts()
// returns the number of posts in the queue
int SQueue::numPosts() const 
{  
  return m_size;
}


// getPriorityFN()
// returns the priority function of the queue
prifn_t SQueue::getPriorityFn() const 
{  
  return m_priorFunc;
}


// getNextPost()
// returns the next post in the queue 
Post SQueue::getNextPost() 
{ 
  // if heap empty, throw exception
  if(m_heap == nullptr)
  {
    throw out_of_range("Empty Heap");
    return *m_heap;
  }

  // make right into a new queue and merge it with left
  else
  {
    Post *temp = m_heap;
    
    // check structure type and merge accordingly
    if (m_structure == LEFTIST)
    {
      m_heap = leftistMerge(m_heap->m_left, m_heap->m_right);
    }
    else
    {
      m_heap = skewMerge(m_heap->m_left, m_heap->m_right);
    }
    // decrement size and delete the temp node
    m_size--;
    Post returnPost = *temp;
    delete temp;
    return returnPost;
  }
}


// setPriorityFn()
// sets the priority function of the queue
void SQueue::setPriorityFn(prifn_t priFn, HEAPTYPE heapType) 
{  
  // make temp queue to hold the posts     
  SQueue temp(priFn, heapType, m_structure);
  // loop through the heap and insert posts into the new queue
  while (m_heap != nullptr) 
  {
    // get the next post and insert it into the new queue
    temp.insertPost(getNextPost());
  }
  m_heapType = heapType;
  m_priorFunc = priFn;
  mergeWithQueue(temp);               
}


// setStructure()
// sets the structure type of the queue
void SQueue::setStructure(STRUCTURE structure)
{    
  // make temp queue to hold the posts
  SQueue temp(m_priorFunc, m_heapType, structure);
  // loop through the heap and insert posts into the new queue
  while (m_heap != nullptr) 
  {
    // get the next post and insert it into the new queue
    temp.insertPost(getNextPost());
  }
  m_structure = structure;
  mergeWithQueue(temp);
}


// getStructure()
// returns the structure type of the queue
STRUCTURE SQueue::getStructure() const 
{  
  return m_structure;
}


// getHeapType()
// returns the heap type of the queue
HEAPTYPE SQueue::getHeapType() const 
{
  return m_heapType;
}


// printPostsQueue()
// Prints the contents of the queue using preorder traversal
void SQueue::printPostsQueue() const
{  
  cout << "Contents of the queue: " << endl;
  // call to print inorder
  preOrderPrint(m_heap);
}


// preOrderPrint()
// Prints the contents of the queue using preorder traversal
Post* SQueue::preOrderPrint(Post* current) const
{
  // if current is not null, print the post
  if (current != nullptr) {
    cout << "[" << m_priorFunc(*current) << "] " << *current << endl;
    preOrderPrint(current->m_left);
    preOrderPrint(current->m_right);
  }
  return current;
}


// postOrderCopy()
// Copies the posts in the queue using postorder traversal
Post* SQueue::postOrderCopy(Post* current)
{
  // base case
  if (current == nullptr) 
  {
    return nullptr;
  }

  // copy left and right subtrees into left and right
  // nodes
  Post* left = postOrderCopy(current->m_left);
  Post* right = postOrderCopy(current->m_right);
  
  // create a new post based on current post
  Post* newPost = new Post(current->m_postID, current->m_likes, current->m_connectLevel, 
                           current->m_postTime, current->m_interestLevel);
  newPost->m_npl = current->m_npl;
  newPost->m_left = left;
  newPost->m_right = right;
  return newPost;
}


void SQueue::dump() const {
  if (m_size == 0) {
    cout << "Empty heap.\n" ;
  } else {
      dump(m_heap);
  }
  cout << endl;
}


void SQueue::dump(Post *pos) const {
  if ( pos != nullptr ) {
    cout << "(";
    dump(pos->m_left);
    if (m_structure == SKEW)
        cout << m_priorFunc(*pos) << ":" << pos->m_postID;
    else
        cout << m_priorFunc(*pos) << ":" << pos->m_postID << ":" << pos->m_npl;
    dump(pos->m_right);
    cout << ")";
  }
}


ostream& operator<<(ostream& sout, const Post& post) {
  sout  << "Post#: " << post.getPostID()
        << ", likes#: " << post.getNumLikes() 
        << ", connect level: " << post.getConnectLevel();
  return sout;
}
