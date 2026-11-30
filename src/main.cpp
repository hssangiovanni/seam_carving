#include "image.h"
#include <iostream>
#include <vector>
#include <cstdlib>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 4) {
        cerr << "Usage: " << argv[0]
             << " <columns_to_remove> <source_image> <output_filepath>\n";
        return 1;
    }

    int columns_to_remove = atoi(argv[1]);

    if (columns_to_remove <= 0) {
        cerr << "columns_to_remove must be a positive integer\n";
        return 1;
    }

    Image img(argv[2], 3);
    Image aux(argv[2], 3);

    double gaussian[9] = {
        1.0/16, 2.0/16, 1.0/16,
        2.0/16, 4.0/16, 2.0/16,
        1.0/16, 2.0/16, 1.0/16
    };

    // Preprocess the auxiliary image.
    aux.convolute(3, gaussian);
    aux.convolute(3, gaussian);
    aux.convolute(3, gaussian);
    aux.convolute(3, gaussian);
    aux.convolute(3, gaussian);
    aux.convolute(3, gaussian);

    aux.save("img/blurred.jpg");

    // Calculate energies from the auxiliary image.
    img.calculate_energy(aux.get_image_ptr());
    img.save_energy_map("img/energy.png");

    // Apply seam carving to the original image.
    img.apply_seam_carving(columns_to_remove);

    // Save the resulting image and energy map.
    img.save(argv[3]);

    return 0;
}