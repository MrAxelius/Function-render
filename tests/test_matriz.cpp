#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <array>
#include <cmath>
#include <stdexcept>

#include "modelo/Matriz4x4.h"
#include "modelo/Vector3.h"

// ---------------------------------------------------------------------------
// Constructores
// ---------------------------------------------------------------------------

TEST_CASE("Constructor por defecto produce la identidad", "[matriz]")
{
    Matriz4x4 M;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            REQUIRE(M.getElemento(i, j) == Catch::Approx(i == j ? 1.0f : 0.0f));
}

TEST_CASE("Constructor con initializer_list de 16 elementos los coloca en row-major", "[matriz]")
{
    Matriz4x4 M({1,2,3,4, 5,6,7,8, 9,10,11,12, 13,14,15,16});
    REQUIRE(M.getElemento(0, 0) == Catch::Approx(1));
    REQUIRE(M.getElemento(0, 3) == Catch::Approx(4));
    REQUIRE(M.getElemento(1, 0) == Catch::Approx(5));
    REQUIRE(M.getElemento(2, 1) == Catch::Approx(10));
    REQUIRE(M.getElemento(3, 2) == Catch::Approx(15));
    REQUIRE(M.getElemento(3, 3) == Catch::Approx(16));
}

TEST_CASE("Constructor con initializer_list lanza si no tiene 16 elementos", "[matriz]")
{
    REQUIRE_THROWS_AS(Matriz4x4({1,2,3}), std::invalid_argument);
    REQUIRE_THROWS_AS(Matriz4x4({1,2,3,4, 5,6,7,8, 9,10,11,12, 13,14,15}), std::invalid_argument);
    REQUIRE_THROWS_AS(Matriz4x4({1,2,3,4, 5,6,7,8, 9,10,11,12, 13,14,15,16,17}), std::invalid_argument);
}

TEST_CASE("Constructor con std::array de 16 elementos los coloca en row-major", "[matriz]")
{
    std::array<float, 16> vals = {1,2,3,4, 5,6,7,8, 9,10,11,12, 13,14,15,16};
    Matriz4x4 M(vals);
    REQUIRE(M.getElemento(0, 0) == Catch::Approx(1));
    REQUIRE(M.getElemento(1, 2) == Catch::Approx(7));
    REQUIRE(M.getElemento(2, 3) == Catch::Approx(12));
    REQUIRE(M.getElemento(3, 3) == Catch::Approx(16));
}

// ---------------------------------------------------------------------------
// Accesores
// ---------------------------------------------------------------------------

TEST_CASE("getElemento y setElemento operan en la posicion indicada", "[matriz]")
{
    Matriz4x4 M;
    M.setElemento(1, 2, 42.0f);
    REQUIRE(M.getElemento(1, 2) == Catch::Approx(42.0f));
    // Resto de elementos de la identidad intactos
    REQUIRE(M.getElemento(0, 0) == Catch::Approx(1.0f));
    REQUIRE(M.getElemento(2, 2) == Catch::Approx(1.0f));
    REQUIRE(M.getElemento(1, 1) == Catch::Approx(1.0f));
    REQUIRE(M.getElemento(0, 1) == Catch::Approx(0.0f));
}

// ---------------------------------------------------------------------------
// Multiplicacion matriz * matriz
// ---------------------------------------------------------------------------

TEST_CASE("Multiplicar por la identidad no cambia la matriz", "[matriz]")
{
    Matriz4x4 A({1,2,3,4, 5,6,7,8, 9,10,11,12, 13,14,15,16});
    Matriz4x4 R = A * Matriz4x4();
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            REQUIRE(R.getElemento(i, j) == Catch::Approx(A.getElemento(i, j)));
}

TEST_CASE("Producto de matrices calcula cada elemento como suma de productos", "[matriz]")
{
    Matriz4x4 A({1,2,3,4, 5,6,7,8, 9,10,11,12, 13,14,15,16});
    Matriz4x4 B({16,15,14,13, 12,11,10,9, 8,7,6,5, 4,3,2,1});
    Matriz4x4 R = A * B;

    // R[0][0] = 1*16 + 2*12 + 3*8  + 4*4  = 80
    REQUIRE(R.getElemento(0, 0) == Catch::Approx(80));
    // R[0][3] = 1*13 + 2*9  + 3*5  + 4*1  = 50
    REQUIRE(R.getElemento(0, 3) == Catch::Approx(50));
    // R[3][0] = 13*16 + 14*12 + 15*8 + 16*4 = 560
    REQUIRE(R.getElemento(3, 0) == Catch::Approx(560));
    // R[3][3] = 13*13 + 14*9 + 15*5 + 16*1 = 386
    REQUIRE(R.getElemento(3, 3) == Catch::Approx(386));
}

