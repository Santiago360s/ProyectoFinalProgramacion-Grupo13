#include <iostream>
#include <sstream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;




int main (){
	string dia="lunes";
	int interfaz=1;
	int numero;
	while(interfaz!=0){
		if (interfaz==1){
			cout<<"******************************(nombre de tienda)******************************"<<endl;;
			cout<<" "<<endl;
			cout<<" "<<endl;
			cout<<" "<<endl;
			cout<<"                                (1.Ver catalogo)                                 "<<endl;
			cout<<" "<<endl;
			cout<<"                           (2.Ver carrito de compras)                             "<<endl;
			cout<<" "<<endl;
			cout<<"                         (3.Ver terminos y condiciones)                           "<<endl;
			cout<<"******************************************************************************"<<endl;;
			cin>>numero;
			interfaz=numero+1;
		}
		if (interfaz==2){
			cout<<"******************************(nombre de tienda)******************************"<<endl;;
			cout<<" "<<endl;
			cout<<"0. Volver"<<endl;
			
			
			
			
			
			
			cout<<" "<<endl;
			cin>>numero;
			interfaz=numero+1;
			cout<<"******************************************************************************"<<endl;;
		}
		if (interfaz==3){
			cout<<"******************************(nombre de tienda)******************************"<<endl;;
			
			
			
			
			cout<<"******************************************************************************"<<endl;;
		}
	}
}




