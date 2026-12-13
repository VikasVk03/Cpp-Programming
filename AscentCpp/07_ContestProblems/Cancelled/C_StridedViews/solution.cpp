#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

template <class T>
class Grid {
public:
    Grid(std::size_t rows, std::size_t cols, const T& value = T{})
        : rows_(rows), cols_(cols), data_(rows * cols, value) {}

    [[nodiscard]] std::size_t rows() const noexcept { return rows_; }
    [[nodiscard]] std::size_t cols() const noexcept { return cols_; }

    T* data() noexcept { return data_.data(); }
    const T* data() const noexcept { return data_.data(); }

    T& operator()(std::size_t row, std::size_t col) {
        check(row, col);
        return data_[row * cols_ + col];
    }

    const T& operator()(std::size_t row, std::size_t col) const {
        check(row, col);
        return data_[row * cols_ + col];
    }

private:
    void check(std::size_t row, std::size_t col) const {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range{"Grid index out of range"};
        }
    }

    std::size_t rows_;
    std::size_t cols_;
    std::vector<T> data_;
};

enum class Axis { horizontal, vertical };

template <class T>
class GridView {
public:
    GridView(T* data, std::size_t rows, std::size_t cols,
             std::ptrdiff_t row_stride, std::ptrdiff_t col_stride)
        : data_{data}, rows_{rows}, cols_{cols},
          row_stride_{row_stride}, col_stride_{col_stride} {}

    [[nodiscard]] std::size_t rows() const noexcept { return rows_; }
    [[nodiscard]] std::size_t cols() const noexcept { return cols_; }

#if defined(__cpp_explicit_this_parameter) && __cpp_explicit_this_parameter >= 202110L
    decltype(auto) operator[](this auto&& self, std::size_t row, std::size_t col) {
        self.check(row, col);
        return *(self.data_ + static_cast<std::ptrdiff_t>(row) * self.row_stride_
                            + static_cast<std::ptrdiff_t>(col) * self.col_stride_);
    }
#else
    T& operator[](std::size_t row, std::size_t col) {
        check(row, col);
        return *(data_ + static_cast<std::ptrdiff_t>(row) * row_stride_
                       + static_cast<std::ptrdiff_t>(col) * col_stride_);
    }

    const T& operator[](std::size_t row, std::size_t col) const {
        check(row, col);
        return *(data_ + static_cast<std::ptrdiff_t>(row) * row_stride_
                       + static_cast<std::ptrdiff_t>(col) * col_stride_);
    }
#endif

    [[nodiscard]] GridView<T> transpose() const {
        return GridView<T>{data_, cols_, rows_, col_stride_, row_stride_};
    }

    [[nodiscard]] GridView<T> submatrix(
        std::size_t row, std::size_t col,
        std::size_t height, std::size_t width) const {
        if (row > rows_ || height > rows_ - row ||
            col > cols_ || width > cols_ - col) {
            throw std::out_of_range{"Submatrix out of range"};
        }
        if (height == 0 || width == 0) {
            return GridView<T>{data_, height, width, row_stride_, col_stride_};
        }
        T* new_data = data_ + static_cast<std::ptrdiff_t>(row) * row_stride_
                            + static_cast<std::ptrdiff_t>(col) * col_stride_;
        return GridView<T>{new_data, height, width, row_stride_, col_stride_};
    }

    [[nodiscard]] GridView<T> flip(Axis axis) const {
        if (rows_ == 0 || cols_ == 0) {
            return *this;
        }
        if (axis == Axis::vertical) {
            T* new_data = data_ + static_cast<std::ptrdiff_t>(rows_ - 1) * row_stride_;
            return GridView<T>{new_data, rows_, cols_, -row_stride_, col_stride_};
        } else {
            T* new_data = data_ + static_cast<std::ptrdiff_t>(cols_ - 1) * col_stride_;
            return GridView<T>{new_data, rows_, cols_, row_stride_, -col_stride_};
        }
    }

private:
    void check(std::size_t row, std::size_t col) const {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range{"GridView index out of range"};
        }
    }

    T* data_{nullptr};
    std::size_t rows_{0};
    std::size_t cols_{0};
    std::ptrdiff_t row_stride_{0};
    std::ptrdiff_t col_stride_{0};
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t R = 0, C = 0;
    int Q = 0;
    if (!(std::cin >> R >> C >> Q)) return 0;

    Grid<int> grid{R, C};
    for (std::size_t r = 0; r < R; ++r) {
        for (std::size_t c = 0; c < C; ++c) {
            int val = 0;
            std::cin >> val;
            grid(r, c) = val;
        }
    }

    GridView<int> view{grid.data(), R, C, static_cast<std::ptrdiff_t>(C), 1};

    for (int q = 0; q < Q; ++q) {
        std::string cmd;
        std::cin >> cmd;
        if (cmd == "TRANSPOSE") {
            view = view.transpose();
        } else if (cmd == "SUBMATRIX") {
            std::size_t r = 0, c = 0, h = 0, w = 0;
            std::cin >> r >> c >> h >> w;
            view = view.submatrix(r, c, h, w);
        } else if (cmd == "FLIP") {
            char axis_char = ' ';
            std::cin >> axis_char;
            view = view.flip(axis_char == 'H' ? Axis::horizontal : Axis::vertical);
        } else if (cmd == "GET") {
            std::size_t r = 0, c = 0;
            std::cin >> r >> c;
            std::cout << view[r, c] << '\n';
        } else if (cmd == "SET") {
            std::size_t r = 0, c = 0;
            int val = 0;
            std::cin >> r >> c >> val;
            view[r, c] = val;
        }
    }

    std::cout << "VIEW " << view.rows() << ' ' << view.cols() << '\n';
    for (std::size_t r = 0; r < view.rows(); ++r) {
        for (std::size_t c = 0; c < view.cols(); ++c) {
            std::cout << view[r, c] << (c + 1 == view.cols() ? "" : " ");
        }
        std::cout << '\n';
    }

    std::cout << "GRID " << grid.rows() << ' ' << grid.cols() << '\n';
    for (std::size_t r = 0; r < grid.rows(); ++r) {
        for (std::size_t c = 0; c < grid.cols(); ++c) {
            std::cout << grid(r, c) << (c + 1 == grid.cols() ? "" : " ");
        }
        std::cout << '\n';
    }
    return 0;
}
