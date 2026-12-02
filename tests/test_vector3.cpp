#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <cmath>
#include <stdexcept>

#include "modelo/Vector3.h"
#include "modelo/Vector4.h"

// ---------------------------------------------------------------------------
// Constructores y Getters
// ---------------------------------------------------------------------------

TEST_CASE("Constructor inicializa las coordenadas correctamente", "[vector3]")
{
    Vector3 v(1.5f, -2.0f, 3.25f);
    REQUIRE(v.get_x() == Catch::Approx(1.5f));
    REQUIRE(v.get_y() == Catch::Approx(-2.0f));
    REQUIRE(v.get_z() == Catch::Approx(3.25f));
}

// ---------------------------------------------------------------------------
// Magnitud
// ---------------------------------------------------------------------------

TEST_CASE("magnitud calcula la longitud euclidiana", "[vector3]")
{
    // Vector pitagórico clásico 3-4-5
    Vector3 v(3.0f, 4.0f, 0.0f);
    REQUIRE(v.magnitud() == Catch::Approx(5.0f));
}

TEST_CASE("magnitud de un vector con coordenadas negativas", "[vector3]")
{
    Vector3 v(-3.0f, -4.0f, 0.0f);
    REQUIRE(v.magnitud() == Catch::Approx(5.0f));
}

TEST_CASE("magnitud de un vector cero es cero", "[vector3][borde]")
{
    Vector3 v(0.0f, 0.0f, 0.0f);
    REQUIRE(v.magnitud() == Catch::Approx(0.0f));
}

// ---------------------------------------------------------------------------
// Normalización
// ---------------------------------------------------------------------------

TEST_CASE("normalizar devuelve un vector de magnitud 1", "[vector3]")
{
    Vector3 v(10.0f, 0.0f, 0.0f);
    Vector3 n = v.normalizar();
    REQUIRE(n.magnitud() == Catch::Approx(1.0f));
    REQUIRE(n.get_x() == Catch::Approx(1.0f));
    REQUIRE(n.get_y() == Catch::Approx(0.0f));
    REQUIRE(n.get_z() == Catch::Approx(0.0f));
}

TEST_CASE("normalizar mantiene la direccion del vector original", "[vector3]")
{
    Vector3 v(2.0f, 2.0f, 2.0f);
    Vector3 n = v.normalizar();
    // Las componentes deben ser iguales y positivas (1/sqrt(3))
    float val = 1.0f / std::sqrt(3.0f);
    REQUIRE(n.get_x() == Catch::Approx(val).margin(1e-5));
    REQUIRE(n.get_y() == Catch::Approx(val).margin(1e-5));
    REQUIRE(n.get_z() == Catch::Approx(val).margin(1e-5));
}

TEST_CASE("normalizar lanza excepcion con el vector cero", "[vector3][borde]")
{
    Vector3 v(0.0f, 0.0f, 0.0f);
    REQUIRE_THROWS_AS(v.normalizar(), std::invalid_argument);
}

TEST_CASE("normalizado modifica el vector in-place", "[vector3]")
{
    Vector3 v(0.0f, 5.0f, 0.0f);
    v.normalizado();
    REQUIRE(v.magnitud() == Catch::Approx(1.0f));
    REQUIRE(v.get_y() == Catch::Approx(1.0f));
}

TEST_CASE("normalizado lanza excepcion con el vector cero", "[vector3][borde]")
{
    Vector3 v(0.0f, 0.0f, 0.0f);
    REQUIRE_THROWS_AS(v.normalizado(), std::invalid_argument);
}

// ---------------------------------------------------------------------------
// Suma y Resta
// ---------------------------------------------------------------------------

TEST_CASE("operator+ suma componente a componente", "[vector3]")
{
    Vector3 a(1, 2, 3);
    Vector3 b(4, 5, 6);
    Vector3 r = a + b;
    REQUIRE(r.get_x() == Catch::Approx(5));
    REQUIRE(r.get_y() == Catch::Approx(7));
    REQUIRE(r.get_z() == Catch::Approx(9));
}

