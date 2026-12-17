#include <iostream>
#include <vector>

using namespace std;

typedef vector<vector<int>> Matriz;

// Muestra el tablero de juego.
// Pre: Se le pasa las matrices de las pistas en cada fila (fils) y columna (cols), la matriz de las casillas
// del tablero (matNono), y el tamaño de la fila o columna de pistas que sea más grande (pista_mayor).
// Post: No devuelve nada al ser una accion.
void mostrar_tablero(const Matriz &fils, const Matriz &cols, const vector<vector<char>> &matNono, int pista_mayor){
	int num_fils = fils.size();
	int count_space;
	for(count_space = 3; num_fils/10 != 0; ++count_space){
		// Inv: Antes de cada iteración, count_space indica cuántos dígitos de num_fils han sido procesados hasta el momento,
		// y por lo tanto, cuántos espacios son necesarios para representar correctamente el tablero.
		num_fils /= 10;
	}
	
	for(int i = count_space; i > 0; --i){
		// Inv: Antes de cada iteración, i indica el número de espacios que quedan por imprimir.
		cout << ' ';
	}
	
	int count_guiones = 0;
	int num_cols = cols.size();
	for(int i = 1; i < num_cols+1 ; ++i){
		// Inv: Se han mostrado i números hasta el momento. 
		cout << i;
		int count_space_entre_numeros = 2;
		if(i/10 != 0){
			--count_space_entre_numeros;
		}
		for(int j = 0; j < count_space_entre_numeros; ++j){
			// Inv: Después de cada iteración, se han mostrado j espacios adicionales después de imprimir el número i. 
			cout << ' ';
		}
		count_guiones += 3;
		}
	--count_guiones;
	
	cout << endl;
	
	// Hemos acabado la fila 1
	
	for(int i = count_space; i > 0; --i){
		// Inv: Antes de cada iteración, i indica el número de espacios que quedan por imprimir.
		cout << ' ';
	}
	
	for(int i = 0; i < count_guiones; ++i){
		// Inv: Después de cada iteración, se han mostrado i guiones.
		cout << '-';
	}
	
	cout << endl;
	//Hemos acabado la fila 2
	
	num_fils = fils.size();
	for(int i = 0; i < num_fils; ++i){
        // Inv: Después de cada iteración, se ha mostrado el número de la fila i+1 seguido de su correspondiente separador.
		if(i < 9){
			cout << ' ' << i+1 << " |";
		}
		else{
			cout << i+1 << " |";
		}
		for(int j = 0; j < num_cols; ++j){
            // Inv: Después de cada iteración, se ha mostrado el valor del elemento de la matriz en la columna j y se han agregado
			// los espacios correspondientes entre columnas. Si j es la última columna, se muestra " |".
			cout << matNono[i][j];
			if(j == num_cols-1){
			 cout << " |";
			}
			else{
			 cout << "  ";
			}
		}
		int size_pista = fils[i].size();
		if(size_pista != 0){
			for(int j = 0; j < size_pista; ++j){
                // Inv: Después de cada iteración, se ha mostrado la pista j de la fila i, si la fila tiene pistas asociadas.
				cout << ' ' << fils[i][j];
			}
		}
		cout << endl;
	}
	// Hemos escrito los elementos del tablero
	
	for(int i = count_space; i > 0; --i){
		// Inv: Antes de cada iteración, i indica el número de espacios que quedan por imprimir.
		cout << ' ';
	}
	
	for(int i = 0; i < count_guiones; ++i){
		// Inv: Después de cada iteración, se han mostrado i guiones.
		cout << '-';
	}
	
	cout << endl;
	
	// Hemos escrito la penultima linea
	
	for(int i = 0; i < pista_mayor; ++i){
    // Inv: Se han imprimido i+1 filas hasta el momento.
		for(int i = count_space; i > 0; --i){
		// Inv: Antes de cada iteración, i indica el número de espacios que quedan por imprimir.
		cout << ' ';
	}
		for(int j = 0; j < num_cols; ++j){
        // Inv: Después de cada iteración, se imprime el valor correspondiente de la columna, 
		// añadiendo los espacios necesarios para alinearlo correctamente.
			int size_pista_cols = cols[j].size();
			if(size_pista_cols != 0 and size_pista_cols > i){
				cout << cols[j][i];
				if(cols[j][i] < 10){
					if(j == num_cols-1){
						cout << ' ';
					} 
					else{
						cout << "  ";
					}
				} 
				else{
					if(j != num_cols-1){
						cout << ' ';
					}
				}
			} 
			else{
				if(j == num_cols-1){
					cout << "  ";
				} 
				else{
					cout << "   ";
				}
			}
		}
		cout << endl;
	}
	
	cout << endl;
}

