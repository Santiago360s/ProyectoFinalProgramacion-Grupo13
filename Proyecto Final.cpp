#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>   // Necesario para limpiar pantalla con system()
#include <iomanip>   // Para formatear precios (setprecision)
#include <fstream>   // Para guardar los pedidos en un archivo .txt
#include <ctime>     // Para la fecha y hora del pedido
#include <limits>    // Para limpiar el buffer antes de usar getline

using namespace std;

// ---------------------------------------------------------------------
// Funcion rapida para limpiar pantalla de forma compatible
// ---------------------------------------------------------------------
void limpiarPantalla() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// ---------------------------------------------------------------------
// Lee un numero entero validado entre 0 y "opciones" (inclusive)
// ---------------------------------------------------------------------
int Number(int opciones){
    int number;
    if(cin>>number && number<=opciones && 0<=number){
        return number;
    }else{
        cout << "----------------------------------------------------------------------" << endl;
        cout << "                Opcion invalida. Vuelva a intentarlo                  "<<endl;
        cout << "----------------------------------------------------------------------" << endl;
        cin.clear();
        char ch;
        while(cin.get(ch) && ch!='\n'){
            //vacio
        }
        return Number(opciones);
    }
}

// =======================================================================
//  TABLAS DE PRECIOS (en pesos, ajusta los valores a tu gusto)
// =======================================================================
// Precio base segun el tipo de prenda (indice 0..19)
vector<double> PrecioBasePrenda = {
    25000, 35000, 30000, 60000, 55000, 90000, 120000, 70000, 65000, 58000,
    35000, 45000, 80000, 50000, 75000, 20000, 18000, 22000, 20000, 150000
};

// Stock inicial disponible por tipo de prenda (mismo orden que Tipoprenda)
vector<int> StockInicialPrenda = {
    10, 8, 9, 6, 7, 4, 3, 8, 8, 6, 9, 5, 4, 6, 3, 12, 10, 8, 7, 2
};

// Factor multiplicador segun el material (la tela) (indice 0..9)
vector<double> FactorMaterial = {
    1.00, 0.90, 1.20, 1.50, 2.50, 1.30, 2.00, 1.10, 1.15, 1.25
};

// Recargo por talla (solo la talla "Personalizada", indice 7, tiene costo extra)
vector<double> RecargoTalla = {
    0, 0, 0, 0, 0, 0, 0, 10000
};

// Costo adicional segun el estampado (indice 0..9)
vector<double> PrecioEstampado = {
    0, 5000, 15000, 15000, 12000, 8000, 8000, 18000, 10000, 25000
};

// Costo fijo de cada detalle adicional si la respuesta es "Si"
const double PRECIO_BORDADO   = 15000;
const double PRECIO_CAPUCHA   = 20000;
const double PRECIO_BOLSILLOS = 8000;
const double PRECIO_CREMALLERA= 10000;
const double PRECIO_NOMBRE    = 12000;
const double PRECIO_DORSAL    = 10000;
const double PRECIO_REGALO    = 8000;

// ---------------------------------------------------------------------
// Calcula el precio total de una prenda ya configurada.
// El vector "prenda" tiene el mismo formato que se guarda en el carrito:
// [0]=tipoPrenda [1]=estilo [2]=color [3]=talla [4]=material [5]=estampado
// [6]=detalles(1=Si,2=No) [7..13]=bordado,capucha,bolsillos,cremallera,
//                                  nombre,dorsal,regalo (solo si [6]==1)
// ---------------------------------------------------------------------
double calcularPrecio(const vector<int>& prenda){
    int tipoPrenda = prenda[0]-1;
    int talla      = prenda[3]-1;
    int material   = prenda[4]-1;
    int estampado  = prenda[5]-1;

    double precio = (PrecioBasePrenda[tipoPrenda] + PrecioEstampado[estampado] + RecargoTalla[talla])
                    * FactorMaterial[material];

    if(prenda[6]==1){
        if(prenda[7]==1)  precio += PRECIO_BORDADO;
        if(prenda[8]==1)  precio += PRECIO_CAPUCHA;
        if(prenda[9]==1)  precio += PRECIO_BOLSILLOS;
        if(prenda[10]==1) precio += PRECIO_CREMALLERA;
        if(prenda[11]==1) precio += PRECIO_NOMBRE;
        if(prenda[12]==1) precio += PRECIO_DORSAL;
        if(prenda[13]==1) precio += PRECIO_REGALO;
    }
    return precio;
}

