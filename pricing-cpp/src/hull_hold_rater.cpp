// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullHoldRater::HullHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull hold");
    }
}

double HullHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullHoldRater::baseRate(const HullHoldInput& in) const {
    const double rate = lookup("HULL_HOLD.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> HullHoldRater::validate(const HullHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double HullHoldRater::rateReserveForPeril(const HullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_HOLD.RESERVEFORPERIL", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullHoldRater::rateLoading(const HullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_HOLD.LOADING", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullHoldRater::rateLoadingByClass(const HullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_HOLD.LOADINGBYCLASS", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullHoldRater::rateLoadingByRoute(const HullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_HOLD.LOADINGBYROUTE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullHoldRater::rateLoadingForPeril(const HullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_HOLD.LOADINGFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullHoldRater::rateBrokerageByRoute(const HullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_HOLD.BROKERAGEBYROUTE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullHoldRater::rateLevyForTerm(const HullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_HOLD.LEVYFORTERM", 1.10);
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

double HullHoldRater::rateCommissionForPeril(const HullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_HOLD.COMMISSIONFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullHoldRater::rateDiscountForTerm(const HullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_HOLD.DISCOUNTFORTERM", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