// Marca o desmarca una 'X' en la posición del tablero según la letra escogida del usuario.
// Pre: Le llega un char s que puede ser 'A' o 'E' y le llega la matriz de caracteres matNono.
// Post: Devuelve la matriz de caracteres matNono actualizada con 'X' o '.' correspondientes.
vector<vector<char>> marcar_desmarcar_casilla(vector<vector<char>> matNono, char s){
	int fila, col;
	cin >> fila >> col;
	if(s == 'A'){
		if(matNono[fila-1][col-1] != 'X'){
			matNono[fila-1][col-1] = 'X';
		}
	} else{
		if(matNono[fila-1][col-1] != '.'){
			matNono[fila-1][col-1] = '.';
		}
	}
	return matNono;
}

// Marca o descamrca 'X' en el área cuadrada/rectangular de casillas seleccionadas.
// Pre: Le llega un char s que puede ser 'B' o 'F' y le llega la matriz de caracteres matNono.
// Post: Devuelve la matriz de caracteres matNono actualizada con 'X' o '.' correspondientes.
vector<vector<char>> marcar_desmarcar_grupo(vector<vector<char>> matNono, char s){
	int fil1, col1, fil2, col2;
	cin >> fil1 >> col1 >> fil2 >> col2;
	if(s == 'B'){
		while(fil1 <= fil2){
            // Inv: Todas las filas desde la posición inicial de fil1 hasta la fila actual (fil1-1) han sido completamente rellenadas con 'X'.
			for(int i = col1; i <= col2; ++i){
                // Inv: Todas las columnas desde col1 hasta la columna actual (i-1) en la fila fil1-1 han sido rellenadas con 'X'.
				matNono[fil1-1][i-1] = 'X';
			}
			++fil1;
		}
	} else{
		while(fil1 <= fil2){
            // Inv: Todas las filas desde la posición inicial de fil1 hasta la fila actual (fil1-1) han sido completamente rellenadas con '.'.
			for(int i = col1; i <= col2; ++i){
                // Inv: Todas las columnas desde col1 hasta la columna actual (i-1) en la fila fil1-1 han sido rellenadas con '.'.
				matNono[fil1-1][i-1] = '.';
			}
			++fil1;
		}
	}
	return matNono;
}

// Hace un recorrido entero del tablero contando las 'X' que hay en él para verificar que el número de pistas
// de las filas y columnas son correctos y asi comprovar si el resultado és correcto o incorrecto.
// Pre: Le llega el tablero como matriz de caracteres matNono y las pistas de filas (fils) y columnas (cols) 
// como matrices de enteros.
// Post: Una vez recorrida la matriz devuelve un booleano (not error) que indica si el tablero es correcto o no.
bool verifica(const vector<vector<char>> &matNono, const Matriz &fils, const Matriz &cols){
	int size_fils = fils.size();
	int size_cols = cols.size();
	bool error = false;
	for(int i = 0; i < size_fils and not error; ++i){
    // Inv: Recorre todas las filas del tablero. Si algúna fila no es correcta parara de recorrer.
		int count_X = 0;
		int ind_pistas = 0; // Indica la pista que se esta mirando para comprovar si es correcta.
		int size_pistas = fils[i].size();
		for(int j = 0; j < size_cols and not error; ++j){
        // Inv: Recorre todas las columnas de la fila actual. Si algúna columna no es correcta
        // parara de recorrer.
			if(ind_pistas < size_pistas){ // La condición se cumplira si la fila contiene alguna pista.
				if(matNono[i][j] == 'X'){ 
					++count_X; //count_X nos servirá luego para compararlo con las pistas.
				} 
				else{
					if(count_X == fils[i][ind_pistas]){ // Compara el count_X con la pista para ver si es correcto.
						++ind_pistas; 
					} 
					else if(count_X != 0){ // Comprueba si no se cumple la pista y evita errores por varios '.' seguidos.
						error = true;
					}
					count_X = 0;
				}
			}
			else{ // Si no se cumple el if significa que no hay ninguna pista por tanto no puede haber ninguna 'X'.
				if(matNono[i][j] == 'X'){
					error = true; 
				}
			}
		}
		if(count_X != 0){ // Si se cumple significa que la fila finaliza con mínimo una 'X'.
			if(count_X != fils[i][ind_pistas]){ // Comprueba que se cumpla la pista.
				error = true;
			}
		}
		else{
			if(ind_pistas < size_pistas){ // Si se cumpla significa que faltan 'X' por poner.
				error = true;
			}
		}
	}
	
	// Filas 
	
	for(int i = 0; i < size_cols and not error; ++i){
    // Inv: Recorre todas las filas del tablero. Si algúna fila no es correcta parara de recorrer.
		int count_X = 0;
		int ind_pistas = 0; // Indica la pista que se esta mirando para comprovar si es correcta.
		int size_pistas = cols[i].size();
		for(int j = 0; j < size_fils and not error; ++j){
        // Inv: Recorre todas las columnas de la fila actual. Si algúna columna no es correcta
        // parara de recorrer.
			if(ind_pistas < size_pistas){ // La condición se cumplira si la columna contiene alguna pista.
				if(matNono[j][i] == 'X'){ 
					++count_X; //count_X nos servirá luego para compararlo con las pistas.
				} 
				else{
					if(count_X == cols[i][ind_pistas]){ // Compara el count_X con la pista para ver si es correcto.
						++ind_pistas;
					} 
					else if(count_X != 0){ // Comprueba si no se cumple la pista y evita errores por varios '.' seguidos.
						error = true;
					}
					count_X = 0;
				}
			}
			else{ // Si no se cumple el if significa que no hay ninguna pista por tanto no puede haber ninguna 'X'.
				if(matNono[j][i] == 'X'){ 
					error = true;
				}
			}
		}
		if(count_X != 0){ // Si se cumple significa que la fila finaliza con mínimo una 'X'.
			if(count_X != cols[i][ind_pistas]){ // Comprueba que se cumpla la pista.
				error = true;
			}
		}
		else{
			if(ind_pistas < size_pistas){ // Si se cumple significa que faltan 'X' por poner.
				error = true;
			}
		}
	}
	
	// Columnas
	
	return not error;
}

