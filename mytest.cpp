/**********************************************************************
** File:      mytest.cpp
** Project:   CMSC 341 Project 3, Spring 2025
** Author:    Christian Wilkins
** Date:      4/15/2025
** Section:   2
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function declarations and definitions of the
** tester class and is the driver file for testing the squeue classes.
**
**
***********************************************************************/

#include "squeue.h"
#include <math.h>
#include <algorithm>
#include <random>
#include <vector>
using namespace std;

enum RANDOM {UNIFORMINT, UNIFORMREAL, NORMAL, SHUFFLE};
class Random {
public:
    Random(){}
    Random(int min, int max, RANDOM type=UNIFORMINT, int mean=50, int stdev=20) : m_min(min), m_max(max), m_type(type)
    {
        if (type == NORMAL){
            //the case of NORMAL to generate integer numbers with normal distribution
            m_generator = std::mt19937(m_device());
            //the data set will have the mean of 50 (default) and standard deviation of 20 (default)
            //the mean and standard deviation can change by passing new values to constructor 
            m_normdist = std::normal_distribution<>(mean,stdev);
        }
        else if (type == UNIFORMINT) {
            //the case of UNIFORMINT to generate integer numbers
            // Using a fixed seed value generates always the same sequence
            // of pseudorandom numbers, e.g. reproducing scientific experiments
            // here it helps us with testing since the same sequence repeats
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_unidist = std::uniform_int_distribution<>(min,max);
        }
        else if (type == UNIFORMREAL) { //the case of UNIFORMREAL to generate real numbers
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_uniReal = std::uniform_real_distribution<double>((double)min,(double)max);
        }
        else { //the case of SHUFFLE to generate every number only once
            m_generator = std::mt19937(m_device());
        }
    }
    void setSeed(int seedNum){
        // we have set a default value for seed in constructor
        // we can change the seed by calling this function after constructor call
        // this gives us more randomness
        m_generator = std::mt19937(seedNum);
    }
    void init(int min, int max){
        m_min = min;
        m_max = max;
        m_type = UNIFORMINT;
        m_generator = std::mt19937(10);// 10 is the fixed seed value
        m_unidist = std::uniform_int_distribution<>(min,max);
    }
    void getShuffle(vector<int> & array){
        // this function provides a list of all values between min and max
        // in a random order, this function guarantees the uniqueness
        // of every value in the list
        // the user program creates the vector param and passes here
        // here we populate the vector using m_min and m_max
        for (int i = m_min; i<=m_max; i++){
            array.push_back(i);
        }
        shuffle(array.begin(),array.end(),m_generator);
    }

    void getShuffle(int array[]){
        // this function provides a list of all values between min and max
        // in a random order, this function guarantees the uniqueness
        // of every value in the list
        // the param array must be of the size (m_max-m_min+1)
        // the user program creates the array and pass it here
        vector<int> temp;
        for (int i = m_min; i<=m_max; i++){
            temp.push_back(i);
        }
        std::shuffle(temp.begin(), temp.end(), m_generator);
        vector<int>::iterator it;
        int i = 0;
        for (it=temp.begin(); it != temp.end(); it++){
            array[i] = *it;
            i++;
        }
    }

    int getRandNum(){
        // this function returns integer numbers
        // the object must have been initialized to generate integers
        int result = 0;
        if(m_type == NORMAL){
            //returns a random number in a set with normal distribution
            //we limit random numbers by the min and max values
            result = m_min - 1;
            while(result < m_min || result > m_max)
                result = m_normdist(m_generator);
        }
        else if (m_type == UNIFORMINT){
            //this will generate a random number between min and max values
            result = m_unidist(m_generator);
        }
        return result;
    }

    double getRealRandNum(){
        // this function returns real numbers
        // the object must have been initialized to generate real numbers
        double result = m_uniReal(m_generator);
        // a trick to return numbers only with two deciaml points
        // for example if result is 15.0378, function returns 15.03
        // to round up we can use ceil function instead of floor
        result = std::floor(result*100.0)/100.0;
        return result;
    }

    string getRandString(int size){
        // the parameter size specifies the length of string we ask for
        // to use ASCII char the number range in constructor must be set to 97 - 122
        // and the Random type must be UNIFORMINT (it is default in constructor)
        string output = "";
        for (int i=0;i<size;i++){
            output = output + (char)getRandNum();
        }
        return output;
    }
    
    int getMin(){return m_min;}
    int getMax(){return m_max;}
    private:
    int m_min;
    int m_max;
    RANDOM m_type;
    std::random_device m_device;
    std::mt19937 m_generator;
    std::normal_distribution<> m_normdist;//normal distribution
    std::uniform_int_distribution<> m_unidist;//integer uniform distribution
    std::uniform_real_distribution<double> m_uniReal;//real uniform distribution

};

int priorityFn1(const Post &post);// works with a MAXHEAP
int priorityFn2(const Post &post);// works with a MINHEAP

