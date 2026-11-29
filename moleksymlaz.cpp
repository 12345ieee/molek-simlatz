#include "moleksymlaz.h"
#include "sim.hpp"

#include <exception>
#include <memory>
#include <new>
#include <string>

struct moleksymlaz {
    std::unique_ptr<sim_state> state;
    std::string error{};
};

extern "C" {

moleksymlaz* moleksymlaz_create(const char* solution, size_t length) {
    moleksymlaz* sim = new (std::nothrow) moleksymlaz;
    if (!sim) {
        return nullptr;
    }

    if (!solution || length == 0) {
        sim->error = "Solution data must not be null or empty";
        return sim;
    }

    try {
        sim->state = std::make_unique<sim_state>(sim_state::from_data(solution, length));
    } catch (const std::exception& e) {
        sim->error = e.what();
    }
    return sim;
}

void moleksymlaz_destroy(moleksymlaz* sim) {
    delete sim;
}

bool moleksymlaz_simulate(moleksymlaz* sim, uint32_t cycle_limit) {
    if (!sim) {
        return false;
    }
    if (!sim->state) {
        return false;
    }
    if (cycle_limit == 0) {
        sim-> error = "Cycle limit must be positive";
        return false;
    }
    sim->error.clear();
    try {
        sim->state->simulate(cycle_limit);
    } catch (const std::exception& e) {
        sim->error = e.what();
        return false;
    }
    if (sim->state->get_output_count() < 120) {
        sim->error = "Timeout (cycle " + std::to_string(cycle_limit) + ") reached";
        return false;
    }
    return true;
}

uint64_t moleksymlaz_get_cycles(const moleksymlaz* sim) {
    return sim->state->get_cycles();
}

uint8_t moleksymlaz_get_modules(const moleksymlaz* sim) {
    return sim->state->metric_parts;
}

uint8_t moleksymlaz_get_symbols(const moleksymlaz* sim) {
    return sim->state->metric_instrs;
}

const char* moleksymlaz_get_error(const moleksymlaz* sim) {
    return sim->error.c_str();
}
}