// =======================================================================
//  DESCUENTOS E IMPUESTOS
// =======================================================================
const double IVA = 0.19; // 19% sobre el valor con descuento ya aplicado

// Descuento segun el valor total de la compra (subtotal del carrito)
double calcularDescuento(double subtotal){
    if(subtotal >= 600000) return 0.15; // 15% de descuento
    if(subtotal >= 300000) return 0.10; // 10% de descuento
    if(subtotal >= 150000) return 0.05; // 5% de descuento
    return 0.0;                          // sin descuento
}

// =======================================================================
//  GUARDADO DE PEDIDOS EN ARCHIVO .TXT
// =======================================================================
const string ARCHIVO_PEDIDOS = "pedidos_tienda.txt";

// Cuenta cuantos pedidos ya existen en el archivo, para numerar el siguiente
int contarPedidosExistentes(const string& archivo){
    ifstream in(archivo);
    int contador = 0;
    string linea;
    while(getline(in, linea)){
        if(linea.rfind("PEDIDO #", 0) == 0) contador++;
    }
    return contador;
}

// Agrega un pedido completo (cliente, direccion, items y totales) al archivo
void guardarPedidoTxt(int numeroPedido, const string& cliente, const string& direccion,
                       const vector<vector<int>>& carrito, const vector<double>& precios,
                       const vector<string>& nombres, const vector<string>& dorsales,
                       const vector<string>& Tipoprenda, const vector<string>& Color,
                       const vector<string>& Talla, const vector<string>& Material,
                       double subtotal, double descuentoPct, double montoDescuento,
                       double iva, double total){
    ofstream out(ARCHIVO_PEDIDOS, ios::app);
    if(!out) return;

    time_t ahora = time(nullptr);
    string fecha = ctime(&ahora); // ctime ya incluye salto de linea al final

    out << fixed << setprecision(0);
    out << "==========================================================\n";
    out << "PEDIDO #" << numeroPedido << "\n";
    out << "Fecha: " << fecha;
    out << "Cliente: " << cliente << "\n";
    out << "Direccion de envio: " << direccion << "\n";
    out << "----------------------------------------------------------\n";
    for(size_t i=0; i<carrito.size(); i++){
        out << "  " << (i+1) << ". " << Tipoprenda[carrito[i][0]-1]
            << " | Color: " << Color[carrito[i][2]-1]
            << " | Talla: " << Talla[carrito[i][3]-1]
            << " | Material: " << Material[carrito[i][4]-1];
        if(!nombres[i].empty())  out << " | Nombre bordado: " << nombres[i];
        if(!dorsales[i].empty()) out << " | Dorsal: " << dorsales[i];
        out << " | Precio: $" << precios[i] << "\n";
    }
    out << "----------------------------------------------------------\n";
    out << "Subtotal:                $" << subtotal << "\n";
    out << "Descuento (" << (int)(descuentoPct*100) << "%):            -$" << montoDescuento << "\n";
    out << "IVA (19%):               +$" << iva << "\n";
    out << "TOTAL PAGADO:            $" << total << "\n";
    out << "==========================================================\n\n";
    out.close();
}

