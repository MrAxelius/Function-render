#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "modelo/Vector3.h"

TEST_CASE("Vector3 normalizar da magnitud 1", "[vector3]")
{
    Vector3 v(3.f, 4.f, 0.f);
    REQUIRE_THAT(v.normalizar().magnitud(),
                 Catch::Matchers::WithinAbs(1.0, 1e-6));
}

TEST_CASE("Vector3 normalizar con vector cero lanza", "[vector3]")
{
    REQUIRE_THROWS_AS(Vector3(0.f, 0.f, 0.f).normalizar(), std::invalid_argument);
}