class Tester
{
  public:

  // Name: testOverloadedConstructorNormalCase()
  // Description: Tests if squeue default  constructor works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testOverloadedConstructorNormalCase();

  // Name testGetStrucNormalCase()
  // Description: Tests if the getStruc() function works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testGetStrucNormalCase();

  // Name: testGetHeapTypeNormalCase()
  // Description: Tests if the getHeapType() function works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testGetHeapTypeNormalCase();

  // Name: testGetPriorityFnNormalCase()
  // Description: Tests if the getPriorityFn() function works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testGetPriorityFnNormalCase();

  // Name: testInsertPostMINNormalCase()
  // Description: Tests if the insertPost() function works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testInsertPostMINNormalCase();

  // Name: testInsertPostMAXNormalCase()
  // Description: Tests if the insertPost() function works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testInsertPostMAXNormalCase();

  // Name: testInsertPostMINEdgeCase()
  // Description: Tests if the insertPost() function works properly given 
  //               an edge case
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testInsertPostMINEdgeCase();

  // Name: testGetNextPostMINCase()
  // Description: Tests if the getNextPost() function works properly
  // PreConditions: None 
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testGetNextPostMINCase();

  // Name: testGetNextPostMAXCase()
  // Description: Tests if the getNextPost() function works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testGetNextPostMAXCase();

  // Name: testGetNextPostEdgeCase()
  // Description: Tests if the getNextPost() function works properly
  //              given an edge case
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testGetNextPostEdgeCase();

  // Name: testGetNextPostErrorCase()
  // Description: Tests if the getNextPost() function works properly
  //               given an error case
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testGetNextPostErrorCase();

  // Name: testNumPostsNormalCase()
  // Description: Tests if the numPosts() function works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testNumPostsNormalCase();

  // Name: testNumPostsEdgeCase()
  // Description: Tests if the numPosts() function works properly given
  //               an edge case
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testNumPostsEdgeCase();

  // Name: testSetStructureNormalCase()
  // Description: Tests if the setStructure() function works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testSetStructureNormalCase();

  // Name: testSetStructureLeftist()
  // Description: Tests if the setStructure() function works properly given
  //               a leftist tree and NPL properties are correct
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testSetStructureLeftist();

  // Name: testLeftistNPL();
  // Description: Tests if the NPL property is correct for a leftist tree
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testLeftistNPL();

  // Name: testLeftistProperty();
  // Description: Tests if the leftist property is correct for a leftist tree
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testLeftistProperty();

  // Name: testSetPriorityFnNormalCase()
  // Description: Tests if the setPriorityFn() function works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testSetPriorityFnNormalCase();

  // Name: testSetPriorityFnEdgeCase()
  // Description: Tests if the setPriorityFn() function works properly
  //               given an edge case
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testSetPriorityFnEdgeCase();

  // Name: testMergeWithQueueNormalCase()
  // Description: Tests if the mergeWithQueue function works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testMergeWithQueueNormalCase();

  // Name: testMergeWithQueueEdgeCase()
  // Description: Tests if the mergeWithQueue function works properly
  //               given an edge case
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testMergeWithQueueEdgeCase();

  // Name: testMergeWithQueueErrorCase()
  // Description:: Tests if the mergeWithQueue function works properly
  //               given an error case
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testMergeWithQueueErrorCase();

  // Name: testClearNormalCase()
  // Description: Tests if the clear() function works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testClearNormalCase();

  // Name: testClearEdgeCase()
  // Description: Tests if the clear() function works properly
  //               given an edge case
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testClearEdgeCase();

  // Name: testClearErrorCase()
  // Description: Tests if the clear() function works properly
  //               given an error case
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testClearErrorCase();

  // Name: testCopyConstructorNormalCase()
  // Description: Tests if the copy constructor function works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testCopyConstructorNormalCase();

  // Name: testCopyConstructorEdgeCase()
  // Description: Tests if the copy constructor function works properly
  //               given an edge case
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testCopyConstructorEdgeCase();

  // Name: testDestructorNormalCase()
  // Description: Tests if the destructor function works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testDestructorNormalCase();

  // Name: testDestructorEdgeCase()
  // Description: Tests if the destructor function works properly
  //               given an edge case
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testDestructorEdgeCase();

  // Name: testDestructorErrorCase()
  // Description: Tests if the destructor function works properly
  //               given an error case
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testDestructorErrorCase();

  // Name: testAssignmentOperatorNormalCase()
  // Description: Tests if the assignment operator function works properly
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testAssignmentOperatorNormalCase();

  // Name: testAssignmentOperatorEdgeCase()
  // Description: Tests if the assignment operator function works properly
  //               given an edge case
  // PreConditions: None
  // PostConditions: Returns a bool value indicating if correct result
  //                 was attained
  bool testAssignmentOperatorEdgeCase();

