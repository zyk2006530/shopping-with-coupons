#include<iostream>
#define N 100009
using namespace std;
int n,d,a[N],b[N],price[N];
struct COST
{
    int index1,index2,cost;
};
COST heap[4*N];                            //heap for searching the minimun cost

void sort1(int l,int r)
{
    if(l==r) return;
    int mid=(l+r)/2;
    sort1(l,mid);
    sort1(mid+1,r);
    int i=l,j=mid+1,index=l;
    int tmp[N];
    while(i<=mid && j<=r)
    {
        if(a[i]<a[j]) tmp[index++]=a[i++];
        else tmp[index++]=a[j++];
    }
    while(i<=mid) tmp[index++]=a[i++];
    while(j<=r) tmp[index++]=a[j++];
    for(int k=l;k<=r;k++) a[k]=tmp[k];
}
void sort2(int l,int r)
{
    if(l==r) return;
    int mid=(l+r)/2;
    sort2(l,mid);
    sort2(mid+1,r);
    int i=l,j=mid+1,index=l;
    int tmp[N];
    while(i<=mid && j<=r)
    {
        if(b[i]>b[j]) tmp[index++]=b[i++];
        else tmp[index++]=b[j++];
    }
    while(i<=mid) tmp[index++]=b[i++];
    while(j<=r) tmp[index++]=b[j++];
    for(int k=l;k<=r;k++) b[k]=tmp[k];
}
void pop()
{
    heap[1]={heap[1].index1,heap[1].index2+1,a[heap[1].index1]-b[heap[1].index2+1]};
    int i=1;
    while(i*2<=n)
    {
        int child=i*2;
        if(child+1<=n && heap[child+1].cost<heap[child].cost) child++;
        if(heap[i].cost>heap[child].cost) swap(heap[i],heap[child]);
        i*=2;
    }
}
int main()
{
    cin>>n>>d;
    for(int i=1;i<=n;i++) cin>>a[i];        //sort a asscending
    for(int i=1;i<=n;i++) cin>>b[i];        //sort b descending
    sort1(1,n); sort2(1,n);
    for(int i=1;i<=n;i++) 
    {
        price[i]=1;
        heap[i]={i,1,a[i]-b[1]};
    }
    int num=0;
    while(d-heap[1].cost>=0)
    {
        //cout<<a[heap[1].index1]<<" "<<b[heap[1].index2]<<" "<<heap[1].cost<<endl;
        num++;
        d-=heap[1].cost;
        pop();
    }
    cout<<num<<" "<<d;
    return 0;
}