#include "image.h"
#include <iostream>
#include <cstdlib>
#include <exception>
#include <cmath>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 4 || argc > 7) {
        cerr << "Usage: " << argv[0]
             << " <columns_to_remove> <source_image> <output_filepath>"
             << " [energy_power] [mask_image] [mask_multiplier]\n";
        return 1;
    }

    try {
        int columns_to_remove = stoi(argv[1]);
        double power = argc >= 5 ? stod(argv[4]) : 2.0;
        Image img(argv[2], 3);
        // Image aux(argv[2], 3);

        if (columns_to_remove <= 0 || columns_to_remove >= img.get_width()) {
            cerr << "columns_to_remove must be positive and smaller than image width\n";
            return 1;
        }

        // aux.apply_power_to_all_pixels(2);
        // img.calculate_energy(aux.get_image_ptr());

        if (argc >= 6) {
            double mask_multiplier = argc >= 7 ? stod(argv[6]) : 1.0;
            img.set_energy_mask(argv[5], mask_multiplier);
        }

        img.calculate_energy();
        img.save_energy_map("img/energy.png");

        // img.apply_power_to_energy_map(power);
        // img.apply_power_to_energy_map(power);

        img.save_energy_map("img/energy_after_mask.png");

        img.apply_seam_carving(columns_to_remove);
        img.save(argv[3]);
    } catch (const exception& e) {
        cerr << "ERROR: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
