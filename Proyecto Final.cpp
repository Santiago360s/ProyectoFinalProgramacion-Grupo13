#include <iostream>
#include <vector>
#include <string>
#include <cstdlib> // Necesario para limpiar pantalla con system()
#include <iomanip> // Para setprecision del precio

using namespace std;

// Funcion rapida para limpiar pantalla de forma compatible
void limpiarPantalla() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

int Number(int opciones){
	int number;
	if(cin>>number&&number<=opciones&&0<=number){
		return number;
	}else{
		cout << "----------------------------------------------------------------------" << endl;
		cout << "                Opcion invalida. Vuelva a intentarlo                  "<<endl;
		cout << "----------------------------------------------------------------------" << endl;
		cin.clear();
		char ch;
		while(cin.get(ch)&&ch!='\n'){
			//vacio
		}
		
		return Number(opciones);
	}
}

// Funcion auxiliar para mostrar el precio acumulado tras cada seleccion
void mostrarPrecioActual(float precio){
	cout << fixed << setprecision(2);
	cout << "----------------------------------------------------------------------" << endl;
	cout << "  >> Precio acumulado hasta el momento: $" << precio << endl;
	cout << "----------------------------------------------------------------------" << endl;
}

int carrito1(const vector <vector<int>>&carrito, const vector<float>&preciosCarrito, int numero, vector <string> Tipoprenda, vector<string> Estilo, vector<string>Color, vector<string>Talla, vector<string>Material, vector<string>Estampado, vector<string>Detallesadicionales){
	int indice=numero-1;
	int temporal;
	cout << "+--------------------------------------------------------------------+" << endl;
    cout << "¦                        CARRITO DE COMPRAS                          ¦" << endl;
    cout << "+--------------------------------------------------------------------+" << endl;
    cout << "  [Aqui apareceran tus prendas configuradas listas para ordenar]\n" << endl;
    temporal=carrito[indice][0]-1;
	cout << "Tipo de Prenda: " << Tipoprenda[temporal]<<endl;
	temporal=carrito[indice][1]-1;
	cout << "Estilo de Prenda: " << Estilo[temporal]<<endl;
	temporal=carrito[indice][2]-1;
	cout << "Color: " << Color[temporal]<<endl;
	temporal=carrito[indice][3]-1;
	cout << "Talla " << Talla[temporal]<<endl;
	temporal=carrito[indice][4]-1;
	cout << "Material: " << Material[temporal]<<endl;
	temporal=carrito[indice][5]-1;
	cout << "Estampado: " << Estampado[temporal]<<endl;
	cout<<" "<<endl;
	cout<<"Detalles adicionales"<<endl;
	if(carrito[indice][6]==1){
		temporal=carrito[indice][7]-1;
		cout<<"Bordado: "<<Detallesadicionales[temporal]<<endl;
		temporal=carrito[indice][8]-1;
		cout<<"Capucha: "<<Detallesadicionales[temporal]<<endl;
		temporal=carrito[indice][9]-1;
		cout<<"Bolsillos: "<<Detallesadicionales[temporal]<<endl;
		temporal=carrito[indice][10]-1;
		cout<<"Cremallera: "<<Detallesadicionales[temporal]<<endl;
		temporal=carrito[indice][11]-1;
		cout<<"Nombre personalizado: "<<Detallesadicionales[temporal]<<endl;
		temporal=carrito[indice][12]-1;
		cout<<"Dorsal: "<<Detallesadicionales[temporal]<<endl;
		temporal=carrito[indice][13]-1;
		cout<<"Empaque de regalo: "<<Detallesadicionales[temporal]<<endl;
	}

	cout << fixed << setprecision(2);
	cout<<" "<<endl;
	cout << "  >> PRECIO TOTAL DE ESTA PRENDA: $" << preciosCarrito[indice] << endl;

    cout << "  [0] Volver al menu" << endl;
    cout << "----------------------------------------------------------------------" << endl;
    cout << ">> Seleccione una opcion: ";
    cin>>numero;
    return 0;
}

