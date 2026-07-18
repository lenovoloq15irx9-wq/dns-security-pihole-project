#include<iostream>
#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

void check_sorted(int arr[]  , int n){
    for(int i=0 ; i< n -1 ; i++){
        if(arr[i] >arr[i+1] ) {
            cout<<"array not sorted \n"  ;
            break;
        }
        if(i==n - 2 && arr[i]  < arr[i+1]  ){
            cout<< "sorted array \n" ;
        }
        
    }
    

}

int second_largest(int arr[] , int n) {
    int max , smax;
    if(arr[0]>arr[1]){
        max =arr[0] ;
        smax = arr[1];
    }
    if(arr[0]<arr[1]){
        max =arr[1] ;
        smax = arr[0];
    }

    for(int i =2 ; i< n ;i ++){
       if( arr[i]>max ) {
            smax = max  ;
            max =arr[i] ;
            
        }

        else if(arr[i] < max && arr[i]>smax ) {
            smax = arr[i] ;
        }

    }
    return smax ;
    
}


void print_array(int arr[] ,int n ){
    for(int i=0 ; i< n ;i++){
        cout<<arr[i] << " " ;
    }
}



void left(int arr[]  , int n){
    int x = arr[0] ;
    for(int i = 0 ; i< n -1 ; i++){
        arr[i] =arr[i+1];

    }
    arr[n-1] =x;
    
    print_array(arr ,n);
}

int main(){
    int array[] ={12,3,41,2152,51,32,5,236,2} ;
    int n = sizeof(array) /sizeof(int) ;

    int max = *max_element(array, array+n-1) ;
    cout<< max<< " \n" ;

    check_sorted(array,n) ;
    //sort(array,array+n) ;

    //check_sorted(array,n) ;
    int two_max = second_largest( array , n) ;
    cout<< two_max<<"\n";
    print_array(array,n);
    cout<<"\n" ;
    left(array,n);
}