  private:
  // Name: postOrderHelper()
  // Description: Helper function to traverse tree to later check values
  // PreConditions: a heap
  // PostConditions: Returns a node in the tree
  bool postOrderHelper(Post* root, int priority, prifn_t priorityFn, HEAPTYPE heapType, STRUCTURE struc);

  // Name: postOrderSum()
  // Description: Helper function to traverse tree and sum its values
  // PreConditions: a Heap
  // PostConditions: Returns the sum of the posts in the tree
  int postOrderSum(Post* root, int & sum);
};


int main()
{
  // Create the tester object
  Tester tester;

  tester.testOverloadedConstructorNormalCase();
  tester.testGetStrucNormalCase();
  tester.testGetHeapTypeNormalCase();
  tester.testGetPriorityFnNormalCase();
  tester.testInsertPostMINNormalCase();
  tester.testInsertPostMAXNormalCase();
  tester.testInsertPostMINEdgeCase();
  tester.testGetNextPostMINCase();
  tester.testGetNextPostMAXCase();
  tester.testGetNextPostEdgeCase();
  tester.testGetNextPostErrorCase();
  tester.testNumPostsNormalCase();
  tester.testNumPostsEdgeCase();
  tester.testSetStructureNormalCase();
  tester.testSetStructureLeftist();
  tester.testLeftistNPL();
  tester.testLeftistProperty();
  tester.testSetPriorityFnNormalCase();
  tester.testSetPriorityFnEdgeCase();
  tester.testMergeWithQueueNormalCase();
  tester.testMergeWithQueueEdgeCase();
  tester.testMergeWithQueueErrorCase();
  tester.testClearNormalCase();
  tester.testClearEdgeCase();
  tester.testClearErrorCase();
  tester.testCopyConstructorNormalCase();
  tester.testCopyConstructorEdgeCase();
  tester.testDestructorNormalCase();
  tester.testDestructorEdgeCase();  
  tester.testDestructorErrorCase();
  tester.testAssignmentOperatorNormalCase();
  tester.testAssignmentOperatorEdgeCase();
  return 0;
}


// testOverloadedConstructorNormalCase()
// Returns a bool value indicating if test passed
bool Tester::testOverloadedConstructorNormalCase()
{
  bool testPass = false;                                // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);     // test object

  // If we can even reference testSqueue then it is created
  if (testSqueue.m_size == 0)
  {
    testPass = true;
  }
  else
  {
    testPass = false;
  }
  return testPass;
}


// testGetStrucNormalCase()
// Returns a bool value indicating if test passed
bool Tester::testGetStrucNormalCase()
{
  bool testPass = false;                                // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);     // test object

  // If getStruc() returns LEFTIST then the test passed
  if (testSqueue.getStructure() == LEFTIST)
  {
    testPass = true;
  }
  else
  {
    testPass = false;
  }
  return testPass;
}


// testGetHeapTypeNormalCase()
// Returns a bool value indicating if test passed
bool Tester::testGetHeapTypeNormalCase()
{
  bool testPass = false;                                // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);     // test object

  // If getHeapType() returns MINHEAP then the test passed
  if (testSqueue.getHeapType() == MINHEAP)
  {
    testPass = true;
  }
  else
  {
    testPass = false;
  }
  return testPass;
}


// testGetPriorityFnNormalCase()
// Returns a bool value indicating if test passed
bool Tester::testGetPriorityFnNormalCase()
{
  bool testPass = false;                                // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);     // test object

  // If getPriorityFn() returns priorityFn2 then the test passed
  if (testSqueue.getPriorityFn() == priorityFn2)
  {
    testPass = true;
  }
  else
  {
    testPass = false;
  }
  return testPass;
}


// testInsertPostMINNormalCase()
// Returns a bool value indicating if test passed
bool Tester::testInsertPostMINNormalCase()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, SKEW);     // test object
  Random randomInt(1, 100, NORMAL);                  // random number generator
  
  // insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post post1(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(post1);
  }
  
  // check if heap is valid, if it is, test passes
  if (postOrderHelper(testSqueue.m_heap, 
                      testSqueue.m_priorFunc(*testSqueue.m_heap),
                      testSqueue.getPriorityFn(), testSqueue.getHeapType(),
                      testSqueue.getStructure()))
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testInsertPostMAXNormalCase()
// Returns a bool value indicating if test passed
bool Tester::testInsertPostMAXNormalCase()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn1, MAXHEAP, LEFTIST);  // test object

  Random randomInt(1, 100, NORMAL);                  // random number generator
  
  // Loop to insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post post1(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(post1);
  }
  
  // Check if the heap is valid, if it is, test passes
  if (postOrderHelper(testSqueue.m_heap, 
                      testSqueue.m_priorFunc(*testSqueue.m_heap),
                      testSqueue.getPriorityFn(), testSqueue.getHeapType(),
                      testSqueue.getStructure()))
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


