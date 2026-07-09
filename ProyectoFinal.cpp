#include <iostream>
#include <string>
#include <cstdlib> // Necesario para limpiar pantalla con system()

using namespace std;

// Función rápida para limpiar pantalla de forma compatible
void limpiarPantalla() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

int main(){

    int interfaz = 1;
    int numero;

    int tipoPrenda;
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

    while(interfaz != 0){

        if(interfaz == 1){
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
            cin >> numero;

            if(numero == 1) interfaz = 2;
            else if(numero == 2) interfaz = 3;
            else if(numero == 3) interfaz = 4;
            else if(numero == 0) interfaz = 0;
        }

        if(interfaz == 2){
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
            cin >> tipoPrenda;

            limpiarPantalla();
            cout << "--> SELECCIONE UN ESTILO:\n" << endl;
            cout << "  1. Oversize\t\t2. Casual\t\t3. Deportivo\t\t4. Elegante\n";
            cout << "  5. Urbano\t\t6. Vintage\t\t7. Minimalista\t\t8. Formal\n";
            cout << "  9. Streetwear\t\t10. Retro\n";
            cout << "\n>> Ingrese numero de estilo: ";
            cin >> estilo;

            limpiarPantalla();
            cout << "--> SELECCIONE UN COLOR:\n" << endl;
            cout << "  1. Negro\t\t2. Blanco\t\t3. Gris\t\t\t4. Azul\n";
            cout << "  5. Rojo\t\t6. Verde\t\t7. Amarillo\t\t8. Morado\n";
            cout << "  9. Cafe\t\t10. Rosado\n";
            cout << "\n>> Ingrese numero de color: ";
            cin >> color;

            limpiarPantalla();
            cout << "--> SELECCIONE UNA TALLA:\n" << endl;
            cout << "  1. XS\t\t2. S\t\t3. M\t\t4. L\n";
            cout << "  5. XL\t\t6. XXL\t\t7. XXXL\t\t8. Personalizada\n";
            cout << "\n>> Ingrese numero de talla: ";
            cin >> talla;

            limpiarPantalla();
            cout << "--> SELECCIONE EL MATERIAL:\n" << endl;
            cout << "  1. Algodon\t\t2. Poliester\t\t3. Lino\t\t\t4. Lana\n";
            cout << "  5. Cuero\t\t6. Denim\t\t7. Seda\t\t\t8. Nylon\n";
            cout << "  9. Franela\t\t10. Mezclilla\n";
            cout << "\n>> Ingrese numero de material: ";
            cin >> material;

            limpiarPantalla();
            cout << "--> SELECCIONE UN ESTAMPADO:\n" << endl;
            cout << "  1. Sin estampado\t2. Logo\t\t\t3. Anime\t\t4. Videojuegos\n";
            cout << "  5. Bandas de rock\t6. Geometrico\t\t7. Flores\t\t8. Grafiti\n";
            cout << "  9. Camuflado\t\t10. Diseno propio\n";
            cout << "\n>> Ingrese numero de estampado: ";
            cin >> estampado;

            limpiarPantalla();
            cout << "--> ¿DESEA DETALLES ADICIONALES?\n" << endl;
            cout << "  [1] Si  |  [2] No\n\n";
            
            cout << ">> ¿Lleva Bordado?: "; cin >> bordado;
            cout << ">> ¿Agregar Capucha?: "; cin >> capucha;
            cout << ">> ¿Bolsillos Extra?: "; cin >> bolsillos;
            cout << ">> ¿Lleva Cremallera?: "; cin >> cremallera;
            cout << ">> ¿Personalizar Nombre?: "; cin >> nombre;
            cout << ">> ¿Agregar Numero/Dorsal?: "; cin >> dorsal;
            cout << ">> ¿Empaque de Regalo?: "; cin >> regalo;

            limpiarPantalla();
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "¦                         RESUMEN DE DISEÑO                          ¦" << endl;
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "  ? ¡Prenda configurada con exito!\n" << endl;
            cout << "  [1] Confirmar y Agregar al Carrito" << endl;
            cout << "  [0] Cancelar y Volver al Menu Principal" << endl;
            cout << "----------------------------------------------------------------------" << endl;
            cout << ">> Elija una opcion: ";
            cin >> numero;

            if(numero == 0) {
                interfaz = 1;
            } else {
                cout << "\n>> ¡Producto guardado en el carrito con exito! Presione cualquier numero para continuar...";
                cin >> numero;
                interfaz = 1;
            }
        }

        if(interfaz == 3){
            limpiarPantalla();
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "¦                        CARRITO DE COMPRAS                          ¦" << endl;
            cout << "+--------------------------------------------------------------------+" << endl;
            cout << "  [Aqui apareceran tus prendas configuradas listas para ordenar]\n" << endl;
            cout << "  [1] Proceder al pago seguro" << endl;
            cout << "  [2] Vaciar todo el carrito" << endl;
            cout << "  [0] Volver al menu" << endl;
            cout << "----------------------------------------------------------------------" << endl;
            cout << ">> Seleccione una opcion: ";
            cin >> numero;

            if(numero == 0) interfaz = 1;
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
            cin >> numero;

            if(numero == 0) interfaz = 1;
        }
    }

    return 0;
}		




