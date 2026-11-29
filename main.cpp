#include "sim.hpp"
#include <exception>
#include <getopt.h>
#include <iostream>

int main(int argc, char* argv[]) {
    bool show_help = false;
    bool quiet = false;
    uint64_t timeout = 100000;
    const option long_options[] = {
        {"help", no_argument, nullptr, 'h'},
        {"quiet", no_argument, nullptr, 'q'},
        {"timeout", required_argument, nullptr, 'T'},
        {nullptr, 0, nullptr, 0}
    };

    int option;
    while ((option = getopt_long(argc, argv, "hqT:", long_options, nullptr)) != -1) {
        switch (option) {
        case 'h':
            show_help = true;
            break;
        case 'q':
            quiet = true;
            break;
        case 'T':
            timeout = std::stoull(optarg);
            break;
        default:
            return 1;
        }
    }

    if (show_help) {
        std::cout << "Usage: molek-simlatz [OPTIONS] FILE...\n"
            << "Options:\n"
            << "  -h, --help     Show this help and exit\n"
            << "  -q, --quiet    Reduce status output\n"
            << "  -T, --timeout  Set the simulation timeout (default 100000)\n";
        return 0;
    }

    if (optind >= argc) {
        std::cout << "Provide a file" << std::endl;
        return 1;
    }

    int exit_code = 0;
    for (int i = optind; i < argc; ++i) {
        const char* filename = argv[i];
        if (argc - optind > 1) {
            std::cout << filename << std::endl;
        }
        try {
            sim_state sim = sim_state::from_solution_file(filename);
            try {
                sim.simulate(timeout);
                if (sim.get_output_count() >= 120) {
                    if (!quiet) {
                        std::cout << "120th output at cycle " << sim.get_cycles() << std::endl;
                        std::cout << "Disclaimer: No full collision detection" << std::endl;
                    }
                    std::cout << sim.get_cycles() << "/" << (int)sim.metric_parts << "/" << (int)sim.metric_instrs << std::endl;
                } else {
                    int outputs = sim.get_output_count();
                    std::cout << "Timeout (cycle " << timeout << " reached with "
                        << outputs << (outputs == 1 ? " output)" : " outputs)") << std::endl;
                    std::cout << "?/" << (int)sim.metric_parts << "/" << (int)sim.metric_instrs << std::endl;
                }
            } catch (const std::exception &e) {
                std::cerr << "Sim error at cycle " << sim.get_cycles() << ": " << e.what() << std::endl;
                std::cout << "?/" << (int)sim.metric_parts << "/" << (int)sim.metric_instrs << std::endl;
                exit_code = 1;
            }
        } catch (const std::exception& e) {
            std::cerr << "Error when parsing solution file: " << e.what() << std::endl;
            exit_code = 1;
        }
    }
    return exit_code;
}
