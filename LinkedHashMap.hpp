#ifndef FINAL_SRC_HPP
#define FINAL_SRC_HPP

#include <string>
#include <vector>
using namespace std;

class LinkedHashMap;
struct Node{
    Node* next=nullptr;
    Node* timePre=nullptr;
    Node* timeNext=nullptr;

    int key=0;
    string value;
};

struct Data{
    int key;
    string value;
};

vector<Data> traverseByTime(const LinkedHashMap& obj);
vector<Data> traverseByIndex(const LinkedHashMap& obj);

class LinkedHashMap{
public:
    int len;
    Node** array;
    Node* beg;
    Node* current;
    vector<Data> (*forEachMethod)(const LinkedHashMap&);

    LinkedHashMap(int _len_,bool forEachByTime){
        len=_len_;
        beg=new Node();
        current=beg;
        array=new Node*[len];
        for(int i=0;i<len;i++)
            array[i]=nullptr;
        if(forEachByTime)
            forEachMethod=traverseByTime;
        else
            forEachMethod=traverseByIndex;
    }

    ~LinkedHashMap(){
        Node* p = beg;
        while(p != nullptr){
            Node* temp = p;
            p = p->timeNext;
            delete temp;
        }
        delete[] array;
    }

    void insert(int key,string value){
        Node* newNode = new Node();
        newNode->key = key;
        newNode->value = value;
        
        newNode->next = array[key];
        array[key] = newNode;
        
        newNode->timePre = current;
        newNode->timeNext = nullptr;
        current->timeNext = newNode;
        current = newNode;
    }

    void remove(int key,string value){
        Node* p = array[key];
        Node* pre = nullptr;
        while(p != nullptr){
            if(p->value == value){
                if(pre == nullptr){
                    array[key] = p->next;
                }else{
                    pre->next = p->next;
                }
                
                if(p->timePre != nullptr){
                    p->timePre->timeNext = p->timeNext;
                }
                if(p->timeNext != nullptr){
                    p->timeNext->timePre = p->timePre;
                }else{
                    current = p->timePre;
                }
                
                delete p;
                return;
            }
            pre = p;
            p = p->next;
        }
    }

    vector<string> ask(int key)const{
        vector<string> res;
        Node* p = array[key];
        while(p != nullptr){
            res.push_back(p->value);
            p = p->next;
        }
        return res;
    }

    vector<Data> forEach()const{
        return forEachMethod(*this);
    }
};

vector<Data> traverseByTime(const LinkedHashMap& obj){
    vector<Data> res;
    Node* p = obj.beg->timeNext;
    while(p != nullptr){
        Data d;
        d.key = p->key;
        d.value = p->value;
        res.push_back(d);
        p = p->timeNext;
    }
    return res;
}

vector<Data> traverseByIndex(const LinkedHashMap& obj){
    vector<Data> res;
    for(int i=0; i<obj.len; i++){
        Node* p = obj.array[i];
        while(p != nullptr){
            Data d;
            d.key = p->key;
            d.value = p->value;
            res.push_back(d);
            p = p->next;
        }
    }
    return res;
}

#endif //FINAL_SRC_HPP
