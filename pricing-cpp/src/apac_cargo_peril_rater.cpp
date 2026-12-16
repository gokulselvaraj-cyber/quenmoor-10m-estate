// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoPerilRater::ApacCargoPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo peril");
    }
}

double ApacCargoPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoPerilRater::baseRate(const ApacCargoPerilInput& in) const {
    const double rate = lookup("APAC_CARGO_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacCargoPerilRater::validate(const ApacCargoPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacCargoPerilRater::rateExcessByAge(const ApacCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PERIL.EXCESSBYAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPerilRater::rateReserveByRoute(const ApacCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PERIL.RESERVEBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPerilRater::rateDiscountByAge(const ApacCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PERIL.DISCOUNTBYAGE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPerilRater::rateDiscount(const ApacCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PERIL.DISCOUNT", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPerilRater::rateReserveForTerm(const ApacCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PERIL.RESERVEFORTERM", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPerilRater::rateBrokerageByRoute(const ApacCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PERIL.BROKERAGEBYROUTE", 1.00);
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

double ApacCargoPerilRater::rateBrokerageByAge(const ApacCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PERIL.BROKERAGEBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPerilRater::rateDiscountByRoute(const ApacCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PERIL.DISCOUNTBYROUTE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPerilRater::rateBrokerageByClass(const ApacCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PERIL.BROKERAGEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
