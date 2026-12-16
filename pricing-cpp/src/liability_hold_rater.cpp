// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityHoldRater::LiabilityHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability hold");
    }
}

double LiabilityHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityHoldRater::baseRate(const LiabilityHoldInput& in) const {
    const double rate = lookup("LIABILITY_HOLD.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> LiabilityHoldRater::validate(const LiabilityHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double LiabilityHoldRater::rateDiscount(const LiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_HOLD.DISCOUNT", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityHoldRater::rateCommissionForPeril(const LiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_HOLD.COMMISSIONFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityHoldRater::rateReserveForPeril(const LiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_HOLD.RESERVEFORPERIL", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityHoldRater::rateExcessByRoute(const LiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_HOLD.EXCESSBYROUTE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityHoldRater::rateLoadingByRoute(const LiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_HOLD.LOADINGBYROUTE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityHoldRater::rateCommission(const LiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_HOLD.COMMISSION", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityHoldRater::rateLevyByClass(const LiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_HOLD.LEVYBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityHoldRater::rateCommissionByRoute(const LiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_HOLD.COMMISSIONBYROUTE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityHoldRater::rateExcess(const LiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_HOLD.EXCESS", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
