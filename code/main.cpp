#include<iostream>
#include <chrono>                           //count the time
#include<fstream>
#define N 100009
using namespace std;
using namespace chrono;
int n,d,value[N],coupon[N];
int tmp[N];
struct COST
{
    int index1,index2,cost;
};
COST heap[4*N];                             //heap for searching the minimun cost

void sort1(int l,int r)                     //merge sort in ascending order.
{
    if(l==r) return;
    int mid=(l+r)/2;
    sort1(l,mid);
    sort1(mid+1,r);
    int i=l,j=mid+1,index=l;
    while(i<=mid && j<=r)
    {
        if(value[i]<value[j]) tmp[index++]=value[i++];
        else tmp[index++]=value[j++];
    }
    while(i<=mid) tmp[index++]=value[i++];
    while(j<=r) tmp[index++]=value[j++];
    for(int k=l;k<=r;k++) value[k]=tmp[k];
}
void sort2(int l,int r)                     //merge sort in descending order.
{
    if(l==r) return;
    int mid=(l+r)/2;
    sort2(l,mid);
    sort2(mid+1,r);
    int i=l,j=mid+1,index=l;
    while(i<=mid && j<=r)
    {
        if(coupon[i]>coupon[j]) tmp[index++]=coupon[i++];
        else tmp[index++]=coupon[j++];
    }
    while(i<=mid) tmp[index++]=coupon[i++];
    while(j<=r) tmp[index++]=coupon[j++];
    for(int k=l;k<=r;k++) coupon[k]=tmp[k];
}
void pop()                                  //pop the top of heap and insert the new cost into the heap
{
    heap[1]={heap[1].index1,heap[1].index2+1,value[heap[1].index1]-coupon[heap[1].index2+1]};
    int i=1;
    while(i*2<=n)
    {
        int child=i*2;
        if(child+1<=n && heap[child+1].cost<heap[child].cost) child++;
        if(heap[i].cost>heap[child].cost) swap(heap[i],heap[child]);
        i=child;
    }
}
int main()
{
    //auto start=high_resolution_clock::now();
    cin>>n>>d;                                              //input n and d
    for(int i=1;i<=n;i++) cin>>value[i];                    //input each item's value
    for(int i=1;i<=n;i++) cin>>coupon[i];                   //input each coupon's value
    sort1(1,n); sort2(1,n);                                 //sort a asscending and sort b descending
    coupon[n+1]=-d;                                         //control margin
    for(int i=1;i<=n;i++) heap[i]={i,1,value[i]-coupon[1]}; //initialize the heap
    int num=0;                                              //count the maximun number of items
    while(d>=heap[1].cost)
    {
        num++;
        d-=heap[1].cost;                                    //always choose the minimun cost
        pop();
    }
    cout<<num<<" "<<d;                                      //output the answer
    /*auto end = high_resolution_clock::now();
    auto duration_ms=duration_cast<milliseconds>(end-start); 
    cout<<"using"<<duration_ms.count()<<"ms"<<endl;*/
    return 0;
}