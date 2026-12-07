#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <cmath>

#include "modelo/Camara.h"
#include "controlador/Entrada.h"
#include "modelo/Vector3.h"

// π/2 con precisión de float (1.57f no es suficientemente exacto)
static constexpr float PI_MEDIO = 1.57079632679f;

// ---------------------------------------------------------------------------
// Movimiento Vertical (y su Clamp)
// ---------------------------------------------------------------------------

TEST_CASE("Camara: update sin entrada no modifica el estado", "[camara]")
{
    Camara c;
    c.anguloV = 0.5f; c.anguloH = 0.5f; c.distancia = 5.0f;
    c.velocidadMovimiento = 2.0f;

    Entrada neutra; // vertical = 0, horizontal = 0, zoom = 0
    c.update(1.0f / 60.0f, neutra);

    REQUIRE(c.anguloV == Catch::Approx(0.5f));
    REQUIRE(c.anguloH == Catch::Approx(0.5f));
    REQUIRE(c.distancia == Catch::Approx(5.0f));
}

TEST_CASE("Camara: update vertical hacia arriba incrementa anguloV", "[camara]")
{
    Camara c;
    c.anguloV = 0.0f;
    c.velocidadMovimiento = 2.0f;

    Entrada arriba(1.f, 0.f, 0.f); // (vertical, horizontal, zoom)
    c.update(0.5f, arriba);        // 0.5 * 2 = 1.0, por debajo del clamp de 1.57

    REQUIRE(c.anguloV == Catch::Approx(1.0f).margin(1e-5));
}

TEST_CASE("Camara: update vertical no supera el limite superior 1.57", "[camara][borde]")
{
    Camara c;
    c.anguloV = 0.0f;
    c.velocidadMovimiento = 2.0f;

    Entrada arriba(1.f, 0.f, 0.f);
    for (int i = 0; i < 100; ++i)
    {
        c.update(1.0f / 60.0f, arriba);
    }

    REQUIRE(c.anguloV == Catch::Approx(1.57f));
}

TEST_CASE("Camara: update vertical no baja del limite inferior -1.57", "[camara][borde]")
{
    Camara c;
    c.anguloV = 0.0f;
    c.velocidadMovimiento = 2.0f;

    Entrada abajo(-1.f, 0.f, 0.f);
    for (int i = 0; i < 100; ++i)
    {
        c.update(1.0f / 60.0f, abajo);
    }

    REQUIRE(c.anguloV == Catch::Approx(-1.57f));
}

// ---------------------------------------------------------------------------
// Movimiento Horizontal
// ---------------------------------------------------------------------------

TEST_CASE("Camara: update horizontal incrementa y decrementa anguloH", "[camara]")
{
    Camara c;
    c.anguloH = 0.0f;
    c.velocidadMovimiento = 2.0f;

    Entrada derecha(0.f, 1.f, 0.f);
    Entrada izquierda(0.f, -1.f, 0.f);

    c.update(1.0f, derecha);
    REQUIRE(c.anguloH == Catch::Approx(2.0f));

    c.update(1.0f, izquierda);
    REQUIRE(c.anguloH == Catch::Approx(0.0f).margin(1e-5));
}

TEST_CASE("Camara: update horizontal no tiene limites (puede dar vueltas)", "[camara][borde]")
{
    Camara c;
    c.anguloH = 0.0f;
    c.velocidadMovimiento = 1.0f;

    Entrada derecha(0.f, 1.f, 0.f);
    // 10 segundos -> 10 radianes (más de 2*pi)
    for (int i = 0; i < 10; ++i)
    {
        c.update(1.0f, derecha);
    }

    REQUIRE(c.anguloH == Catch::Approx(10.0f));
}

// ---------------------------------------------------------------------------
// Zoom (Distancia)
// ---------------------------------------------------------------------------

TEST_CASE("Camara: update zoom positivo aumenta la distancia", "[camara]")
{
    Camara c;
    c.distancia = 5.0f;
    c.velocidadMovimiento = 2.0f;

    Entrada alejar(0.f, 0.f, 1.f);
    c.update(1.0f, alejar);

    REQUIRE(c.distancia == Catch::Approx(7.0f));
}

TEST_CASE("Camara: update zoom negativo reduce la distancia", "[camara]")
{
    Camara c;
    c.distancia = 5.0f;
    c.velocidadMovimiento = 2.0f;

    Entrada acercar(0.f, 0.f, -1.f);
    c.update(1.0f, acercar);

    REQUIRE(c.distancia == Catch::Approx(3.0f));
}

TEST_CASE("Camara: update zoom negativo no permite acercarse mas de 0.5", "[camara][borde]")
{
    Camara c;
    c.distancia = 1.0f;
    c.velocidadMovimiento = 2.0f;

    Entrada acercar(0.f, 0.f, -1.f);

    for (int i = 0; i < 100; ++i)
    {
        c.update(1.0f / 60.0f, acercar);
    }

    REQUIRE(c.distancia == Catch::Approx(0.5f));
}

// ---------------------------------------------------------------------------
// updateEye (Coordenadas Esféricas a Cartesianas)
// ---------------------------------------------------------------------------

TEST_CASE("Camara: updateEye en el origen de angulos apunta al eje Z", "[camara]")
{
    Camara c;
    c.anguloV = 0.0f;
    c.anguloH = 0.0f;
    c.distancia = 5.0f;

    c.updateEye();

    REQUIRE(c.eye.get_x() == Catch::Approx(0.0f).margin(1e-5));
    REQUIRE(c.eye.get_y() == Catch::Approx(0.0f).margin(1e-5));
    REQUIRE(c.eye.get_z() == Catch::Approx(5.0f).margin(1e-5));
}

TEST_CASE("Camara: updateEye en el polo superior apunta al eje Y", "[camara]")
{
    Camara c;
    c.anguloV = PI_MEDIO;
    c.anguloH = 0.0f;
    c.distancia = 5.0f;

    c.updateEye();

    REQUIRE(c.eye.get_x() == Catch::Approx(0.0f).margin(1e-4));
    REQUIRE(c.eye.get_y() == Catch::Approx(5.0f).margin(1e-4));
    REQUIRE(c.eye.get_z() == Catch::Approx(0.0f).margin(1e-4));
}

TEST_CASE("Camara: updateEye rotado 90 grados en horizontal apunta al eje X", "[camara]")
{
    Camara c;
    c.anguloV = 0.0f;
    c.anguloH = PI_MEDIO;
    c.distancia = 5.0f;

    c.updateEye();

    REQUIRE(c.eye.get_x() == Catch::Approx(5.0f).margin(1e-4));
    REQUIRE(c.eye.get_y() == Catch::Approx(0.0f).margin(1e-4));
    REQUIRE(c.eye.get_z() == Catch::Approx(0.0f).margin(1e-4));
}