// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineLineslipRater::AmerMarineLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine lineslip");
    }
}

double AmerMarineLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineLineslipRater::baseRate(const AmerMarineLineslipInput& in) const {
    const double rate = lookup("AMER_MARINE_LINESLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerMarineLineslipRater::validate(const AmerMarineLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerMarineLineslipRater::rateExcess(const AmerMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LINESLIP.EXCESS", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLineslipRater::rateExcessByRoute(const AmerMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LINESLIP.EXCESSBYROUTE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLineslipRater::rateLoading(const AmerMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LINESLIP.LOADING", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLineslipRater::rateDiscountByAge(const AmerMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LINESLIP.DISCOUNTBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLineslipRater::rateReserveForPeril(const AmerMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LINESLIP.RESERVEFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLineslipRater::rateLevyByRoute(const AmerMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LINESLIP.LEVYBYROUTE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLineslipRater::rateDiscount(const AmerMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LINESLIP.DISCOUNT", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLineslipRater::rateExcessByAge(const AmerMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LINESLIP.EXCESSBYAGE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLineslipRater::rateLevy(const AmerMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LINESLIP.LEVY", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLineslipRater::rateLoadingForTerm(const AmerMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LINESLIP.LOADINGFORTERM", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineLineslipRater::rateLevyByAge(const AmerMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_LINESLIP.LEVYBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
