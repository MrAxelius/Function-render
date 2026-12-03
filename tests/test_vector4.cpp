#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <array>
#include <cmath>

#include "modelo/Vector4.h"
#include "modelo/Vector3.h"

// ---------------------------------------------------------------------------
// Constructores
// ---------------------------------------------------------------------------

TEST_CASE("Constructor con cuatro floats asigna cada componente", "[vector4]")
{
    Vector4 v(1.0f, -2.0f, 3.5f, 4.0f);
    REQUIRE(v.get_x() == Catch::Approx(1.0f));
    REQUIRE(v.get_y() == Catch::Approx(-2.0f));
    REQUIRE(v.get_z() == Catch::Approx(3.5f));
    REQUIRE(v.get_w() == Catch::Approx(4.0f));
}

TEST_CASE("Constructor desde Vector3 copia x, y, z", "[vector4]")
{
    Vector3 v3(1.5f, -2.0f, 3.25f);
    Vector4 v4(v3);
    REQUIRE(v4.get_x() == Catch::Approx(1.5f));
    REQUIRE(v4.get_y() == Catch::Approx(-2.0f));
    REQUIRE(v4.get_z() == Catch::Approx(3.25f));
}

TEST_CASE("Constructor desde Vector3 deja w en 1 (punto homogeneo)", "[vector4]")
{
    // NOTA: este test falla (o es comportamiento indefinido) si w no se
    // inicializa en el constructor ni con un valor por defecto en el .h
    Vector3 v3(1, 2, 3);
    Vector4 v4(v3);
    REQUIRE(v4.get_w() == Catch::Approx(1.0f));
}

TEST_CASE("Constructor desde std::array coloca los valores en orden x, y, z, w", "[vector4]")
{
    std::array<float, 4> vals = {1.0f, 2.0f, 3.0f, 4.0f};
    Vector4 v(vals);
    REQUIRE(v.get_x() == Catch::Approx(1.0f));
    REQUIRE(v.get_y() == Catch::Approx(2.0f));
    REQUIRE(v.get_z() == Catch::Approx(3.0f));
    REQUIRE(v.get_w() == Catch::Approx(4.0f));
}

// ---------------------------------------------------------------------------
// toVector3
// ---------------------------------------------------------------------------

TEST_CASE("toVector3 con w = 1 no modifica las componentes", "[vector4]")
{
    Vector4 v(2.0f, 4.0f, 6.0f, 1.0f);
    Vector3 r = v.toVector3();
    REQUIRE(r.get_x() == Catch::Approx(2.0f));
    REQUIRE(r.get_y() == Catch::Approx(4.0f));
    REQUIRE(r.get_z() == Catch::Approx(6.0f));
}

TEST_CASE("toVector3 con w = 0 no divide (direccion)", "[vector4]")
{
    Vector4 v(2.0f, 4.0f, 6.0f, 0.0f);
    Vector3 r = v.toVector3();
    REQUIRE(r.get_x() == Catch::Approx(2.0f));
    REQUIRE(r.get_y() == Catch::Approx(4.0f));
    REQUIRE(r.get_z() == Catch::Approx(6.0f));
}

TEST_CASE("toVector3 divide por w cuando no es 0 ni 1", "[vector4]")
{
    Vector4 v(2.0f, 4.0f, 8.0f, 2.0f);
    Vector3 r = v.toVector3();
    REQUIRE(r.get_x() == Catch::Approx(1.0f));
    REQUIRE(r.get_y() == Catch::Approx(2.0f));
    REQUIRE(r.get_z() == Catch::Approx(4.0f));
}

TEST_CASE("toVector3 divide correctamente con w negativo", "[vector4]")
{
    Vector4 v(2.0f, -4.0f, 6.0f, -2.0f);
    Vector3 r = v.toVector3();
    REQUIRE(r.get_x() == Catch::Approx(-1.0f));
    REQUIRE(r.get_y() == Catch::Approx(2.0f));
    REQUIRE(r.get_z() == Catch::Approx(-3.0f));
}

TEST_CASE("toVector3 trata w casi 1 como 1 (tolerancia en flotantes)", "[vector4]")
{
    Vector4 v(2.0f, 4.0f, 6.0f, 1.0f + 1e-7f);
    Vector3 r = v.toVector3();
    REQUIRE(r.get_x() == Catch::Approx(2.0f).margin(1e-5));
    REQUIRE(r.get_y() == Catch::Approx(4.0f).margin(1e-5));
    REQUIRE(r.get_z() == Catch::Approx(6.0f).margin(1e-5));
}

// ---------------------------------------------------------------------------
// Multiplicacion por escalar
// ---------------------------------------------------------------------------

TEST_CASE("Multiplicar por un escalar multiplica las cuatro componentes", "[vector4]")
{
    Vector4 v(1.0f, 2.0f, 3.0f, 4.0f);
    Vector4 r = v * 2.0f;
    REQUIRE(r.get_x() == Catch::Approx(2.0f));
    REQUIRE(r.get_y() == Catch::Approx(4.0f));
    REQUIRE(r.get_z() == Catch::Approx(6.0f));
    REQUIRE(r.get_w() == Catch::Approx(8.0f));
}