TEST_CASE("Producto de matrices no es conmutativo", "[matriz]")
{
    Matriz4x4 A({1,2,3,4, 5,6,7,8, 9,10,11,12, 13,14,15,16});
    Matriz4x4 B({16,15,14,13, 12,11,10,9, 8,7,6,5, 4,3,2,1});
    Matriz4x4 AB = A * B;
    Matriz4x4 BA = B * A;
    // Al menos algun elemento debe diferir (A y B no conmutan)
    bool difieren = false;
    for (int i = 0; i < 4 && !difieren; ++i)
        for (int j = 0; j < 4 && !difieren; ++j)
            if (!Matematicas::floatIguales(AB.getElemento(i, j), BA.getElemento(i, j)))
                difieren = true;
    REQUIRE(difieren);
}

// ---------------------------------------------------------------------------
// Multiplicacion matriz * Vector3
// ---------------------------------------------------------------------------

TEST_CASE("Multiplicar Vector3 por la identidad no lo modifica", "[matriz]")
{
    Matriz4x4 I;
    Vector3 v(1.5f, -2.0f, 3.25f);
    Vector3 r = I * v;
    REQUIRE(r.get_x() == Catch::Approx(1.5f));
    REQUIRE(r.get_y() == Catch::Approx(-2.0f));
    REQUIRE(r.get_z() == Catch::Approx(3.25f));
}

TEST_CASE("Traslacion aplicada a un Vector3 desplaza sus coordenadas", "[matriz]")
{
    Matriz4x4 T = Matriz4x4::traslacion(1, 2, 3);
    Vector3 v(10, 20, 30);
    Vector3 r = T * v;
    REQUIRE(r.get_x() == Catch::Approx(11));
    REQUIRE(r.get_y() == Catch::Approx(22));
    REQUIRE(r.get_z() == Catch::Approx(33));
}

TEST_CASE("Escalado aplicado a un Vector3 multiplica sus coordenadas", "[matriz]")
{
    Matriz4x4 S = Matriz4x4::escalado(2, 3, 4);
    Vector3 v(1, 1, 1);
    Vector3 r = S * v;
    REQUIRE(r.get_x() == Catch::Approx(2));
    REQUIRE(r.get_y() == Catch::Approx(3));
    REQUIRE(r.get_z() == Catch::Approx(4));
}

TEST_CASE("Multiplicar Vector3 divide por w cuando el resultado no es 0 ni 1", "[matriz]")
{
    // Matriz con bottom-row no trivial: w = z
    Matriz4x4 M({
        2,0,0,0,
        0,2,0,0,
        0,0,2,0,
        0,0,1,0
    });
    Vector3 v(1, 2, 4);
    // r = (2, 4, 8), w = 4 -> dividido -> (0.5, 1, 2)
    Vector3 r = M * v;
    REQUIRE(r.get_x() == Catch::Approx(0.5f));
    REQUIRE(r.get_y() == Catch::Approx(1.0f));
    REQUIRE(r.get_z() == Catch::Approx(2.0f));
}

// ---------------------------------------------------------------------------
// Traslacion y escalado (matrices generadas)
// ---------------------------------------------------------------------------

TEST_CASE("traslacion coloca los valores en la ultima columna", "[matriz]")
{
    Matriz4x4 T = Matriz4x4::traslacion(1, 2, 3);
    REQUIRE(T.getElemento(0, 3) == Catch::Approx(1));
    REQUIRE(T.getElemento(1, 3) == Catch::Approx(2));
    REQUIRE(T.getElemento(2, 3) == Catch::Approx(3));
    REQUIRE(T.getElemento(3, 3) == Catch::Approx(1));
    REQUIRE(T.getElemento(0, 0) == Catch::Approx(1));
    REQUIRE(T.getElemento(1, 1) == Catch::Approx(1));
    REQUIRE(T.getElemento(2, 2) == Catch::Approx(1));
    REQUIRE(T.getElemento(0, 0) == Catch::Approx(1));
}