TEST_CASE("operator- resta componente a componente", "[vector3]")
{
    Vector3 a(5, 5, 5);
    Vector3 b(2, 3, 1);
    Vector3 r = a - b;
    REQUIRE(r.get_x() == Catch::Approx(3));
    REQUIRE(r.get_y() == Catch::Approx(2));
    REQUIRE(r.get_z() == Catch::Approx(4));
}

TEST_CASE("Sumar y restar el vector cero es idempotente", "[vector3][borde]")
{
    Vector3 v(1, -2, 3);
    Vector3 cero(0, 0, 0);
    REQUIRE((v + cero).get_x() == Catch::Approx(1));
    REQUIRE((v - cero).get_z() == Catch::Approx(3));
}

// ---------------------------------------------------------------------------
// Producto Escalar
// ---------------------------------------------------------------------------

TEST_CASE("productoEscalar calcula la multiplicacion componente a componente", "[vector3]")
{
    Vector3 a(1, 2, 3);
    Vector3 b(4, -5, 6);
    // 1*4 + 2*(-5) + 3*6 = 4 - 10 + 18 = 12
    REQUIRE(a.productoEscalar(b) == Catch::Approx(12.0f));
}

TEST_CASE("productoEscalar de vectores ortogonales es cero", "[vector3]")
{
    Vector3 a(1, 0, 0);
    Vector3 b(0, 1, 0);
    REQUIRE(a.productoEscalar(b) == Catch::Approx(0.0f));
}

TEST_CASE("productoEscalar de un vector consigo mismo es su magnitud al cuadrado", "[vector3]")
{
    Vector3 v(3, 4, 0);
    REQUIRE(v.productoEscalar(v) == Catch::Approx(25.0f)); // 3^2 + 4^2
}

// ---------------------------------------------------------------------------
// Producto Vectorial
// ---------------------------------------------------------------------------

TEST_CASE("productoVectorial de los ejes canonicos da el siguiente eje", "[vector3]")
{
    Vector3 x(1, 0, 0);
    Vector3 y(0, 1, 0);
    Vector3 r = x.productoVectorial(y);
    REQUIRE(r.get_x() == Catch::Approx(0));
    REQUIRE(r.get_y() == Catch::Approx(0));
    REQUIRE(r.get_z() == Catch::Approx(1));
}

TEST_CASE("productoVectorial es anticonmutativo (a x b = -(b x a))", "[vector3]")
{
    Vector3 a(1, 2, 3);
    Vector3 b(4, 5, 6);
    Vector3 axb = a.productoVectorial(b);
    Vector3 bxa = b.productoVectorial(a);
    
    REQUIRE(axb.get_x() == Catch::Approx(-bxa.get_x()));
    REQUIRE(axb.get_y() == Catch::Approx(-bxa.get_y()));
    REQUIRE(axb.get_z() == Catch::Approx(-bxa.get_z()));
}

TEST_CASE("productoVectorial de vectores paralelos es el vector cero", "[vector3][borde]")
{
    Vector3 a(2, 4, 6);
    Vector3 b(1, 2, 3); // Múltiplo de a
    Vector3 r = a.productoVectorial(b);
    REQUIRE(r.get_x() == Catch::Approx(0).margin(1e-5));
    REQUIRE(r.get_y() == Catch::Approx(0).margin(1e-5));
    REQUIRE(r.get_z() == Catch::Approx(0).margin(1e-5));
}

TEST_CASE("productoVectorial da un vector ortogonal a ambos", "[vector3]")
{
    Vector3 a(1, 2, 3);
    Vector3 b(-1, 0, 2);
    Vector3 r = a.productoVectorial(b);
    // El producto escalar con el resultado debe ser 0
    REQUIRE(a.productoEscalar(r) == Catch::Approx(0).margin(1e-5));
    REQUIRE(b.productoEscalar(r) == Catch::Approx(0).margin(1e-5));
}