TEST_CASE("Multiplicar por 1 no cambia el vector", "[vector4]")
{
    Vector4 v(1.0f, -2.0f, 3.0f, -4.0f);
    Vector4 r = v * 1.0f;
    REQUIRE(r.get_x() == Catch::Approx(1.0f));
    REQUIRE(r.get_y() == Catch::Approx(-2.0f));
    REQUIRE(r.get_z() == Catch::Approx(3.0f));
    REQUIRE(r.get_w() == Catch::Approx(-4.0f));
}

TEST_CASE("Multiplicar por 0 anula todas las componentes", "[vector4]")
{
    Vector4 v(1.0f, -2.0f, 3.0f, -4.0f);
    Vector4 r = v * 0.0f;
    REQUIRE(r.get_x() == Catch::Approx(0.0f));
    REQUIRE(r.get_y() == Catch::Approx(0.0f));
    REQUIRE(r.get_z() == Catch::Approx(0.0f));
    REQUIRE(r.get_w() == Catch::Approx(0.0f));
}

TEST_CASE("Multiplicar por un escalar negativo invierte el signo", "[vector4]")
{
    Vector4 v(1.0f, -2.0f, 3.0f, -4.0f);
    Vector4 r = v * -2.0f;
    REQUIRE(r.get_x() == Catch::Approx(-2.0f));
    REQUIRE(r.get_y() == Catch::Approx(4.0f));
    REQUIRE(r.get_z() == Catch::Approx(-6.0f));
    REQUIRE(r.get_w() == Catch::Approx(8.0f));
}

TEST_CASE("Multiplicar por escalar no modifica el vector original", "[vector4]")
{
    Vector4 v(1.0f, 2.0f, 3.0f, 4.0f);
    Vector4 r = v * 5.0f;
    (void)r;
    REQUIRE(v.get_x() == Catch::Approx(1.0f));
    REQUIRE(v.get_y() == Catch::Approx(2.0f));
    REQUIRE(v.get_z() == Catch::Approx(3.0f));
    REQUIRE(v.get_w() == Catch::Approx(4.0f));
}

// ---------------------------------------------------------------------------
// toArray
// ---------------------------------------------------------------------------

TEST_CASE("toArray devuelve las componentes en orden x, y, z, w", "[vector4]")
{
    Vector4 v(1.0f, 2.0f, 3.0f, 4.0f);
    std::array<float, 4> a = v.toArray();
    REQUIRE(a[0] == Catch::Approx(1.0f));
    REQUIRE(a[1] == Catch::Approx(2.0f));
    REQUIRE(a[2] == Catch::Approx(3.0f));
    REQUIRE(a[3] == Catch::Approx(4.0f));
}

TEST_CASE("toArray y el constructor desde array son inversos", "[vector4]")
{
    std::array<float, 4> original = {-1.5f, 0.0f, 7.25f, 2.0f};
    Vector4 v(original);
    std::array<float, 4> resultado = v.toArray();
    for (int i = 0; i < 4; ++i)
        REQUIRE(resultado[i] == Catch::Approx(original[i]));
}

// ---------------------------------------------------------------------------
// componentesEscaladas
// ---------------------------------------------------------------------------

TEST_CASE("componentesEscaladas devuelve la suma de las componentes por el multiplo", "[vector4]")
{
    Vector4 v(1.0f, 2.0f, 3.0f, 4.0f);
    // (1 + 2 + 3 + 4) * 2 = 20
    REQUIRE(v.componentesEscaladas(2.0f) == Catch::Approx(20.0f));
}

TEST_CASE("componentesEscaladas con multiplo 1 es la suma de componentes", "[vector4]")
{
    Vector4 v(1.0f, -2.0f, 3.0f, 0.5f);
    REQUIRE(v.componentesEscaladas(1.0f) == Catch::Approx(2.5f));
}

TEST_CASE("componentesEscaladas con multiplo 0 devuelve 0", "[vector4]")
{
    Vector4 v(1.0f, 2.0f, 3.0f, 4.0f);
    REQUIRE(v.componentesEscaladas(0.0f) == Catch::Approx(0.0f));
}

TEST_CASE("componentesEscaladas con multiplo negativo invierte el signo de la suma", "[vector4]")
{
    Vector4 v(1.0f, 2.0f, 3.0f, 4.0f);
    REQUIRE(v.componentesEscaladas(-1.0f) == Catch::Approx(-10.0f));
}

TEST_CASE("componentesEscaladas con componentes que se cancelan devuelve 0", "[vector4]")
{
    Vector4 v(1.0f, -1.0f, 2.0f, -2.0f);
    REQUIRE(v.componentesEscaladas(3.0f) == Catch::Approx(0.0f).margin(1e-5));
}