TEST_CASE("escalado coloca los valores en la diagonal principal", "[matriz]")
{
    Matriz4x4 S = Matriz4x4::escalado(2, 3, 4);
    REQUIRE(S.getElemento(0, 0) == Catch::Approx(2));
    REQUIRE(S.getElemento(1, 1) == Catch::Approx(3));
    REQUIRE(S.getElemento(2, 2) == Catch::Approx(4));
    REQUIRE(S.getElemento(3, 3) == Catch::Approx(1));
    REQUIRE(S.getElemento(0, 1) == Catch::Approx(0));
    REQUIRE(S.getElemento(0, 3) == Catch::Approx(0));
}

// ---------------------------------------------------------------------------
// Rotaciones
// ---------------------------------------------------------------------------

TEST_CASE("rotacion_x con angulo cero es la identidad", "[matriz]")
{
    Matriz4x4 R = Matriz4x4::rotacion_x(0.0f);
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            REQUIRE(R.getElemento(i, j) == Catch::Approx(i == j ? 1.0f : 0.0f));
}

TEST_CASE("rotacion_x con 90 grados transforma correctamente", "[matriz]")
{
    const float angulo = std::acos(0.0f); // pi/2
    Matriz4x4 R = Matriz4x4::rotacion_x(angulo);
    REQUIRE(R.getElemento(1, 1) == Catch::Approx(0).margin(1e-5));
    REQUIRE(R.getElemento(1, 2) == Catch::Approx(-1).margin(1e-5));
    REQUIRE(R.getElemento(2, 1) == Catch::Approx(1).margin(1e-5));
    REQUIRE(R.getElemento(2, 2) == Catch::Approx(0).margin(1e-5));
    // Eje X no afectado
    REQUIRE(R.getElemento(0, 0) == Catch::Approx(1));
    // Vector (0,1,0) -> (0,0,1)
    Vector3 v(0, 1, 0);
    Vector3 r = R * v;
    REQUIRE(r.get_x() == Catch::Approx(0).margin(1e-5));
    REQUIRE(r.get_y() == Catch::Approx(0).margin(1e-5));
    REQUIRE(r.get_z() == Catch::Approx(1).margin(1e-5));
}

TEST_CASE("rotacion_y con 90 grados transforma correctamente", "[matriz]")
{
    const float angulo = std::acos(0.0f);
    Matriz4x4 R = Matriz4x4::rotacion_y(angulo);
    REQUIRE(R.getElemento(0, 0) == Catch::Approx(0).margin(1e-5));
    REQUIRE(R.getElemento(0, 2) == Catch::Approx(-1).margin(1e-5));
    REQUIRE(R.getElemento(2, 0) == Catch::Approx(1).margin(1e-5));
    REQUIRE(R.getElemento(2, 2) == Catch::Approx(0).margin(1e-5));
    // Eje Y no afectado
    REQUIRE(R.getElemento(1, 1) == Catch::Approx(1));
}

TEST_CASE("rotacion_z con 90 grados transforma correctamente", "[matriz]")
{
    const float angulo = std::acos(0.0f);
    Matriz4x4 R = Matriz4x4::rotacion_z(angulo);
    REQUIRE(R.getElemento(0, 0) == Catch::Approx(0).margin(1e-5));
    REQUIRE(R.getElemento(0, 1) == Catch::Approx(-1).margin(1e-5));
    REQUIRE(R.getElemento(1, 0) == Catch::Approx(1).margin(1e-5));
    REQUIRE(R.getElemento(1, 1) == Catch::Approx(0).margin(1e-5));
    // Eje Z no afectado
    REQUIRE(R.getElemento(2, 2) == Catch::Approx(1));
}

TEST_CASE("rotaciones son ortogonales: R * R^T = I", "[matriz]")
{
    const float angulo = 0.7f;
    Matriz4x4 R = Matriz4x4::rotacion_z(angulo);
    Matriz4x4 Rt; // transponer
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            Rt.setElemento(i, j, R.getElemento(j, i));
    Matriz4x4 I = R * Rt;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            REQUIRE(I.getElemento(i, j) == Catch::Approx(i == j ? 1.0f : 0.0f).margin(1e-5));
}

// ---------------------------------------------------------------------------
// lookAt
// ---------------------------------------------------------------------------

