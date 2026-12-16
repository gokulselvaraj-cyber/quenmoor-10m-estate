// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandPerilRater::AmerInlandPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland peril");
    }
}

double AmerInlandPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandPerilRater::baseRate(const AmerInlandPerilInput& in) const {
    const double rate = lookup("AMER_INLAND_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerInlandPerilRater::validate(const AmerInlandPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerInlandPerilRater::rateLoadingByClass(const AmerInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PERIL.LOADINGBYCLASS", 1.25);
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

double AmerInlandPerilRater::rateLevyByAge(const AmerInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PERIL.LEVYBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPerilRater::rateExcessByRoute(const AmerInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PERIL.EXCESSBYROUTE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPerilRater::rateCommission(const AmerInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PERIL.COMMISSION", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPerilRater::rateCommissionByAge(const AmerInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PERIL.COMMISSIONBYAGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPerilRater::rateBrokerageForTerm(const AmerInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PERIL.BROKERAGEFORTERM", 1.10);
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

double AmerInlandPerilRater::rateCommissionByRoute(const AmerInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PERIL.COMMISSIONBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPerilRater::rateLevyForPeril(const AmerInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PERIL.LEVYFORPERIL", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPerilRater::rateReserveByRoute(const AmerInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PERIL.RESERVEBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPerilRater::rateDiscount(const AmerInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PERIL.DISCOUNT", 0.85);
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

double AmerInlandPerilRater::rateExcessByAge(const AmerInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PERIL.EXCESSBYAGE", 1.10);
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

double AmerInlandPerilRater::rateLevyByRoute(const AmerInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PERIL.LEVYBYROUTE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPerilRater::rateDiscountForTerm(const AmerInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PERIL.DISCOUNTFORTERM", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