// ---------------------------------------------------------------------
// Muestra el detalle de una prenda del carrito (incluyendo su precio)
// ---------------------------------------------------------------------
void mostrarDetalleCarrito(const vector<vector<int>>& carrito, int numero,
                            const vector<string>& Tipoprenda, const vector<string>& Estilo,
                            const vector<string>& Color, const vector<string>& Talla,
                            const vector<string>& Material, const vector<string>& Estampado,
                            const vector<string>& Detallesadicionales,
                            const vector<string>& nombresCarrito, const vector<string>& dorsalesCarrito){
    int indice = numero-1;
    int temporal;

    limpiarPantalla();
    cout << "+--------------------------------------------------------------------+" << endl;
    cout << "|                        CARRITO DE COMPRAS                          |" << endl;
    cout << "+--------------------------------------------------------------------+" << endl;
    cout << "  Compra numero " << numero << "\n" << endl;

    temporal=carrito[indice][0]-1;
    cout << "Tipo de Prenda: " << Tipoprenda[temporal]<<endl;
    temporal=carrito[indice][1]-1;
    cout << "Estilo de Prenda: " << Estilo[temporal]<<endl;
    temporal=carrito[indice][2]-1;
    cout << "Color: " << Color[temporal]<<endl;
    temporal=carrito[indice][3]-1;
    cout << "Talla: " << Talla[temporal]<<endl;
    temporal=carrito[indice][4]-1;
    cout << "Material: " << Material[temporal]<<endl;
    temporal=carrito[indice][5]-1;
    cout << "Estampado: " << Estampado[temporal]<<endl;
    cout<<" "<<endl;
    cout<<"Detalles adicionales:"<<endl;
    if(carrito[indice][6]==1){
        temporal=carrito[indice][7]-1;
        cout<<"  Bordado: "<<Detallesadicionales[temporal]<<endl;
        temporal=carrito[indice][8]-1;
        cout<<"  Capucha: "<<Detallesadicionales[temporal]<<endl;
        temporal=carrito[indice][9]-1;
        cout<<"  Bolsillos: "<<Detallesadicionales[temporal]<<endl;
        temporal=carrito[indice][10]-1;
        cout<<"  Cremallera: "<<Detallesadicionales[temporal]<<endl;
        temporal=carrito[indice][11]-1;
        cout<<"  Nombre personalizado: "<<Detallesadicionales[temporal];
        if(carrito[indice][11]==1 && !nombresCarrito[indice].empty())
            cout<<" (\""<<nombresCarrito[indice]<<"\")";
        cout<<endl;
        temporal=carrito[indice][12]-1;
        cout<<"  Dorsal: "<<Detallesadicionales[temporal];
        if(carrito[indice][12]==1 && !dorsalesCarrito[indice].empty())
            cout<<" (\""<<dorsalesCarrito[indice]<<"\")";
        cout<<endl;
        temporal=carrito[indice][13]-1;
        cout<<"  Empaque de regalo: "<<Detallesadicionales[temporal]<<endl;
    }else{
        cout<<"  Ninguno"<<endl;
    }

    cout << fixed << setprecision(0);
    cout << "\n  PRECIO: $" << calcularPrecio(carrito[indice]) << endl;
    cout << "\n  [0] Volver al carrito" << endl;
    cout << "----------------------------------------------------------------------" << endl;
    cout << ">> Seleccione una opcion: ";
    Number(0);
}

