#ifndef SLIDING_WINDOW_LIMITER_HPP
#define SLIDING_WINDOW_LIMITER_HPP

#include <cstddef>
#include <deque>
#include <stdexcept>
#include <string>
#include <unordered_map>

namespace systems {

class SlidingWindowRateLimiter {
public:
    SlidingWindowRateLimiter(std::size_t max_requests, double window_seconds)
        : max_requests_(max_requests), window_seconds_(window_seconds) {
        if (max_requests == 0 || window_seconds <= 0.0) {
            throw std::invalid_argument("Invalid rate limiter parameters");
        }
    }

    // O(1) amortized check per request
    bool allow(const std::string& client_id, double timestamp_sec) {
        std::deque<double>& q = windows_[client_id];
        double cutoff = timestamp_sec - window_seconds_;
        while (!q.empty() && q.front() <= cutoff) {
            q.pop_front();
        }
        if (q.size() >= max_requests_) {
            return false;
        }
        q.push_back(timestamp_sec);
        return true;
    }

private:
    std::size_t max_requests_;
    double window_seconds_;
    std::unordered_map<std::string, std::deque<double> > windows_;
};

}  // namespace systems

#endif
