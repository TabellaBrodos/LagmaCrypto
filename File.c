#include<stdio.h>



int main(){
	File *f=fopen("dati.bin","wb");
	if(f==NULL){
		printf("errore apertura");
		return 0;
	}
}