//testInsertPostMINEdgeCase()
// Returns a bool value indicating if test passed
bool Tester::testInsertPostMINEdgeCase()
{
  bool testPass = false;                              // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);   // test object
  Random randomInt(1, 100, NORMAL);                   // random number generator
  
  testSqueue.insertPost(Post(0, 0, 0, 0, 0)); // insert a post with priority 0

  // Check if the heap is valid and the size is 1, test passes
  if (postOrderHelper(testSqueue.m_heap, 
                      testSqueue.m_priorFunc(*testSqueue.m_heap),
                      testSqueue.getPriorityFn(), testSqueue.getHeapType(),
                      testSqueue.getStructure()) && testSqueue.m_size == 1)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testGetNextPostMINCase()
// Returns a bool value indicating if test passed
bool Tester::testGetNextPostMINCase()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);  // test object
  Random randomInt(1, 100, NORMAL);                  // random number generator
  int size;                                          // size of the queue
  
  // Loop to insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post post1(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(post1);
  }

  // store size of the queue
  size = testSqueue.m_size;

  // remove each node and test if heap is valid after each removal
  for (int i = 0; i < 300; i++)
  {
    // remove the first post
    testSqueue.getNextPost(); 

    // Check if heap isnt valid or size isnt correct, test fails
    if ((testSqueue.m_heap != nullptr && !postOrderHelper(testSqueue.m_heap, 
                      testSqueue.m_priorFunc(*testSqueue.m_heap),
                      testSqueue.getPriorityFn(), testSqueue.getHeapType(),
                      testSqueue.getStructure())) || testSqueue.m_size != size - 1)
    {
      return testPass;
    }
    // decrement the size
    size--;
  }

  // if heap is still valid after each removal, test passes
  testPass = true;  
  return testPass;
}


// testGetNextPostMAXCase()
// Returns a bool value indicating if test passed
bool Tester::testGetNextPostMAXCase()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MAXHEAP, SKEW);     // test object
  Random randomInt(1, 100, NORMAL);                  // random number generator
  int size;                                          // size of the queue
  
  // Loop to insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post post1(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(post1);
  }

  // store size of the queue
  size = testSqueue.m_size;

  // remove each node and test if heap is valid after each removal
  for (int i = 0; i < 300; i++)
  {
    // remove the first post
    testSqueue.getNextPost(); 

    // Check if heap isnt valid or size isnt correct, test fails
    if ((testSqueue.m_heap != nullptr && !postOrderHelper(testSqueue.m_heap, 
                      testSqueue.m_priorFunc(*testSqueue.m_heap),
                      testSqueue.getPriorityFn(), testSqueue.getHeapType(),
                      testSqueue.getStructure())) || testSqueue.m_size != size - 1)
    {
      return testPass;
    }
    // decrement the size
    size--;
  }

  // if heap is still valid after each removal, test passes
  testPass = true;  
  return testPass;
}


// testGetNextPostEdgeCase()
// Returns a bool value indicating if test passed
bool Tester::testGetNextPostEdgeCase()
{
  bool testPass = false;                              // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);   // test object
  Random randomInt(1, 100, NORMAL);                  // random number generator
  
  // Loop to insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post post1(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(post1);
  }

  // Remove all posts
  for (int i = 0; i < 300; i++)
  {
    testSqueue.getNextPost();
  }

  // Check if the heap is empty and size is zero, test passes
  if (testSqueue.m_heap == nullptr && testSqueue.m_size == 0)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testGetNextPostErrorCase()
// Returns a bool value indicating if test passed
bool Tester::testGetNextPostErrorCase()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);   // test object

  // getNextPost should throw an out of range error
  try
  {
    // remove post when there are none
    testSqueue.getNextPost();
  } 
  catch (out_of_range &error)
  {
    testPass = true;
  }  
  return testPass;
}


// testNumPostsNormalCase()
// Returns a bool value indicating if test passed
bool Tester::testNumPostsNormalCase()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);   // test object
  Random randomInt(1, 100, NORMAL);                  // random number generator
  
  // Loop to insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post post1(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(post1);
  }

  // Remove several posts
  testSqueue.getNextPost(); // remove the first post
  testSqueue.getNextPost(); // remove the second post
  testSqueue.getNextPost(); // remove the third post

  // Check if the number of posts is correct, test passes
  if (testSqueue.numPosts() == 297)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testNumPostsEdgeCase()
// Returns a bool value indicating if test passed
bool Tester::testNumPostsEdgeCase()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, SKEW);     // test object
  Random randomInt(1, 100, NORMAL);                  // random number generator
  
  // Loop to insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post post1(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(post1);
  }

  // Remove all posts
  for (int i = 0; i < 300; i++)
  {
    testSqueue.getNextPost();
  }

  // Check if the number of posts is correct, test passes
  if (testSqueue.numPosts() == 0)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testSetStructureNormalCase()
