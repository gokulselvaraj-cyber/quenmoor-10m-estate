// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullPremiumRater::ApacHullPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull premium");
    }
}

double ApacHullPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullPremiumRater::baseRate(const ApacHullPremiumInput& in) const {
    const double rate = lookup("APAC_HULL_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacHullPremiumRater::validate(const ApacHullPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacHullPremiumRater::rateDiscountForTerm(const ApacHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PREMIUM.DISCOUNTFORTERM", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPremiumRater::rateExcessByRoute(const ApacHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PREMIUM.EXCESSBYROUTE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPremiumRater::rateReserveForTerm(const ApacHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PREMIUM.RESERVEFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPremiumRater::rateExcessForTerm(const ApacHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PREMIUM.EXCESSFORTERM", 0.85);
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

double ApacHullPremiumRater::rateDiscountByClass(const ApacHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PREMIUM.DISCOUNTBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPremiumRater::rateSurchargeForPeril(const ApacHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PREMIUM.SURCHARGEFORPERIL", 1.00);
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

double ApacHullPremiumRater::rateLevyByRoute(const ApacHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PREMIUM.LEVYBYROUTE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPremiumRater::rateLoading(const ApacHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PREMIUM.LOADING", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPremiumRater::rateDiscountByAge(const ApacHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PREMIUM.DISCOUNTBYAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPremiumRater::rateLevyByAge(const ApacHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PREMIUM.LEVYBYAGE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPremiumRater::rateLevyForTerm(const ApacHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PREMIUM.LEVYFORTERM", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
