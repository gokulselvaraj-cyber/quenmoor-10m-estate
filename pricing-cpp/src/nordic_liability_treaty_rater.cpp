// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityTreatyRater::NordicLiabilityTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability treaty");
    }
}

double NordicLiabilityTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityTreatyRater::baseRate(const NordicLiabilityTreatyInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_TREATY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicLiabilityTreatyRater::validate(const NordicLiabilityTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicLiabilityTreatyRater::rateLoadingByAge(const NordicLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TREATY.LOADINGBYAGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityTreatyRater::rateSurchargeForPeril(const NordicLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TREATY.SURCHARGEFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityTreatyRater::rateBrokerage(const NordicLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TREATY.BROKERAGE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityTreatyRater::rateLevy(const NordicLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TREATY.LEVY", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityTreatyRater::rateExcessByRoute(const NordicLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TREATY.EXCESSBYROUTE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityTreatyRater::rateSurchargeForTerm(const NordicLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TREATY.SURCHARGEFORTERM", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityTreatyRater::rateReserveByAge(const NordicLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TREATY.RESERVEBYAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityTreatyRater::rateLoadingByRoute(const NordicLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TREATY.LOADINGBYROUTE", 0.85);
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

double NordicLiabilityTreatyRater::rateLoadingByClass(const NordicLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TREATY.LOADINGBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityTreatyRater::rateDiscountByAge(const NordicLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TREATY.DISCOUNTBYAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
