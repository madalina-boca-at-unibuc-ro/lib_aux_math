#include <algorithm>
#include <complex>
#include <cstddef>
#include <type_traits>
#include <vector>

namespace avm {

// ----------  1D linspace ----------
inline std::vector<double> linspace(double a, double b, std::size_t n) {
  std::vector<double> v(n);
  if (n == 0) {
    return v;
  }
  if (n == 1) {
    v[0] = 0.5 * (a + b);
    return v;
  }
  const double h = (b - a) / static_cast<double>(n - 1);
  for (std::size_t i = 0; i < n; ++i)
    v[i] = a + h * static_cast<double>(i);
  return v;
}

// Optional: return both axes at once
struct Axes2D {
  std::vector<double> x, y;
};
inline Axes2D linspace2d(double ax, double bx, std::size_t nx, double ay,
                         double by, std::size_t ny) {
  return {linspace(ax, bx, nx), linspace(ay, by, ny)};
}

// ----------  2D matrix (row-major) ----------
template <class T> struct Matrix2D {
  std::size_t rows = 0, cols = 0;
  std::vector<T> data;

  Matrix2D() = default;
  Matrix2D(std::size_t r, std::size_t c, const T &init = T())
      : rows(r), cols(c), data(r * c, init) {}

  // (i,j) = (row, col) = (y, x)
  inline T &operator()(std::size_t i, std::size_t j) noexcept {
    return data[i * cols + j];
  }
  inline const T &operator()(std::size_t i, std::size_t j) const noexcept {
    return data[i * cols + j];
  }

  inline T *row_data(std::size_t i) noexcept { return data.data() + i * cols; }
  inline const T *row_data(std::size_t i) const noexcept {
    return data.data() + i * cols;
  }
  inline std::size_t size() const noexcept { return data.size(); }
  inline bool empty() const noexcept { return data.empty(); }
  inline void fill(const T &v) { std::fill(data.begin(), data.end(), v); }
};

// ----------  Evaluate f(x,y) on a grid ----------
template <class F>
auto evaluate_on_grid(const std::vector<double> &xs,
                      const std::vector<double> &ys, F &&f)
    -> Matrix2D<std::decay_t<decltype(f(xs[0], ys[0]))>> {
  using T = std::decay_t<decltype(f(xs[0], ys[0]))>;
  Matrix2D<T> Z(ys.size(), xs.size());
  for (std::size_t i = 0; i < ys.size(); ++i) {
    const double y = ys[i];
    T *row = Z.row_data(i); // pointer for fast inner loop
    for (std::size_t j = 0; j < xs.size(); ++j) {
      row[j] = f(xs[j], y); // f(x, y)
    }
  }
  return Z;
}

// ---------- Convert to Matplot++ heatmap input ----------
template <class T>
std::vector<std::vector<T>> to_row_vectors(const Matrix2D<T> &M) {
  std::vector<std::vector<T>> vv(M.rows);
  for (std::size_t i = 0; i < M.rows; ++i) {
    vv[i].assign(M.row_data(i), M.row_data(i) + M.cols);
  }
  return vv;
}
} // namespace avm
