// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreContainerRater::OffshoreContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore container");
    }
}

double OffshoreContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreContainerRater::baseRate(const OffshoreContainerInput& in) const {
    const double rate = lookup("OFFSHORE_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> OffshoreContainerRater::validate(const OffshoreContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double OffshoreContainerRater::rateCommissionByAge(const OffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CONTAINER.COMMISSIONBYAGE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreContainerRater::rateReserveByAge(const OffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CONTAINER.RESERVEBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreContainerRater::rateLoadingByAge(const OffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CONTAINER.LOADINGBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreContainerRater::rateDiscountByRoute(const OffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CONTAINER.DISCOUNTBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreContainerRater::rateDiscountForTerm(const OffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CONTAINER.DISCOUNTFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreContainerRater::rateExcessByRoute(const OffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CONTAINER.EXCESSBYROUTE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreContainerRater::rateSurcharge(const OffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CONTAINER.SURCHARGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreContainerRater::rateCommissionForTerm(const OffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CONTAINER.COMMISSIONFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