// ---------------------------------------------------------------------------
// Multiplicación y División Escalar
// ---------------------------------------------------------------------------

TEST_CASE("operator* multiplica las componentes por un escalar", "[vector3]")
{
    Vector3 v(1, 2, 3);
    Vector3 r = v * 2.5f;
    REQUIRE(r.get_x() == Catch::Approx(2.5f));
    REQUIRE(r.get_y() == Catch::Approx(5.0f));
    REQUIRE(r.get_z() == Catch::Approx(7.5f));
}

TEST_CASE("operator* por cero da el vector cero", "[vector3][borde]")
{
    Vector3 v(1, 2, 3);
    Vector3 r = v * 0.0f;
    REQUIRE(r.magnitud() == Catch::Approx(0.0f));
}

TEST_CASE("operator/ divide las componentes por un escalar", "[vector3]")
{
    Vector3 v(10, 20, 30);
    Vector3 r = v / 10.0f;
    REQUIRE(r.get_x() == Catch::Approx(1.0f));
    REQUIRE(r.get_y() == Catch::Approx(2.0f));
    REQUIRE(r.get_z() == Catch::Approx(3.0f));
}

TEST_CASE("operator/ lanza excepcion al dividir por cero", "[vector3][borde]")
{
    Vector3 v(1, 2, 3);
    REQUIRE_THROWS_AS(v / 0.0f, std::invalid_argument);
}

// ---------------------------------------------------------------------------
// Operadores de Acumulación (In-place)
// ---------------------------------------------------------------------------

TEST_CASE("operator*= modifica el vector original", "[vector3]")
{
    Vector3 v(1, 2, 3);
    v *= 3.0f;
    REQUIRE(v.get_x() == Catch::Approx(3));
    REQUIRE(v.get_y() == Catch::Approx(6));
    REQUIRE(v.get_z() == Catch::Approx(9));
}

TEST_CASE("operator/= modifica el vector original", "[vector3]")
{
    Vector3 v(2, 4, 6);
    v /= 2.0f;
    REQUIRE(v.get_x() == Catch::Approx(1));
    REQUIRE(v.get_y() == Catch::Approx(2));
    REQUIRE(v.get_z() == Catch::Approx(3));
}

TEST_CASE("operator/= lanza excepcion al dividir por cero", "[vector3][borde]")
{
    Vector3 v(1, 2, 3);
    REQUIRE_THROWS_AS(v /= 0.0f, std::invalid_argument);
}

TEST_CASE("operator+= acumula correctamente", "[vector3]")
{
    Vector3 v(1, 2, 3);
    v += Vector3(10, 20, 30);
    REQUIRE(v.get_x() == Catch::Approx(11));
    REQUIRE(v.get_y() == Catch::Approx(22));
    REQUIRE(v.get_z() == Catch::Approx(33));
}

TEST_CASE("operator-= acumula correctamente", "[vector3]")
{
    Vector3 v(10, 20, 30);
    v -= Vector3(1, 2, 3);
    REQUIRE(v.get_x() == Catch::Approx(9));
    REQUIRE(v.get_y() == Catch::Approx(18));
    REQUIRE(v.get_z() == Catch::Approx(27));
}

// ---------------------------------------------------------------------------
// Homogeneización
// ---------------------------------------------------------------------------

TEST_CASE("homogeneizar convierte un Vector3 a Vector4 con w=1", "[vector3]")
{
    Vector3 v(1.5f, -2.0f, 3.25f);
    Vector4 h = v.homogeneizar();
    
    // Asumiendo que Vector4 tiene getters x, y, z, w
    REQUIRE(h.get_x() == Catch::Approx(1.5f));
    REQUIRE(h.get_y() == Catch::Approx(-2.0f));
    REQUIRE(h.get_z() == Catch::Approx(3.25f));
    REQUIRE(h.get_w() == Catch::Approx(1.0f));
}