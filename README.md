# Image Filtering Project – Serial & Parallel Implementations

This project implements image filtering operations using both **serial** and **parallel** approaches in C++.  
It applies different convolution masks (blur, sharpen, and edge detection) to a grayscale image.

The project includes:
- A **serial version**: `apply_filter.cpp`
- A **parallel version**: `papply_filter.cpp`
- Several convolution masks
- Input and output image text files
- A Makefile for easy compilation

---

## 📂 Project Structure

HW3/
│── apply_filter.cpp # Serial filtering implementation
│── papply_filter.cpp # Parallel filtering implementation
│── mask_blur.txt # Blur convolution kernel
│── mask_edge.txt # Edge detection convolution kernel
│── mask_sharpen.txt # Sharpen convolution kernel
│── oimage.txt # Output image (example result)
│── report.txt # Assignment report
│── Makefile # Build rules

---

## 🧠 How It Works

### 1. **Input**
The program reads:
- A grayscale image from standard input or a provided text file  
- A convolution mask (kernel), such as:
  - Blur  
  - Sharpen  
  - Edge detection  

### 2. **Processing**
Both programs perform 2D convolution:
- The **serial version** uses simple nested loops.
- The **parallel version** splits the image across multiple threads to improve performance.

### 3. **Output**
- A filtered image saved into a text file (e.g., `oimage.txt`)

---

## 🛠️ Build Instructions

Run the following commands inside the `HW3` directory:

### **Build serial version**
```bash`
make serial


Build parallel version:
make parallel

Build everything:
make

Clean build output:
make clean


▶️ Usage
Run serial filter:
./apply_filter < input_image.txt > output_image.txt

Run parallel filter:
./papply_filter < input_image.txt > output_image.txt

Run with a specific mask:
./apply_filter < mask_blur.txt
./apply_filter < mask_edge.txt
./apply_filter < mask_sharpen.txt
(Commands may vary slightly depending on how your program handles file I/O.)


📈 Performance
The parallel version improves performance by dividing the image into chunks processed concurrently.
For further analysis and results, see report.txt.

📄 Included Masks
Mask File	Description
mask_blur.txt	Smoothes the image
mask_edge.txt	Highlights edges
mask_sharpen.txt	Enhances image details


🚀 Notes
Ensure the input image is formatted as a matrix of grayscale integer values.
Output is stored in text format for easy analysis.
You may extend the project by adding:
More convolution masks
RGB (color) image support
Visualization or GUI
📜 License
This project is part of an academic assignment.