// ---------------------------------------------------------------------
// Flujo completo de personalizacion de una prenda.
// Devuelve true si el usuario completo la configuracion y confirmo,
// false si cancelo en cualquier punto (para volver directo al menu).
// El resultado se guarda en "prenda" y el precio en "precio".
// ---------------------------------------------------------------------
bool configurarPrenda(vector<int>& prenda, double& precio, string& nombreTexto, string& dorsalTexto,
                       const vector<int>& Stock, const vector<string>& Tipoprenda){
    int numero, opciones;
    prenda.clear();
    nombreTexto.clear();
    dorsalTexto.clear();

    // ---- Tipo de prenda (con validacion de stock) ----
    int tipoPrendaElegida;
    while(true){
        limpiarPantalla();
        cout << "+--------------------------------------------------------------------+" << endl;
        cout << "|                         MENU DE CATALOGO                           |" << endl;
        cout << "+--------------------------------------------------------------------+" << endl;
        cout << "\n--> SELECCIONE UNA PRENDA (0 para volver al menu):\n" << endl;
        cout << "  1. Camiseta\t\t2. Camisa\t\t3. Polo\t\t\t4. Hoodie\n";
        cout << "  5. Buzo\t\t6. Chaqueta\t\t7. Abrigo\t\t8. Jean\n";
        cout << "  9. Pantalon\t\t10. Sudadera\t\t11. Short\t\t12. Falda\n";
        cout << "  13. Vestido\t\t14. Chaleco\t\t15. Rompevientos\t16. Gorra\n";
        cout << "  17. Gorro\t\t18. Bufanda\t\t19. Guantes\t\t20. Tenis\n";
        cout << "\n  Stock disponible:\n  ";
        for(int i=0; i<20; i++){
            cout << "["<<i+1<<"]"<<Stock[i]<<"  ";
            if((i+1)%5==0) cout << "\n  ";
        }
        cout << "\n>> Ingrese numero de prenda: ";
        numero = Number(20);
        if(numero == 0) return false;

        if(Stock[numero-1] <= 0){
            cout << "\n>> Lo sentimos, \"" << Tipoprenda[numero-1] << "\" esta AGOTADO. Elija otra prenda." << endl;
            cout << ">> Presione ENTER para continuar...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            continue;
        }
        tipoPrendaElegida = numero;
        break;
    }
    prenda.push_back(tipoPrendaElegida);

    // ---- Estilo ----
    limpiarPantalla();
    cout << "--> SELECCIONE UN ESTILO (0 para volver al menu):\n" << endl;
    cout << "  1. Oversize\t\t2. Casual\t\t3. Deportivo\t\t4. Elegante\n";
    cout << "  5. Urbano\t\t6. Vintage\t\t7. Minimalista\t\t8. Formal\n";
    cout << "  9. Streetwear\t\t10. Retro\n";
    cout << "\n>> Ingrese numero de estilo: ";
    numero = Number(10);
    if(numero == 0) return false;
    prenda.push_back(numero);

    // ---- Color ----
    limpiarPantalla();
    cout << "--> SELECCIONE UN COLOR (0 para volver al menu):\n" << endl;
    cout << "  1. Negro\t\t2. Blanco\t\t3. Gris\t\t\t4. Azul\n";
    cout << "  5. Rojo\t\t6. Verde\t\t7. Amarillo\t\t8. Morado\n";
    cout << "  9. Cafe\t\t10. Rosado\n";
    cout << "\n>> Ingrese numero de color: ";
    numero = Number(10);
    if(numero == 0) return false;
    prenda.push_back(numero);

    // ---- Talla ----
    limpiarPantalla();
    cout << "--> SELECCIONE UNA TALLA (0 para volver al menu):\n" << endl;
    cout << "  1. XS\t\t2. S\t\t3. M\t\t4. L\n";
    cout << "  5. XL\t\t6. XXL\t\t7. XXXL\t\t8. Personalizada (+$10.000)\n";
    cout << "\n>> Ingrese numero de talla: ";
    numero = Number(8);
    if(numero == 0) return false;
    prenda.push_back(numero);

    // ---- Material ----
    limpiarPantalla();
    cout << "--> SELECCIONE EL MATERIAL (0 para volver al menu):\n" << endl;
    cout << "  1. Algodon\t\t2. Poliester\t\t3. Lino\t\t\t4. Lana\n";
    cout << "  5. Cuero\t\t6. Denim\t\t7. Seda\t\t\t8. Nylon\n";
    cout << "  9. Franela\t\t10. Mezclilla\n";
    cout << "\n>> Ingrese numero de material: ";
    numero = Number(10);
    if(numero == 0) return false;
    prenda.push_back(numero);

    // ---- Estampado ----
    limpiarPantalla();
    cout << "--> SELECCIONE UN ESTAMPADO (0 para volver al menu):\n" << endl;
    cout << "  1. Sin estampado\t2. Logo\t\t\t3. Anime\t\t4. Videojuegos\n";
    cout << "  5. Bandas de rock\t6. Geometrico\t\t7. Flores\t\t8. Grafiti\n";
    cout << "  9. Camuflado\t\t10. Diseno propio\n";
    cout << "\n>> Ingrese numero de estampado: ";
    numero = Number(10);
    if(numero == 0) return false;
    prenda.push_back(numero);

    // ---- Detalles adicionales ----
    limpiarPantalla();
    cout << "--> ¿DESEA DETALLES ADICIONALES? (0 para volver al menu)\n" << endl;
    cout << "  [1] Si  |  [2] No\n\n";
    cout << ">> Seleccione: ";
    opciones = 2;
    numero = Number(opciones);
    if(numero == 0) return false;
    prenda.push_back(numero); // indice [6]

    if(numero == 1){
        cout << "\n>> ¿Lleva Bordado? (0 volver, 1 Si, 2 No): ";
        numero = Number(2);
        if(numero == 0) return false;
        prenda.push_back(numero); // [7]

        cout << ">> ¿Agregar Capucha? (0 volver, 1 Si, 2 No): ";
        numero = Number(2);
        if(numero == 0) return false;
        prenda.push_back(numero); // [8]

        cout << ">> ¿Bolsillos Extra? (0 volver, 1 Si, 2 No): ";
        numero = Number(2);
        if(numero == 0) return false;
        prenda.push_back(numero); // [9]

        cout << ">> ¿Lleva Cremallera? (0 volver, 1 Si, 2 No): ";
        numero = Number(2);
        if(numero == 0) return false;
        prenda.push_back(numero); // [10]

        cout << ">> ¿Personalizar Nombre? (0 volver, 1 Si, 2 No): ";
        numero = Number(2);
        if(numero == 0) return false;
        prenda.push_back(numero); // [11]
        if(numero == 1){
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "   >> Escriba el nombre a bordar: ";
            getline(cin, nombreTexto);
        }

        cout << ">> ¿Agregar Numero/Dorsal? (0 volver, 1 Si, 2 No): ";
        numero = Number(2);
        if(numero == 0) return false;
        prenda.push_back(numero); // [12]
        if(numero == 1){
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "   >> Escriba el numero/dorsal: ";
            getline(cin, dorsalTexto);
        }

        cout << ">> ¿Empaque de Regalo? (0 volver, 1 Si, 2 No): ";
        numero = Number(2);
        if(numero == 0) return false;
        prenda.push_back(numero); // [13]
    }

    precio = calcularPrecio(prenda);

    // ---- Resumen y confirmacion ----
    limpiarPantalla();
    cout << "+--------------------------------------------------------------------+" << endl;
    cout << "|                         RESUMEN DE DISENO                          |" << endl;
    cout << "+--------------------------------------------------------------------+" << endl;
    cout << "  Prenda configurada con exito.\n" << endl;
    cout << fixed << setprecision(0);
    cout << "  Precio estimado: $" << precio << "\n" << endl;
    cout << "  [1] Confirmar y Agregar al Carrito" << endl;
    cout << "  [0] Cancelar y Volver al Menu Principal" << endl;
    cout << "----------------------------------------------------------------------" << endl;
    cout << ">> Elija una opcion: ";
    numero = Number(1);

    if(numero == 0) return false;

    cout << "\n>> ¡Producto guardado en el carrito con exito! Presione cualquier tecla y ENTER...";
    string dummy;
    cin >> dummy;
    return true;
}

