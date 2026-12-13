#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Parcel {
public:
    explicit Parcel(std::string manifest)
        : manifest_{std::move(manifest)} {}

    const std::string& manifest() const { return manifest_; }
    std::size_t size() const { return manifest_.size(); }
    void append(const std::string& item) { manifest_ += item; }

    Parcel(const Parcel&) = delete;
    Parcel& operator=(const Parcel&) = delete;

private:
    std::string manifest_;
};

std::size_t inspect(const Parcel& parcel) {
    return parcel.size();
}

void pack(Parcel& parcel, const std::string& item) {
    parcel.append(item);
}

class Relay {
public:
    Relay() = default;

    Relay(const Relay&) = delete;
    Relay& operator=(const Relay&) = delete;
    Relay(Relay&&) noexcept = default;
    Relay& operator=(Relay&&) noexcept = default;

    void receive(std::unique_ptr<Parcel> parcel) {
        parcel_ = std::move(parcel);
    }

    const Parcel* peek() const noexcept {
        return parcel_.get();
    }

    std::unique_ptr<Parcel> dispatch() noexcept {
        return std::move(parcel_);
    }

    bool empty() const noexcept {
        return parcel_ == nullptr;
    }

private:
    std::unique_ptr<Parcel> parcel_;
};

int main() {
    int n = 0;
    if (!(std::cin >> n)) return 0;

    auto parcel = std::make_unique<Parcel>("");
    for (int i = 0; i < n; ++i) {
        std::string item;
        std::cin >> item;
        pack(*parcel, item);
    }

    Relay first;
    first.receive(std::move(parcel));
    const std::size_t checked_size = inspect(*first.peek());

    parcel = first.dispatch();
    Relay second;
    second.receive(std::move(parcel));
    parcel = second.dispatch();

    std::cout << parcel->manifest() << '\n'
              << checked_size << '\n';
    return 0;
}
