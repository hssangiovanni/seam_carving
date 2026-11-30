#ifndef IMAGE_H
#define IMAGE_H

#include <string>
#include <vector>

class Image {
private:
    int width;
    int height;
    int n_channels;

    int* image_ptr;

    // One energy value per pixel
    std::vector<double> energy_map;
    // Optional owned pixel matrix used to calculate energy.
    std::vector<int> energy_pixels;

    void _convert_to_single_channel();

    double _apply_kernel_to_pixel( int x, int y, int channel, int kernel_size, const double* kernel, const int* pixels = nullptr) const;

    // Seam carving auxiliary methods
    double _shortest_path(int x, int y, std::vector<std::vector<double>>& M) const;

    void _remove_vertical_seam(const std::vector<int>& seam);

    std::vector<unsigned char> _fix_pixel_values() const;

    struct GifRecording;

    void _write_gif_frame(
        GifRecording& gif,
        int canvas_width,
        int canvas_height,
        const std::vector<int>& seam,
        int frame_delay
    ) const;

public:
    Image(std::string filepath, int required_channels = 3);

    // Prevent unsafe shallow copies
    Image(const Image&) = delete;
    Image& operator=(const Image&) = delete;

    int get_width() const;
    int get_height() const;
    int get_channels() const;

    int* get_image_ptr();
    const int* get_image_ptr() const;

    void displayInfo() const;

    void convert_to_gray_scale();

    void adjust_contrast(double contrast);

    void apply_power_to_all_pixels(double power);

    void convolute(int kernel_size, const double* kernel);

    // Energy map operations
    void calculate_energy(const int* pixels = nullptr);

    double _calculate_pixel_energy(int x, int y, const int* pixels = nullptr) const;

    void _update_energy_map(const std::vector<int>& seam);

    const std::vector<double>& get_energy_map() const;

    double get_pixel_energy(int x, int y);

    void save_energy_map(const std::string& filepath) const;

    void apply_seam_carving(int n);

    void zoom_in(int sx, int sy);
    void zoom_out(int sx, int sy);

    void rotate_90(bool clockwise = true);

    void save(std::string filepath);

    ~Image();
};

#endif