int main(){

    int interfaz = 1;
    int numero;
    vector<vector<int>> carrito;
    vector<double> preciosCarrito;    // precio ya calculado de cada prenda del carrito
    vector<string> nombresCarrito;    // texto del nombre bordado (vacio si no aplica)
    vector<string> dorsalesCarrito;   // texto del dorsal/numero (vacio si no aplica)
    vector<int> Stock = StockInicialPrenda; // copia editable del stock por tipo de prenda
    int contadorPedidos = contarPedidosExistentes(ARCHIVO_PEDIDOS); // continua la numeracion entre ejecuciones

    vector<string> Tipoprenda={"Camiseta","Camisa","Polo","Hoodie","Buzo","Chaqueta","Abrigo","Jean","Pantalon","Sudadera","Short","Falda","Vestido","Chaleco","Rompevientos","Gorra","Gorro","Bufanda","Guantes","Tenis"};
    vector<string> Estilo={"Oversize","Casual","Deportivo","Elegante","Urbano","Vintage","Minimalista", "Formal", "Streetwear","Retro"};
    vector<string> Color={"Negro","Blanco","Gris","Azul","Rojo","Verde","Amarillo","Morado","Cafe","Rosado"};
    vector<string> Talla={"XS","S","M","L","XL","XXL","XXXL","Personalizada"};
    vector<string> Material={"Algodon","Poliester","Lino","Lana","Cuero","Denim","Seda","Nylon","Franela","Mezclilla"};
    vector<string> Estampado={"Sin estampado","Logo","Anime","Videojuegos","Banda de Rock","Geometrico","Flores","Grafiti","Camuflado","Diseño propio"};
    vector<string> Detallesadicionales={"Si", "No"};

    int opciones=0;
    int contador=0;

    while(interfaz != 0){

        if(interfaz == 1){
            opciones=3;
            limpiarPantalla();
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "|                  TIENDA DE ROPA PERSONALIZADA                      |" << endl;
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "  [1] Ver catalogo e iniciar personalizacion" << endl;
            cout << "  [2] Ver carrito de compras" << endl;
            cout << "  [3] Ver terminos y condiciones" << endl;
            cout << "  [0] Salir" << endl;
            cout << "----------------------------------------------------------------------" << endl;
            cout << ">> Seleccione una opcion: ";
            numero=Number(opciones);

            if(numero == 0)      interfaz = 0;
            else if(numero == 1) interfaz = 2;
            else if(numero == 2) interfaz = 3;
            else if(numero == 3) interfaz = 4;
        }

        else if(interfaz == 2){
            vector<int> prenda;
            double precio = 0;
            string nombreTexto, dorsalTexto;
            bool confirmado = configurarPrenda(prenda, precio, nombreTexto, dorsalTexto, Stock, Tipoprenda);
            if(confirmado){
                carrito.push_back(prenda);
                preciosCarrito.push_back(precio);
                nombresCarrito.push_back(nombreTexto);
                dorsalesCarrito.push_back(dorsalTexto);
                Stock[prenda[0]-1]--; // se reserva 1 unidad de esa prenda
            }
            interfaz = 1; // siempre volvemos al menu, se haya confirmado o cancelado
        }

        else if(interfaz == 3){
            limpiarPantalla();
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "|                        CARRITO DE COMPRAS                          |" << endl;
            cout << "+--------------------------------------------------------------------+" << endl;
            if(carrito.empty()){
                cout << "  [El carrito de compras esta vacio]\n" << endl;
            } else {
                double subtotal = 0;
                cout << fixed << setprecision(0);
                for(size_t j=0; j<carrito.size(); j++){
                    cout << "  Prenda " << j+1 << ": " << Tipoprenda[carrito[j][0]-1]
                         << "  ->  $" << preciosCarrito[j] << endl;
                    subtotal += preciosCarrito[j];
                }
                double descuentoPct   = calcularDescuento(subtotal);
                double montoDescuento = subtotal * descuentoPct;
                double iva            = (subtotal - montoDescuento) * IVA;
                double total          = (subtotal - montoDescuento) + iva;

                cout << "\n  Subtotal:            $" << subtotal << endl;
                if(descuentoPct > 0)
                    cout << "  Descuento (" << (int)(descuentoPct*100) << "%):      -$" << montoDescuento << endl;
                cout << "  IVA (19%):           +$" << iva << endl;
                cout << "  TOTAL ESTIMADO:      $" << total << endl;
            }
            cout << "\n  [1] Proceder al pago seguro" << endl;
            cout << "  [2] Ver detalle de una prenda" << endl;
            cout << "  [3] Vaciar todo el carrito" << endl;
            cout << "  [4] Seguir viendo el catalogo" << endl;
            cout << "  [0] Volver al menu" << endl;
            cout << "----------------------------------------------------------------------" << endl;
            cout << ">> Seleccione una opcion: ";
            opciones=4;
            numero=Number(opciones);

            if(numero == 0) interfaz = 1;

            else if(numero == 3){
                for(size_t j=0; j<carrito.size(); j++){
                    Stock[carrito[j][0]-1]++; // se devuelve el stock reservado
                }
                carrito.clear();
                preciosCarrito.clear();
                nombresCarrito.clear();
                dorsalesCarrito.clear();
                limpiarPantalla();
                cout << "+--------------------------------------------------------------------+" << endl;
                cout << "|                        CARRITO DE COMPRAS                          |" << endl;
                cout << "+--------------------------------------------------------------------+" << endl;
                cout << "  [El carrito de compras esta vacio]\n" << endl;
                cout << "  [0] Volver al menu" << endl;
                cout << "----------------------------------------------------------------------" << endl;
                cout << ">> Seleccione una opcion: ";
                Number(0);
                interfaz = 3;
            }

            else if(numero == 4){
                interfaz = 2;
            }

            else if(numero == 1){
                if (carrito.empty()){
                    cout << "+--------------------------------------------------------------------+" << endl;
                    cout << "|                        CARRITO DE COMPRAS                          |" << endl;
                    cout << "+--------------------------------------------------------------------+" << endl;
                    cout << "  [No se puede continuar con el pago]\n" << endl;
                    cout << "  [El carrito de compras esta vacio]\n" << endl;
                    cout << "  [0] Volver al menu" << endl;
                    cout << "----------------------------------------------------------------------" << endl;
                    Number(0);
                    interfaz = 3;
                } else {
                    // ---- Calcular subtotal, descuento e IVA ----
                    double subtotal = 0;
                    for(size_t j=0;j<preciosCarrito.size();j++) subtotal += preciosCarrito[j];
                    double descuentoPct    = calcularDescuento(subtotal);
                    double montoDescuento  = subtotal * descuentoPct;
                    double baseConDescuento= subtotal - montoDescuento;
                    double iva             = baseConDescuento * IVA;
                    double total           = baseConDescuento + iva;

                    // ---- Pedir datos de envio ----
                    limpiarPantalla();
                    cout << "+--------------------------------------------------------------------+" << endl;
                    cout << "|                         DATOS DE ENVIO                              |" << endl;
                    cout << "+--------------------------------------------------------------------+" << endl;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    string clienteNombre, clienteDireccion;
                    cout << "\n>> Ingrese su nombre completo: ";
                    getline(cin, clienteNombre);
                    cout << ">> Ingrese la direccion de envio: ";
                    getline(cin, clienteDireccion);

                    // ---- Mostrar resumen de pago ----
                    limpiarPantalla();
                    cout << "+--------------------------------------------------------------------+" << endl;
                    cout << "|                        RESUMEN DE PAGO                              |" << endl;
                    cout << "+--------------------------------------------------------------------+" << endl;
                    cout << fixed << setprecision(0);
                    cout << "  Cliente: " << clienteNombre << endl;
                    cout << "  Direccion de envio: " << clienteDireccion << "\n" << endl;
                    cout << "  Subtotal:                 $" << subtotal << endl;
                    cout << "  Descuento (" << (int)(descuentoPct*100) << "%):             -$" << montoDescuento << endl;
                    cout << "  IVA (19%):                +$" << iva << endl;
                    cout << "  --------------------------------------------" << endl;
                    cout << "  TOTAL A PAGAR:            $" << total << endl;
                    cout << "\n  [Pronto sera redirigido a PagSeguro para continuar con su pago]" << endl;
                    cout << "\n  [0] Confirmar pago y volver al menu principal" << endl;
                    cout << "----------------------------------------------------------------------" << endl;
                    cout << ">> Presione 0 para confirmar: ";
                    Number(0);

                    // ---- Guardar el pedido en el archivo .txt ----
                    contadorPedidos++;
                    guardarPedidoTxt(contadorPedidos, clienteNombre, clienteDireccion,
                                      carrito, preciosCarrito, nombresCarrito, dorsalesCarrito,
                                      Tipoprenda, Color, Talla, Material,
                                      subtotal, descuentoPct, montoDescuento, iva, total);

                    limpiarPantalla();
                    cout << "+--------------------------------------------------------------------+" << endl;
                    cout << "|                       ¡PEDIDO CONFIRMADO!                           |" << endl;
                    cout << "+--------------------------------------------------------------------+" << endl;
                    cout << "  Gracias por tu compra, " << clienteNombre << "." << endl;
                    cout << "  Tu pedido #" << contadorPedidos << " fue guardado en \"" << ARCHIVO_PEDIDOS << "\"." << endl;
                    cout << "\n  [0] Volver al menu principal" << endl;
                    cout << "----------------------------------------------------------------------" << endl;
                    Number(0);

                    // El carrito se vacia porque el pedido ya quedo registrado como pagado
                    carrito.clear();
                    preciosCarrito.clear();
                    nombresCarrito.clear();
                    dorsalesCarrito.clear();
                    interfaz = 1;
                }
            }

            else if(numero == 2){
                if (carrito.empty()){
                    limpiarPantalla();
                    cout << "+--------------------------------------------------------------------+" << endl;
                    cout << "|                        CARRITO DE COMPRAS                          |" << endl;
                    cout << "+--------------------------------------------------------------------+" << endl;
                    cout << "  [El carrito de compras esta vacio]\n" << endl;
                    cout << "  [0] Volver al menu" << endl;
                    cout << "----------------------------------------------------------------------" << endl;
                    cout << ">> Seleccione una opcion: ";
                    Number(0);
                    interfaz = 3;
                } else {
                    limpiarPantalla();
                    cout << "+--------------------------------------------------------------------+" << endl;
                    cout << "|                        CARRITO DE COMPRAS                          |" << endl;
                    cout << "+--------------------------------------------------------------------+" << endl;
                    cout << "  [Seleccione una de sus compras para saber mas informacion]\n" << endl;
                    contador=0;
                    for(size_t j=0; j<carrito.size(); j++){
                        cout << "  ["<<j+1<<"] Compra numero "<<j+1 << endl;
                        contador++;
                    }
                    cout << "  [0] Volver al menu" << endl;
                    cout << "----------------------------------------------------------------------" << endl;
                    cout << ">> Seleccione una opcion: ";
                    opciones=contador;
                    numero=Number(opciones);
                    if (numero==0){
                        interfaz=3;
                    }else{
                        mostrarDetalleCarrito(carrito, numero, Tipoprenda, Estilo, Color, Talla, Material, Estampado, Detallesadicionales, nombresCarrito, dorsalesCarrito);
                        interfaz = 3;
                    }
                }
            }
        }

        else if(interfaz == 4){
            limpiarPantalla();
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "|                       TERMINOS Y CONDICIONES                       |" << endl;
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
            Number(0);
            interfaz = 1;
        }
    }

    return 0;
}