TEST_CASE("lookAt desde el origen mirando a -Z produce la identidad", "[matriz]")
{
    Camara cam;
    cam.eye    = Vector3(0, 0, 0);
    cam.target = Vector3(0, 0, -1);
    cam.up     = Vector3(0, 1, 0);

    Matriz4x4 M = Matriz4x4::lookAt(cam);
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            REQUIRE(M.getElemento(i, j) == Catch::Approx(i == j ? 1.0f : 0.0f).margin(1e-5));
}

TEST_CASE("lookAt con camara desplazada traslada en la ultima columna", "[matriz]")
{
    Camara cam;
    cam.eye    = Vector3(5, 0, 0);
    cam.target = Vector3(5, 0, -1);
    cam.up     = Vector3(0, 1, 0);

    Matriz4x4 M = Matriz4x4::lookAt(cam);
    // Fila 0: (1, 0, 0, -5)
    REQUIRE(M.getElemento(0, 0) == Catch::Approx(1).margin(1e-5));
    REQUIRE(M.getElemento(0, 1) == Catch::Approx(0).margin(1e-5));
    REQUIRE(M.getElemento(0, 2) == Catch::Approx(0).margin(1e-5));
    REQUIRE(M.getElemento(0, 3) == Catch::Approx(-5).margin(1e-5));
    // Fila 1: (0, 1, 0, 0)
    REQUIRE(M.getElemento(1, 0) == Catch::Approx(0).margin(1e-5));
    REQUIRE(M.getElemento(1, 1) == Catch::Approx(1).margin(1e-5));
    REQUIRE(M.getElemento(1, 3) == Catch::Approx(0).margin(1e-5));
    // Fila 3
    REQUIRE(M.getElemento(3, 0) == Catch::Approx(0));
    REQUIRE(M.getElemento(3, 3) == Catch::Approx(1));
}

// ---------------------------------------------------------------------------
// crearOrtografica
// ---------------------------------------------------------------------------

TEST_CASE("crearOrtografica calcula los valores de la matriz", "[matriz]")
{
    Matematicas::proyeccionOrtografica p;
    p.izquierda = -1; p.derecha = 1;
    p.abajo     = -1; p.arriba  = 1;
    p.cerca     =  1; p.lejos   = 100;

    auto M = Matriz4x4::crearOrtografica(p);
    REQUIRE(M.has_value());

    REQUIRE(M->getElemento(0, 0) == Catch::Approx(1.0f));
    REQUIRE(M->getElemento(1, 1) == Catch::Approx(1.0f));
    REQUIRE(M->getElemento(2, 2) == Catch::Approx(-2.0f / 99.0f));
    REQUIRE(M->getElemento(0, 3) == Catch::Approx(0.0f));
    REQUIRE(M->getElemento(1, 3) == Catch::Approx(0.0f));
    REQUIRE(M->getElemento(2, 3) == Catch::Approx(-101.0f / 99.0f));
    REQUIRE(M->getElemento(3, 3) == Catch::Approx(1.0f));
}

TEST_CASE("crearOrtografica rechaza planos iguales", "[matriz]")
{
    Matematicas::proyeccionOrtografica p;
    p.izquierda = -1; p.derecha = 1;
    p.abajo     = -1; p.arriba  = 1;
    p.cerca     =  1; p.lejos   = 100;

    p.derecha = p.izquierda;
    REQUIRE_FALSE(Matriz4x4::crearOrtografica(p).has_value());
}

TEST_CASE("crearOrtografica rechaza planos verticales iguales", "[matriz]")
{
    Matematicas::proyeccionOrtografica p;
    p.izquierda = -1; p.derecha = 1;
    p.abajo     = -1; p.arriba  = 1;
    p.cerca     =  1; p.lejos   = 100;

    p.arriba = p.abajo;
    REQUIRE_FALSE(Matriz4x4::crearOrtografica(p).has_value());
}

TEST_CASE("crearOrtografica rechaza planos de profundidad iguales", "[matriz]")
{
    Matematicas::proyeccionOrtografica p;
    p.izquierda = -1; p.derecha = 1;
    p.abajo     = -1; p.arriba  = 1;
    p.cerca     =  1; p.lejos   = 100;

    p.lejos = p.cerca;
    REQUIRE_FALSE(Matriz4x4::crearOrtografica(p).has_value());
}