// Returns a bool value indicating if test passed
bool Tester::testSetStructureNormalCase()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);  // test object
  Random randomInt(1, 100, NORMAL);                  // random number generator

  // insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post post1(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(post1);
  }

  // Set the structure to LEFTIST
  testSqueue.setStructure(SKEW);

  // Check if the structure is set correctly, test passes
  if (testSqueue.getStructure() == SKEW && postOrderHelper(testSqueue.m_heap, 
                      testSqueue.m_priorFunc(*testSqueue.m_heap),
                      testSqueue.getPriorityFn(), testSqueue.getHeapType(),
                      testSqueue.getStructure()))
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  } 
  return testPass;
}


// testSetStructureLeftist()
// Returns a bool value indicating if test passed
bool Tester::testSetStructureLeftist()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, SKEW);     // test object
  Random randomInt(1, 100, NORMAL);                  // random number generator

  // insert 300 posts into the queue
  for (int i = 0; i < 20; i++)
  {
    Post post1(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(post1);
  }

  // Set the structure to LEFTIST
  testSqueue.setStructure(LEFTIST);

  // postOrderHelper checks NPL values as it iterates through the list
  // Check if the structure is set correctly and tree is valid, test passes
  if (testSqueue.getStructure() == LEFTIST && postOrderHelper(testSqueue.m_heap, 
                      testSqueue.m_priorFunc(*testSqueue.m_heap),
                      testSqueue.getPriorityFn(), testSqueue.getHeapType(),
                      testSqueue.getStructure()))
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testLeftistNPL()
// Returns a bool value indicating if test passed
bool Tester::testLeftistNPL()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);  // test object
  Random randomInt(1, 100, NORMAL);                  // random number generator

  // insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post post1(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(post1);
  }

  // Check if the NPL property is correct, test passes
  if (postOrderHelper(testSqueue.m_heap, 
                      testSqueue.m_priorFunc(*testSqueue.m_heap),
                      testSqueue.getPriorityFn(), testSqueue.getHeapType(),
                      testSqueue.getStructure()))
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testLeftistProperty()
// Returns a bool value indicating if test passed
bool Tester::testLeftistProperty()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);  // test object
  Random randomInt(1, 100, NORMAL);                  // random number generator

  // insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post post1(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(post1);
  }

  // Check if the leftist property is correct, test passes
  // Postorderhelper checks the npl values of the children and compares
  // to ensure tree is correct
  if (postOrderHelper(testSqueue.m_heap, 
                      testSqueue.m_priorFunc(*testSqueue.m_heap),
                      testSqueue.getPriorityFn(), testSqueue.getHeapType(),
                      testSqueue.getStructure()))
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testSetPriorityFnNormalCase()
// Returns a bool value indicating if test passed
bool Tester::testSetPriorityFnNormalCase()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, SKEW);     // test object
  Random randomInt(1, 100, NORMAL);                  // random number generator
  int sumOne = 0;                                    // to hold sum of ids in first queue (for function)
  int sumTwo = 0;                                    // to hold sum of ids in second queue (for function)
  int queueOne = 0;                                  // to hold sum of ids in first queue
  int queueTwo = 0;                                  // to hold sum of ids in second queue
  Post* queueOneHead = nullptr;                      // to hold head of first queue
  Post* queueTwoHead = nullptr;                      // to hold head of second queue

  // insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post post1(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(post1);
  }

  // get the memory address of current head and sum ids
  queueOneHead = testSqueue.m_heap; 
  queueOne = postOrderSum(testSqueue.m_heap, sumOne); 

  // Set the priority function to priorityFn1
  testSqueue.setPriorityFn(priorityFn1, MAXHEAP);

  // get memory address of second head and sum new tree's ids
  queueTwoHead = testSqueue.m_heap;
  queueTwo = postOrderSum(testSqueue.m_heap, sumTwo); 

  // This checks if priority function is correct, tree is valid, the nodes are the same
  // because the randomized ids all sum to the same number, and the heads are different
  // because the priority function is different
  if (testSqueue.getPriorityFn() == priorityFn1 && postOrderHelper(testSqueue.m_heap, 
                      testSqueue.m_priorFunc(*testSqueue.m_heap),
                      testSqueue.getPriorityFn(), testSqueue.getHeapType(),
                      testSqueue.getStructure()) && queueOne == queueTwo
                      && queueOneHead != queueTwoHead)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testSetPriorityFnEdgeCase()
