// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// get the benchmark library
#include <benchmark/benchmark.h>

// get the mito differential operators
#include <mito/operators.h>


// cartesian coordinate system in 2D
using coordinate_system_t = mito::geometry::cartesian<2>;
// the type of coordinates
using coordinates_t = coordinate_system_t::coordinates_t;

// the {x} function in 2D
constexpr auto x0 = coordinate_system_t::x;
// the {y} function in 2D
constexpr auto x1 = coordinate_system_t::y;

auto
random_coordinate()
{
    // seed the random number generator
    std::srand(time(0));
    // a truly random number
    auto rand_num = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
    // a point in 2D space
    return mito::geometry::coordinates<coordinates_t>({ rand_num, rand_num });
}


auto
laplacian_baseline(const coordinates_t & x)
{
    // evaluate the laplacian at {x}
    auto result =
        12 * x[0] * x[0] * x[1] * x[1] * x[1] * x[1] + 12 * x[1] * x[1] * x[0] * x[0] * x[0] * x[0];

    // all done
    return result;
}


auto
laplacian_mito(const coordinates_t & x)
{

    // a scalar field
    constexpr auto f = mito::functions::pow<4>(x0 * x1);

    // the gradient of {f}
    constexpr auto gradient = mito::operators::gradient(f);

    // the laplacian (divergence of gradient)
    constexpr auto laplacian = mito::operators::divergence(gradient);

    // evaluate the laplacian at {x}
    auto result = laplacian(x);

    // all done
    return result;
}


static void
LaplacianBaseline(benchmark::State & state)
{
    // generate a set of random coordinates
    auto x = random_coordinate();

    // repeat the operation sufficient number of times
    for (auto _ : state) {
        benchmark::DoNotOptimize(laplacian_baseline(x));
    }
}

static void
LaplacianMito(benchmark::State & state)
{
    // generate a set of random coordinates
    auto x = random_coordinate();

    // repeat the operation sufficient number of times
    for (auto _ : state) {
        benchmark::DoNotOptimize(laplacian_mito(x));
    }
}


// run benchmark for laplacian calculation (baeline)
BENCHMARK(LaplacianBaseline);
// run benchmark for laplacian calculation (mito)
BENCHMARK(LaplacianMito);


// run all benchmarks
BENCHMARK_MAIN();


// end of file
