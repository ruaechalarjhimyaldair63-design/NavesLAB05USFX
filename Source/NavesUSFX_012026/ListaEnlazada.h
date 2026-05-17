// ListaEnlazada.h — Contenedor Lista con templates

#pragma once

template<typename T>
struct TNodo
{
	T Dato;
	TNodo<T>* Siguiente;
	TNodo<T>* Anterior;

	TNodo(const T& Val)
		: Dato(Val)
		, Siguiente(nullptr)
		, Anterior(nullptr)
	{
	}
};

template<typename T>
class TListaEnlazada
{
public:
	TListaEnlazada()
		: Cabeza(nullptr)
		, Cola(nullptr)
		, Tamano(0)
	{
	}

	~TListaEnlazada()
	{
		Limpiar();
	}

	void AgregarAlFinal(const T& Valor);
	void AgregarAlInicio(const T& Valor);
	bool Eliminar(const T& Valor);
	T ObtenerEn(int32 Indice) const;
	int32 ObtenerTamano() const { return Tamano; }
	bool EstaVacia() const { return Tamano == 0; }
	void Limpiar();

	TNodo<T>* ObtenerCabeza() const { return Cabeza; }

private:
	TNodo<T>* Cabeza;
	TNodo<T>* Cola;
	int32 Tamano;
};

template<typename T>
void TListaEnlazada<T>::AgregarAlFinal(const T& Valor)
{
	TNodo<T>* Nuevo = new TNodo<T>(Valor);
	if (!Cola)
	{
		Cabeza = Cola = Nuevo;
	}
	else
	{
		Nuevo->Anterior = Cola;
		Cola->Siguiente = Nuevo;
		Cola = Nuevo;
	}
	Tamano++;
}

template<typename T>
void TListaEnlazada<T>::AgregarAlInicio(const T& Valor)
{
	TNodo<T>* Nuevo = new TNodo<T>(Valor);
	if (!Cabeza)
	{
		Cabeza = Cola = Nuevo;
	}
	else
	{
		Nuevo->Siguiente = Cabeza;
		Cabeza->Anterior = Nuevo;
		Cabeza = Nuevo;
	}
	Tamano++;
}

template<typename T>
bool TListaEnlazada<T>::Eliminar(const T& Valor)
{
	TNodo<T>* Actual = Cabeza;
	while (Actual)
	{
		if (Actual->Dato == Valor)
		{
			if (Actual->Anterior)
			{
				Actual->Anterior->Siguiente = Actual->Siguiente;
			}
			else
			{
				Cabeza = Actual->Siguiente;
			}

			if (Actual->Siguiente)
			{
				Actual->Siguiente->Anterior = Actual->Anterior;
			}
			else
			{
				Cola = Actual->Anterior;
			}

			delete Actual;
			Tamano--;
			return true;
		}

		Actual = Actual->Siguiente;
	}

	return false;
}

template<typename T>
T TListaEnlazada<T>::ObtenerEn(int32 Indice) const
{
	TNodo<T>* Actual = Cabeza;
	for (int32 i = 0; i < Indice && Actual; ++i)
	{
		Actual = Actual->Siguiente;
	}
	return Actual ? Actual->Dato : T{};
}

template<typename T>
void TListaEnlazada<T>::Limpiar()
{
	TNodo<T>* Actual = Cabeza;
	while (Actual)
	{
		TNodo<T>* Siguiente = Actual->Siguiente;
		delete Actual;
		Actual = Siguiente;
	}
	Cabeza = Cola = nullptr;
	Tamano = 0;
}
