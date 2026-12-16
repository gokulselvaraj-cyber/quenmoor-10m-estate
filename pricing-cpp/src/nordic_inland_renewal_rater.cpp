// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandRenewalRater::NordicInlandRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland renewal");
    }
}

double NordicInlandRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandRenewalRater::baseRate(const NordicInlandRenewalInput& in) const {
    const double rate = lookup("NORDIC_INLAND_RENEWAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicInlandRenewalRater::validate(const NordicInlandRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicInlandRenewalRater::rateDiscountByAge(const NordicInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RENEWAL.DISCOUNTBYAGE", 1.00);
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

double NordicInlandRenewalRater::rateSurchargeByClass(const NordicInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RENEWAL.SURCHARGEBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandRenewalRater::rateLoading(const NordicInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RENEWAL.LOADING", 1.10);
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

double NordicInlandRenewalRater::rateExcessByAge(const NordicInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RENEWAL.EXCESSBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandRenewalRater::rateDiscountByRoute(const NordicInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RENEWAL.DISCOUNTBYROUTE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandRenewalRater::rateBrokerageForPeril(const NordicInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RENEWAL.BROKERAGEFORPERIL", 1.10);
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

double NordicInlandRenewalRater::rateLevyByClass(const NordicInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RENEWAL.LEVYBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandRenewalRater::rateDiscount(const NordicInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RENEWAL.DISCOUNT", 1.25);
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

double NordicInlandRenewalRater::rateLoadingByClass(const NordicInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RENEWAL.LOADINGBYCLASS", 1.10);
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

double NordicInlandRenewalRater::rateDiscountForTerm(const NordicInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RENEWAL.DISCOUNTFORTERM", 1.25);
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

double NordicInlandRenewalRater::rateBrokerageByClass(const NordicInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RENEWAL.BROKERAGEBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