int main(){
	int size_fil, size_col;
	cin >> size_fil >> size_col;
	Matriz fils(size_fil);
	Matriz cols(size_col);
	int pista_mayor = 0;
	// Hemos creado los vectores de vectores (o Matrices) que almacenaran las pistas de cada fila y columna.
	
	for(int i = 0; i < size_fil ; ++i){
		// Inv: size_pista contiene el valor del tamaño de la pista de la fila i a tratar en el momento.
		int size_pista;
		cin >> size_pista;
		if(pista_mayor < size_pista){
			pista_mayor = size_pista;
		}
		for(int j = 0; j < size_pista; ++j){
			// Inv: pista contiene el valor de la pista a incluir dentro del vector de vectores fils
            // que contiene las pistas de todas las filas.
			int pista;
			cin >> pista;
			fils[i].push_back(pista);
		}
	}
	for(int i = 0; i < size_col; ++i){
		// Inv: size_pista contiene el valor del tamaño de la pista de la columna i a tratar en el momento.
		int size_pista;
		cin >> size_pista;
		for(int j = 0; j < size_pista; ++j){
			// Inv: pista contiene el valor de la pista a incluir dentro del vector de vectores cols
            // que contiene las pistas de todas las columnas.
			int pista;
			cin >> pista;
			cols[i].push_back(pista);
		}
	}
	// Hemos asignado a cada fila y columna sus pistas
	
	vector<vector<char>> matNono(size_fil, vector<char>(size_col, '.'));
	mostrar_tablero(fils, cols, matNono, pista_mayor);
	
	char select;
	int count = 0; // Contador que indica el número de movimientos realizados.
	bool correcta = false;
	cin >> select;
	while(select != 'Z' and not correcta){
        // Inv: El juego continuara mientras que select no sea 'Z' (finaliza el juego)
        // o la matriz aún no se haya resuelto.
		if(select == 'A' or select == 'E'){
			matNono = marcar_desmarcar_casilla(matNono, select);
			++count;
		}
		if(select == 'R'){
			for(int i = 0; i < size_fil; ++i){
            // Inv: Recorre todas las filas del tablero para acabar de resetearlo.
				for(int j = 0; j < size_col; ++j){
                // Inv: Rellena cada columna del tablero con '.' para volver a empezar.
					matNono[i][j] = '.';
				}
			}
			count = 0; // También resetea el contador.
		}
		if(select == 'S'){
			mostrar_tablero(fils, cols, matNono, pista_mayor);
		}
		if(select == 'B' or select == 'F'){
			matNono = marcar_desmarcar_grupo(matNono, select);
			++count;
		}
		correcta = verifica(matNono, fils, cols);
		cin >> select;
	}
	
	if(correcta){
		mostrar_tablero(fils, cols, matNono, pista_mayor);
		cout << "Enhorabona! Has resolt el nonograma." << endl;
	}
	else{
		cout << "Has sortit del joc. Fins aviat!" << endl;
	}
	cout << "Nombre de moviments: " << count << endl;
}
