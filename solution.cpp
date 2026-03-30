//
// Created by wzj on 2021/12/3.
// Modified by Yifei Ma on 2023/10/25.
//

#ifndef FINAL_SRC_HPP
#define FINAL_SRC_HPP

#include <string>
#include <vector>

// If the two following commands bother you, you may comment them and write
// std::vector and std::string instead.
using std::string;
using std::vector;

struct LinkedHashMap;
struct Node {
  Node* next = nullptr;
  Node* timePre = nullptr;
  Node* timeNext = nullptr;
  int key = 0;
  string value;
};

struct Data {
  int key;
  string value;
};

vector<Data> traverseByTime(const LinkedHashMap& obj);
vector<Data> traverseByIndex(const LinkedHashMap& obj);

struct LinkedHashMap {
  // You can modify beg, cur and related parts in the constructor as you wish.
  // 你可以根据自己写链表的习惯修改或删除头尾节点并修改构造函数。

  int len;
  Node** array;
  Node* beg;
  Node* cur;
  // TODO: define a function pointer named "forEachMethod"
  // to be pointed to one of the functions "traverseByTime" or "traverseByDict".
  // 定义一个名为 forEachMethod 的函数指针，用于指向 travelByTime 或
  // travelByDict 函数。
  vector<Data> (*forEachMethod)(const LinkedHashMap& obj);
  void init(int len_, bool forEachByTime) {
    len = len_;
    beg = new Node();
    cur = beg;
    array = new Node*[len];
    for (int i = 0; i < len; i++) {
      array[i] = nullptr;
    }
    if (forEachByTime)
      forEachMethod = traverseByTime;
    else
      forEachMethod = traverseByIndex;
  }

  void clearMemory() 
  {
    Node* current = beg;
    while (current != nullptr) {
        Node* next = current->timeNext;  
        delete current;
        current = next;
    }
    delete[] array;
}

  void insert(int key, string value) {
    // TODO
    Node *temp = new Node ;
    temp -> value = value;
    temp -> key = key;
    temp -> next = array[key];
    temp -> timePre = cur;
    temp -> timeNext = nullptr;
    array[key] = temp;
    cur -> timeNext = temp;
    cur = temp;
  }

  void remove(int key, string value) {
    Node *p = array[key];
    if (!p) return;  
    while (p && p->value == value) 
    {
        array[key] = p->next;
        if (p->timePre) p->timePre->timeNext = p->timeNext;
        if (p->timeNext) p->timeNext->timePre = p->timePre;
        if (p == cur) cur = p->timePre;  
        Node* toDelete = p;
        p = p->next;
        delete toDelete;
    }
    while (p && p->next) 
    {
        if (p->next->value == value) 
        {
            Node *temp = p->next;
            p->next = temp->next;
            if (temp->timePre) temp->timePre->timeNext = temp->timeNext;
            if (temp->timeNext) temp->timeNext->timePre = temp->timePre;
            if (temp == cur) cur = temp->timePre;
            delete temp;
        } 
        else 
        {
            p = p->next;
        }
    }
}

  vector<string> ask(int key) const {
    vector<string> node_val;
    Node *temp = array[key];
    while (temp != nullptr) 
    {
        node_val.push_back(temp->value);
        temp = temp->next;
    }
    return node_val;
}

  vector<Data> forEach() const { return forEachMethod(*this); }
};

vector<Data> traverseByTime(const LinkedHashMap& obj) {
  // TODO
  vector<Data> temp_node;
  Node *temp = obj.beg ->timeNext;
  while (temp != nullptr)
  {
    Data node;
    node . key = temp ->key;
    node . value = temp ->value;
    temp_node . push_back(node);
    temp = temp -> timeNext;
  }
  return temp_node;
}

vector<Data> traverseByIndex(const LinkedHashMap& obj) {
  // TODO
  vector<Data> temp_node;
  for (int i = 0; i < obj.len; i++)
  {
    if (obj.array[i] != nullptr)
    {
      Node *temp = obj.array[i];
      while (temp != nullptr)
      {
        Data node;
        node.key = temp ->key;
        node.value = temp->value;
        temp_node . push_back(node);
        temp = temp ->next;
      }
    }
  }
  return temp_node;
}

#endif  // FINAL_SRC_HPP