// Returns a bool value indicating if test passed
bool Tester::testSetPriorityFnEdgeCase()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, SKEW);     // test object
  Random randomInt(1, 100, NORMAL);                  // random number generator
  int sumOne = 0;                                    // to hold sum of ids in first queue (for function)
  int sumTwo = 0;                                    // to hold sum of ids in second queue (for function)
  int queueOne = 0;                                  // to hold sum of ids in first queue
  int queueTwo = 0;                                  // to hold sum of ids in second queue
  Post* queueOneHead = nullptr;                      // to hold head of first queue
  Post* queueTwoHead = nullptr;                      // to hold head of second queue

  // get the memory address of current head and sum ids
  queueOneHead = testSqueue.m_heap; 
  queueOne = postOrderSum(testSqueue.m_heap, sumOne); 

  // Set the priority function to priorityFn1
  testSqueue.setPriorityFn(priorityFn1, MAXHEAP);

  // get memory address of second head and sum new tree's ids
  queueTwoHead = testSqueue.m_heap;
  queueTwo = postOrderSum(testSqueue.m_heap, sumTwo); 

  // Checks if priority function is correct and if the nodes are the same (0) and
  // the heads are the same because there arent any nodes
  if (testSqueue.getPriorityFn() == priorityFn1 && queueOne == queueTwo
                      && queueOneHead == queueTwoHead)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testMergeWithQueueNormalCase()
// Returns a bool value indicating if test passed
bool Tester::testMergeWithQueueNormalCase()
{
  bool testPass = false;                               // result of the test
  SQueue testSqueue(priorityFn1, MAXHEAP, LEFTIST);     // test object
  SQueue testSqueueTwo(priorityFn1, MAXHEAP, LEFTIST); // second test object
  Random randomInt(1, 100, NORMAL);                    // random number generator
  
  // Loop to insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post postOne(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(postOne);
  }

  // Loop to insert 300 posts into the second queue
  for (int i = 0; i < 300; i++)
  {
    Post postTwo(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueueTwo.insertPost(postTwo);
  }

  // Merge the two queues
  testSqueue.mergeWithQueue(testSqueueTwo);

  // Check if the heap is valid and the size is correct, test passes
  if (postOrderHelper(testSqueue.m_heap, 
                      testSqueue.m_priorFunc(*testSqueue.m_heap),
                      testSqueue.getPriorityFn(), testSqueue.getHeapType(),
                      testSqueue.getStructure()) && testSqueue.m_size == 600)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testMergeWithQueueEdgeCase()
// Returns a bool value indicating if test passed 
bool Tester::testMergeWithQueueEdgeCase()
{
  bool testPass = false;                               // result of the test
  SQueue testSqueue(priorityFn1, MAXHEAP, LEFTIST);    // test object
  SQueue testSqueueTwo(priorityFn1, MAXHEAP, LEFTIST); // second test object
  Random randomInt(1, 100, NORMAL);                    // random number generator
  
  // Loop to insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post postOne(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueueTwo.insertPost(postOne);
  }

  // Merge the empty queue with the non-empty queue
  testSqueue.mergeWithQueue(testSqueueTwo);

  // Check if the heap is valid and the size is correct, test passes
  if (postOrderHelper(testSqueue.m_heap, 
                      testSqueue.m_priorFunc(*testSqueue.m_heap),
                      testSqueue.getPriorityFn(), testSqueue.getHeapType(),
                      testSqueue.getStructure()) && testSqueue.m_size == 300)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testMergeWithQueueErrorCase()
// Returns a bool value indicating if test passed
bool Tester::testMergeWithQueueErrorCase()
{
  bool testPass = false;                               // result of the test
  SQueue testSqueue(priorityFn1, MAXHEAP, LEFTIST);    // test object
  SQueue testSqueueTwo(priorityFn2, MINHEAP, LEFTIST); // second test object
  Random randomInt(1, 100, NORMAL);                    // random number generator
  
  // Loop to insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post postOne(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(postOne);
  }

  // Loop to insert 300 posts into the second queue
  for (int i = 0; i < 300; i++)
  {
    Post postTwo(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueueTwo.insertPost(postTwo);
  }

  // Attempt to merge the different queues
  try
  {
    testSqueue.mergeWithQueue(testSqueueTwo);
  }
  catch (domain_error& error)
  {
    // if this happens, test passes
    testPass = true;
  }
  return testPass;
}


// testClearNormalCase()
// Returns a bool value indicating if test passed
bool Tester::testClearNormalCase()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);   // test object
  Random randomInt(1, 100, NORMAL);                  // random number generator
  
  // Loop to insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post post1(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(post1);
  }

  // Clear the queue
  testSqueue.clear();

  // Check if the heap is empty and size is zero, test passes
  if (testSqueue.m_heap == nullptr && testSqueue.m_size == 0)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testClearEdgeCase()
// Returns a bool value indicating if test passed
bool Tester::testClearEdgeCase()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);   // test object

  // insert one post
  testSqueue.insertPost(Post(0, 0, 0, 0, 0));

  // Clear the queue with only one post
  testSqueue.clear();

  // Check if the heap is empty and size is zero, test passes
  if (testSqueue.m_heap == nullptr && testSqueue.m_size == 0)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testClearErrorCase()
