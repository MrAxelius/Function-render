#include <catch2/catch_test_macros.hpp>

#include "modelo/Camara.h"
#include "controlador/Entrada.h"

TEST_CASE("Camara: anguloV no baja de -1.57 al orbitar", "[camara]")
{
    Camara c;
    c.anguloH = 0.f; c.anguloV = 0.f; c.distancia = 5.f;
    c.target = {0, 0, 0}; c.up = {0, 1, 0};
    c.velocidadMovimiento = 2.f;

    Entrada abajo(-1.f, 0.f, 0.f);   // vertical, horizontal, zoom
    for (int i = 0; i < 1000; ++i)
        c.update(1.f / 60.f, abajo);

    REQUIRE(c.anguloV >= -1.57f);    // fallará hoy: es el bug del clamp
}