int main(){

    int interfaz = 1;
    int numero;
    vector <vector<int>> carrito;
    vector <float> preciosCarrito; // Guarda el precio final de cada prenda del carrito

    vector <string> Tipoprenda={"Camiseta","Camisa","Polo","Hoodie","Buzo","Chaqueta","Abrigo","Jean","Pantalon","Sudadera","Short","Falda","Vestido","Chaleco","Rompevientos","Gorra","Gorro","Bufanda","Guantes","Tenis"};
    vector <string> Estilo={"Oversize","Casual","Deportivo","Elegante","Urbano","Vintage","Minimalista", "Formal", "Streetwear","Retro"};
    vector <string> Color={"Negro","Blanco","Gris","Azul","Rojo","Verde","Amarillo","Morado","Cafe","Rosado"};
    vector <string> Talla={"XS","S","M","L","XL","XXL","XXXL","Personalizada"};
    vector <string> Material={"Algodon","Poliester","Lino","Lana","Cuero","Denim","Seda","Nylon","Franela","Mezclilla"};
    vector <string> Estampado={"Sin estampado","Logo","Anime","Videojuegos","Banda de Rock","Geometrico","Flores","Grafiti","Camuflado","Diseño propio"};
    vector <string> Detallesadicionales={"Si", "No"};

    // ---------------------------------------------------------------------
    // PRECIOS: un valor por cada opcion de cada vector anterior (mismo orden)
    // Ajusta estos numeros a los precios reales de tu proyecto
    // ---------------------------------------------------------------------
    vector <float> PrecioTipoPrenda={30000,45000,40000,60000,55000,90000,120000,70000,65000,50000,35000,40000,80000,55000,95000,25000,28000,20000,15000,60000};
    vector <float> PrecioEstilo={5000,0,3000,8000,4000,6000,2000,10000,7000,5000};
    vector <float> PrecioColor={0,0,0,0,0,0,0,0,0,0}; // el color no incrementa el precio
    vector <float> PrecioTalla={0,0,0,2000,3000,4000,5000,10000}; // tallas grandes y personalizada cuestan mas
    vector <float> PrecioMaterial={0,-2000,5000,8000,20000,4000,15000,3000,2000,3000};
    vector <float> PrecioEstampado={0,5000,7000,7000,7000,4000,4000,6000,5000,15000};

    // Precio fijo por cada detalle adicional si se selecciona "Si" (opcion 1)
    const float PRECIO_BORDADO     = 8000;
    const float PRECIO_CAPUCHA     = 10000;
    const float PRECIO_BOLSILLOS   = 4000;
    const float PRECIO_CREMALLERA  = 6000;
    const float PRECIO_NOMBRE      = 5000;
    const float PRECIO_DORSAL      = 5000;
    const float PRECIO_REGALO      = 6000;

    vector <int> Temporal;
    int tipoPrenda;
    int opciones=0;
    int estilo;
    int color;
    int talla;
    int material;
    int estampado;
    int bordado;
    int capucha;
    int bolsillos;
    int cremallera;
    int nombre;
    int dorsal;
    int regalo;
    int detalles;
    int contador=0;
    float precio = 0; // precio acumulado de la prenda que se esta configurando

    while(interfaz != 0){

        if(interfaz == 1){
            opciones=3;
			limpiarPantalla();
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "¦                  TIENDA DE ROPA PERSONALIZADA                      ¦" << endl;
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "  [1] Ver catalogo e iniciar personalizacion" << endl;
            cout << "  [2] Ver carrito de compras" << endl;
            cout << "  [3] Ver terminos y condiciones" << endl;
            cout << "  [0] Salir" << endl;
            cout << "----------------------------------------------------------------------" << endl;
            cout << ">> Seleccione una opcion: ";
            numero=Number(opciones);
            
            if(numero == 0) interfaz = 1;
            if(numero == 1) interfaz = 2;
            else if(numero == 2) interfaz = 3;
            else if(numero == 3) interfaz = 4;
            else if(numero == 0) interfaz = 0;
        }

        if(interfaz == 2){
            precio = 0; // reiniciamos el precio cada vez que se empieza a configurar una prenda nueva

            limpiarPantalla();
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "¦                         MENU DE CATALOGO                           ¦" << endl;
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "\n--> SELECCIONE UNA PRENDA:\n" << endl;
            cout << "  1. Camiseta\t\t2. Camisa\t\t3. Polo\t\t\t4. Hoodie\n";
            cout << "  5. Buzo\t\t6. Chaqueta\t\t7. Abrigo\t\t8. Jean\n";
            cout << "  9. Pantalon\t\t10. Sudadera\t\t11. Short\t\t12. Falda\n";
            cout << "  13. Vestido\t\t14. Chaleco\t\t15. Rompevientos\t16. Gorra\n";
            cout << "  17. Gorro\t\t18. Bufanda\t\t19. Guantes\t\t20. Tenis\n";
            cout << "\n>> Ingrese numero de prenda: ";
            opciones=20;
			numero=Number(opciones);
			if(numero == 0) interfaz = 1;
            tipoPrenda=numero;
            Temporal.push_back(tipoPrenda);
            precio += PrecioTipoPrenda[tipoPrenda-1];
            mostrarPrecioActual(precio);
            cin.ignore(); cin.get();

            limpiarPantalla();
            cout << "--> SELECCIONE UN ESTILO:\n" << endl;
            cout << "  1. Oversize\t\t2. Casual\t\t3. Deportivo\t\t4. Elegante\n";
            cout << "  5. Urbano\t\t6. Vintage\t\t7. Minimalista\t\t8. Formal\n";
            cout << "  9. Streetwear\t\t10. Retro\n";
            cout << "\n>> Ingrese numero de estilo: ";
            opciones=10;
            numero=Number(opciones);
            if(numero == 0) interfaz = 1;
            estilo=numero;
            Temporal.push_back(estilo);
            precio += PrecioEstilo[estilo-1];
            mostrarPrecioActual(precio);
            cin.ignore(); cin.get();

            limpiarPantalla();
            cout << "--> SELECCIONE UN COLOR:\n" << endl;
            cout << "  1. Negro\t\t2. Blanco\t\t3. Gris\t\t\t4. Azul\n";
            cout << "  5. Rojo\t\t6. Verde\t\t7. Amarillo\t\t8. Morado\n";
            cout << "  9. Cafe\t\t10. Rosado\n";
            cout << "\n>> Ingrese numero de color: ";
            opciones=10;
            numero=Number(opciones);
            if(numero == 0) interfaz = 1;
            color=numero;
            Temporal.push_back(color);
            precio += PrecioColor[color-1];
            mostrarPrecioActual(precio);
            cin.ignore(); cin.get();

            limpiarPantalla();
            cout << "--> SELECCIONE UNA TALLA:\n" << endl;
            cout << "  1. XS\t\t2. S\t\t3. M\t\t4. L\n";
            cout << "  5. XL\t\t6. XXL\t\t7. XXXL\t\t8. Personalizada\n";
            cout << "\n>> Ingrese numero de talla: ";
            opciones=8;
            numero=Number(opciones);
            if(numero == 0) interfaz = 1;
            talla=numero;
            Temporal.push_back(talla);
            precio += PrecioTalla[talla-1];
            mostrarPrecioActual(precio);
            cin.ignore(); cin.get();

            limpiarPantalla();
            cout << "--> SELECCIONE EL MATERIAL:\n" << endl;
            cout << "  1. Algodon\t\t2. Poliester\t\t3. Lino\t\t\t4. Lana\n";
            cout << "  5. Cuero\t\t6. Denim\t\t7. Seda\t\t\t8. Nylon\n";
            cout << "  9. Franela\t\t10. Mezclilla\n";
            cout << "\n>> Ingrese numero de material: ";
            opciones=10;
            numero=Number(opciones);
            if(numero == 0) interfaz = 1;
            material=numero;
            Temporal.push_back(material);
            precio += PrecioMaterial[material-1];
            mostrarPrecioActual(precio);
            cin.ignore(); cin.get();

            limpiarPantalla();
            cout << "--> SELECCIONE UN ESTAMPADO:\n" << endl;
            cout << "  1. Sin estampado\t2. Logo\t\t\t3. Anime\t\t4. Videojuegos\n";
            cout << "  5. Bandas de rock\t6. Geometrico\t\t7. Flores\t\t8. Grafiti\n";
            cout << "  9. Camuflado\t\t10. Diseno propio\n";
            cout << "\n>> Ingrese numero de estampado: ";
            opciones=10;
            numero=Number(opciones);
            if(numero == 0) interfaz = 1;
            estampado=numero;
            Temporal.push_back(estampado);
            precio += PrecioEstampado[estampado-1];
            mostrarPrecioActual(precio);
            cin.ignore(); cin.get();
            
            limpiarPantalla();
            cout << "--> ¿DESEA DETALLES ADICIONALES?\n" << endl;
            cout << "  [1] Si  |  [2] No\n\n";
            opciones=2;
            numero=Number(opciones);
            if(numero == 0) interfaz = 1;
            detalles=numero;
            Temporal.push_back(detalles);

            if (numero==1){
            	cout << ">> Lleva Bordado? [1] Si [2] No: ";
				numero=Number(opciones);
				if(numero == 0) interfaz = 1;
				bordado=numero;
				Temporal.push_back(bordado);
				if(bordado==1){ precio += PRECIO_BORDADO; mostrarPrecioActual(precio); }

				cout << ">> Agregar Capucha? [1] Si [2] No: ";
				numero=Number(opciones);
				if(numero == 0) interfaz = 1;
				capucha=numero;
				Temporal.push_back(capucha);
				if(capucha==1){ precio += PRECIO_CAPUCHA; mostrarPrecioActual(precio); }

				cout << ">> Bolsillos Extra? [1] Si [2] No: ";
				numero=Number(opciones);
				if(numero == 0) interfaz = 1;
				bolsillos=numero;
				Temporal.push_back(bolsillos);
				if(bolsillos==1){ precio += PRECIO_BOLSILLOS; mostrarPrecioActual(precio); }

				cout << ">> Lleva Cremallera? [1] Si [2] No: ";
				numero=Number(opciones);
				if(numero == 0) interfaz = 1;
				cremallera=numero;
				Temporal.push_back(cremallera);
				if(cremallera==1){ precio += PRECIO_CREMALLERA; mostrarPrecioActual(precio); }

				cout << ">> Personalizar Nombre? [1] Si [2] No: ";
				numero=Number(opciones);
				if(numero == 0) interfaz = 1;
				nombre=numero;
				Temporal.push_back(nombre);
				if(nombre==1){ precio += PRECIO_NOMBRE; mostrarPrecioActual(precio); }

				cout << ">> Agregar Numero/Dorsal? [1] Si [2] No: ";
				numero=Number(opciones);
				if(numero == 0) interfaz = 1;
				dorsal=numero;
				Temporal.push_back(dorsal);
				if(dorsal==1){ precio += PRECIO_DORSAL; mostrarPrecioActual(precio); }

				cout << ">> Empaque de Regalo? [1] Si [2] No: ";
				numero=Number(opciones);
				if(numero == 0) interfaz = 1;
				regalo=numero;
				Temporal.push_back(regalo);
				if(regalo==1){ precio += PRECIO_REGALO; mostrarPrecioActual(precio); }
			}

            limpiarPantalla();
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "¦                         RESUMEN DE DISEÑO                          ¦" << endl;
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "  Prenda configurada con exito!\n" << endl;
            cout << fixed << setprecision(2);
            cout << "  PRECIO TOTAL: $" << precio << "\n" << endl;
            cout << "  [1] Confirmar y Agregar al Carrito" << endl;
            cout << "  [0] Cancelar y Volver al Menu Principal" << endl;
            cout << "----------------------------------------------------------------------" << endl;
            cout << ">> Elija una opcion: ";
            opciones=1;
            numero=Number(opciones);

            if(numero == 0) {
            	Temporal.clear();
                interfaz = 1;
            } else {
            	opciones=1000000;
                carrito.push_back(Temporal);
                preciosCarrito.push_back(precio); // guardamos el precio final de esta prenda
				cout << "\n>> Producto guardado en el carrito con exito! Presione cualquier numero para continuar...";
                numero=Number(opciones);
                Temporal.clear();
                interfaz = 1;
            }
            
        }

        if(interfaz == 3){
            limpiarPantalla();
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "¦                        CARRITO DE COMPRAS                          ¦" << endl;
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "  [Aqui apareceran tus prendas configuradas listas para ordenar]\n" << endl;

            // Mostramos el total acumulado de todo el carrito
            {
                float totalCarrito = 0;
                for(size_t i=0; i<preciosCarrito.size(); i++) totalCarrito += preciosCarrito[i];
                cout << fixed << setprecision(2);
                cout << "  TOTAL DEL CARRITO: $" << totalCarrito << "\n" << endl;
            }

            cout << "  [1] Proceder al pago seguro" << endl;
            cout << "  [2] Ver carrito de compras" << endl;
            cout << "  [3] Vaciar todo el carrito" << endl;
            cout << "  [4] Seguir viendo el catalogo" << endl;
            cout << "  [0] Volver al menu" << endl;
            cout << "----------------------------------------------------------------------" << endl;
            cout << ">> Seleccione una opcion: ";
            opciones=4;
            numero=Number(opciones);

            if(numero == 0) interfaz = 1;
            if(numero == 3){
            	carrito.clear();
            	preciosCarrito.clear();
				limpiarPantalla();
				cout << "+--------------------------------------------------------------------+" << endl;
				cout << "¦                        CARRITO DE COMPRAS                          ¦" << endl;
				cout << "+--------------------------------------------------------------------+" << endl;
				cout << "  [El carrito de compras esta vacio]\n" << endl;
				cout << "  " << endl;
				cout << "  " << endl;
				cout << "  " << endl;
				cout << "  [0] Volver al menu" << endl;
				cout << "----------------------------------------------------------------------" << endl;
				cout << ">> Seleccione una opcion: ";
				opciones=0;
				numero=Number(opciones);
				if(numero == 0) interfaz = 3;
			}
            if(numero == 4) interfaz = 2;
            if(numero == 1){
            	if (carrito.empty()){
            		cout << "+--------------------------------------------------------------------+" << endl;
            		cout << "¦                        CARRITO DE COMPRAS                          ¦" << endl;
            		cout << "+--------------------------------------------------------------------+" << endl;
            		cout << "  [No se puede continuar con el pago]\n" << endl;
					cout << "  [El carrito de compras esta vacio]\n" << endl;
            		cout << "" << endl;
            		cout << "" << endl;
            		cout << "" << endl;
            		cout << "  [0] Volver al menu" << endl;
            		cout << "----------------------------------------------------------------------" << endl;
            		cout << "";
            		opciones=0;
            		numero=Number(opciones);
            		if(numero == 0) interfaz = 3;
				}
            	cout << "+--------------------------------------------------------------------+" << endl;
            	cout << "¦                        CARRITO DE COMPRAS                          ¦" << endl;
            	cout << "+--------------------------------------------------------------------+" << endl;
            	cout << "  [Pronto sera redirigido a PagSeguro para continuar con su pago]\n" << endl;
				cout << "" << endl;
            	cout << "" << endl;
            	cout << "" << endl;
            	cout << "" << endl;
            	cout << "  [0] Volver al menu" << endl;
            	cout << "----------------------------------------------------------------------" << endl;
            	cout << "";
            	opciones=0;
            	numero=Number(opciones);
            	if(numero == 0) interfaz = 3;
			}
            if(numero == 2){
            	if (carrito.empty()){
            		limpiarPantalla();
					cout << "+--------------------------------------------------------------------+" << endl;
					cout << "¦                        CARRITO DE COMPRAS                          ¦" << endl;
					cout << "+--------------------------------------------------------------------+" << endl;
					cout << "  [El carrito de compras esta vacio]\n" << endl;
					cout << "  " << endl;
					cout << "  " << endl;
					cout << "  " << endl;
					cout << "  [0] Volver al menu" << endl;
					cout << "----------------------------------------------------------------------" << endl;
					cout << ">> Seleccione una opcion: ";
					opciones=0;
					numero=Number(opciones);
					if(numero == 0) interfaz = 3;
				}else{
					limpiarPantalla();
					cout << "+--------------------------------------------------------------------+" << endl;
					cout << "¦                        CARRITO DE COMPRAS                          ¦" << endl;
					cout << "+--------------------------------------------------------------------+" << endl;
					cout << "  [Seleccione una de sus compras para saber mas informacion]\n" << endl;
					contador=0;
					for(int j=0; j<carrito.size(); j++){
						cout << "  ["<<j+1<<"] Compra numero "<<j+1 << endl;
						contador++;
					}
					cout << "  [0] Volver al menu" << endl;
					cout << "----------------------------------------------------------------------" << endl;
					cout << ">> Seleccione una opcion: ";
					opciones=contador;
					numero=Number(opciones);
					limpiarPantalla();
					if (numero==0){
						interfaz=3;
					}else{
						carrito1(carrito, preciosCarrito, numero, Tipoprenda, Estilo, Color, Talla, Material, Estampado, Detallesadicionales);
					numero=Number(opciones);
					}
				}
			}
        }

        if(interfaz == 4){
            limpiarPantalla();
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "¦                       TERMINOS Y CONDICIONES                       ¦" << endl;
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "  1. Todas las prendas se fabrican bajo pedido personalizado.\n";
            cout << "  2. No se aplican cambios ni devoluciones por error de talla.\n";
            cout << "  3. El tiempo estimado de entrega es de 5 a 8 dias habiles.\n";
            cout << "  4. Los pagos procesados son completamente cifrados y seguros.\n";
            cout << "  5. La garantia del estampado cubre un maximo de 6 meses.\n";
            cout << "  6. Despues de confirmar el pago no se admiten modificaciones de diseno.\n" << endl;
            cout << "  [0] Volver al menu principal" << endl;
            cout << "----------------------------------------------------------------------" << endl;
            cout << ">> Seleccione una opcion: ";
            opciones=0;
            numero=Number(opciones);

            if(numero == 0) interfaz = 1;
        }
    }

    return 0;
}