// Returns a bool value indicating if test passed
bool Tester::testClearErrorCase()
{
  bool testPass = false;                             // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);   // test object

  // Attempt to clear the empty queue
  testSqueue.clear();

  // Check if the heap is empty and size is zero, test passes
  if (testSqueue.m_heap == nullptr && testSqueue.m_size == 0)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testCopyConstructorNormalCase()
// Returns a bool value indicating if test passed
bool Tester::testCopyConstructorNormalCase()
{
  bool testPass = false;                              // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);   // test object
  Random randomInt(1, 100, NORMAL);                   // random number generator

  for (int i = 0; i < 300; i++)
  {
    Post postOne(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(postOne);
  }

  SQueue testSqueueTwo(testSqueue);                  // copy constructor

  for (int i = 0; i < 300; i++)
  {
    Post post1 = testSqueue.getNextPost();
    Post post2 = testSqueueTwo.getNextPost();
    if (post1.getPostID() != post2.getPostID() ||
        post1.getNumLikes() != post2.getNumLikes() ||
        post1.getPostTime() != post2.getPostTime() ||
        post1.getConnectLevel() != post2.getConnectLevel() ||
        post1.getInterestLevel() != post2.getInterestLevel() ||
        post1.getNPL() != post2.getNPL() || testSqueue.m_size != testSqueueTwo.m_size)
    {
      testPass = false;
      return testPass;
    }
  }

  // if both heaps were sucessfully looped through and each node compared without
  // returning false, test passes
  testPass = true;
  return testPass;
}


// testCopyConstructorEdgeCase()
// Returns a bool value indicating if test passed
bool Tester::testCopyConstructorEdgeCase()
{
  bool testPass = false;                              // result of the test
  SQueue testSqueue(priorityFn2, MINHEAP, LEFTIST);   // test object
  SQueue testSqueueTwo(testSqueue);                   // copy constructor

  // Should have just made m_heap = to nullptr so if both equal nullptr and
  // size is 0, test passes
  if (testSqueueTwo.m_heap == nullptr && testSqueue.m_heap == nullptr &&
    testSqueueTwo.m_size == 0 && testSqueue.m_size == 0)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testDestructorNormalCase()
// Returns a bool value indicating if test passed
bool Tester::testDestructorNormalCase()
{
  bool testPass = false;                              // result of the test
  Random randomInt(1, 100, NORMAL);                   // random number generator

  // test object
  SQueue* testSqueue = new SQueue(priorityFn2, MINHEAP, LEFTIST);

  // Loop to insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post postOne(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue->insertPost(postOne);
  }

  // delete the queue
  delete testSqueue;
  testSqueue = nullptr;

  // If queue heap == nullptr and size = 0 then test passes
  if (!testSqueue)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testDestructorEdgeCase()
// Returns a bool value indicating if test passed
bool Tester::testDestructorEdgeCase()
{
  bool testPass = false;                              // result of the test
  SQueue* testSqueue = new SQueue(priorityFn2, MINHEAP, LEFTIST); // test object

  // insert one post
  testSqueue->insertPost(Post(0, 0, 0, 0, 0));

  // delete the queue
  delete testSqueue;
  testSqueue = nullptr;

  // If testSqueue doesnt exist, test passes
  if (!testSqueue)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testDestructorErrorCase()
// Returns a bool value indicating if test passed
bool Tester::testDestructorErrorCase()
{
  bool testPass = false;                              // result of the test
  SQueue* testSqueue = new SQueue(priorityFn2, MINHEAP, LEFTIST); // test object

  // delete the empty queue
  delete testSqueue;
  testSqueue = nullptr;

  // If testSqueue doesnt exist, test passes
  if (!testSqueue)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }  
  return testPass;
}


// testAssignmentOperatorNormalCase()
// Returns a bool value indicating if test passed
bool Tester::testAssignmentOperatorNormalCase()
{
  bool testPass = false;                               // result of the test
  SQueue testSqueue(priorityFn1, MAXHEAP, LEFTIST);    // test object
  SQueue testSqueueTwo(priorityFn2, MINHEAP, SKEW);    // second test object
  Random randomInt(1, 100, NORMAL);                    // random number generator

  // Loop to insert 300 posts into the queue
  for (int i = 0; i < 300; i++)
  {
    Post postOne(randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(), randomInt.getRandNum(),
              randomInt.getRandNum());
    testSqueue.insertPost(postOne);
  }

  // assignment operator
  testSqueueTwo = testSqueue;

  // remove each node and test if both nodes are equal, if any nodes are different
  // test fails
  for (int i = 0; i < 300; i++)
  {
    Post post1 = testSqueue.getNextPost();
    Post post2 = testSqueueTwo.getNextPost();
    if (post1.getPostID() != post2.getPostID() ||
        post1.getNumLikes() != post2.getNumLikes() ||
        post1.getPostTime() != post2.getPostTime() ||
        post1.getConnectLevel() != post2.getConnectLevel() ||
        post1.getInterestLevel() != post2.getInterestLevel() ||
        post1.getNPL() != post2.getNPL() || testSqueue.m_size != testSqueueTwo.m_size)
    {
      testPass = false;
      return testPass;
    }
  }

  // if both heaps were sucessfully looped through and each node compared without
  // returning false, test passes
  testPass = true;
  return testPass;
}


// testAssignmentOperatorEdgeCase()
// Returns a bool value indicating if test passed
bool Tester::testAssignmentOperatorEdgeCase()
{
  bool testPass = false;                               // result of the test
  SQueue testSqueue(priorityFn1, MAXHEAP, SKEW);       // test object
  SQueue testSqueueTwo(priorityFn2, MINHEAP, LEFTIST); // second test object

  // use assignment operator on two empty queues
  testSqueueTwo = testSqueue;

  // Should have just made testSqueueTwo into a MAXHEAP and SKEW tree
  // with priority function 1
  if (testSqueueTwo.getHeapType() == MAXHEAP && testSqueueTwo.getStructure() == SKEW &&
      testSqueueTwo.getPriorityFn() == priorityFn1 && testSqueueTwo.m_size == 0)
  { 
    testPass = true;
  }
  else
  {
    testPass = false;
  }
  return testPass;
}


/* Priority functions */
int priorityFn1(const Post & post) {
  //needs MAXHEAP
  //priority value is determined based on some criteria
  //priority value falls in the range [1-510]
  //the highest priority would be 500+10 = 510
  //the lowest priority would be 0+1 = 1
  //the larger value means the higher priority
  int priority = post.getNumLikes() + post.getInterestLevel();
  int minValue = 1;
  int maxValue = 510;
  if (priority >= minValue && priority <= maxValue)
      return priority;
  else
      return 0; // this is an invalid order object
}


int priorityFn2(const Post & post) {
  //needs MINHEAP
  //priority value is determined based on some criteria
  //priority value falls in the range [2-55]
  //the highest priority would be 1+1 = 2
  //the lowest priority would be 5+50 = 55
  //the smaller value means the higher priority
  int minValue = 2;
  int maxValue = 55;
  int priority = post.getPostTime() + post.getConnectLevel();
  if (priority >= minValue && priority <= maxValue)
      return priority;
  else
      return 0; // this is an invalid order object
}


// postOrderHelper()
// Returns a bool to indicate if heap is valid (satisfies heap property and NPL if leftist)
bool Tester::postOrderHelper(Post* root, int priority, prifn_t priorityFn, HEAPTYPE heapType, STRUCTURE struc)
{
  // Post order traversal of the tree
  if (root == nullptr)
  {
    return true;
  }

  // If either return false then somewhere the node is not valid
  if (!postOrderHelper(root->m_left, (*priorityFn)(*root), priorityFn, heapType, struc) || 
     !postOrderHelper(root->m_right, (*priorityFn)(*root), priorityFn, heapType, struc))
  { 
    return false;
  }  

  // Check if current node satisfies leftist property
  if (struc == LEFTIST)
  {
    // if both children are nullptr, npl should be 0
    if (root->m_left == nullptr && root->m_right == nullptr)
    {
      if (root->m_npl != 0)
      {
        return false;
      }
    }
    // if one child is nullptr, npl should be 0
    else if (root->m_left != nullptr && root->m_right == nullptr)
    {
      if (root->m_npl != 0)
      {
        return false;
      }
    }
    // if m_right is not nullptr but left is, not a leftist tree
    else if (root->m_left == nullptr && root->m_right != nullptr)
    {
      return false;  
    }
    // if both children are nullptr, check if leftist property holds
    else if (root->m_left != nullptr && root->m_right != nullptr)
    {
      // if the left child has a lower npl than right child, test fails
      if (root->m_left->m_npl < root->m_right->m_npl)
      {
        return false;
      }
      // if current npl isn't the minimul of children npl + 1, test fails
      if (root->m_npl != min(root->m_left->m_npl, root->m_right->m_npl) + 1)
      {
        return false;
      }
    }
  }

  // check if heap satisfies the heap property
  if (heapType == MINHEAP)
  {
    // Check if the current node's priority is less than the priority of parent
    if ((*priorityFn)(*root) < priority)
    {
      return false;
    }
  }
  else if (heapType == MAXHEAP)
  {
    // Check if the current node's priority is greater than the priority of parent
    if ((*priorityFn)(*root) > priority)
    {
      return false;
    }
  }
  return true;
}


// postOrderSum()
// returns the sum of the number of likes of the posts in the tree
int Tester::postOrderSum(Post* root, int & sum)
{
  // Post order traversal of the tree
  if (root == nullptr)
  {
    return sum;
  }

  // If either return false then somewhere the node is not valid
 postOrderSum(root->m_left, sum); 
 postOrderSum(root->m_right, sum);

  // Add the current node's value to the sum
  sum += root->m_likes;

  return sum;
}