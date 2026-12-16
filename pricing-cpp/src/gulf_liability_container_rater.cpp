// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityContainerRater::GulfLiabilityContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability container");
    }
}

double GulfLiabilityContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityContainerRater::baseRate(const GulfLiabilityContainerInput& in) const {
    const double rate = lookup("GULF_LIABILITY_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfLiabilityContainerRater::validate(const GulfLiabilityContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double GulfLiabilityContainerRater::rateReserveByAge(const GulfLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONTAINER.RESERVEBYAGE", 1.10);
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

double GulfLiabilityContainerRater::rateReserveByClass(const GulfLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONTAINER.RESERVEBYCLASS", 1.25);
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

double GulfLiabilityContainerRater::rateBrokerageForTerm(const GulfLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONTAINER.BROKERAGEFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityContainerRater::rateExcessByAge(const GulfLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONTAINER.EXCESSBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityContainerRater::rateDiscountByAge(const GulfLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONTAINER.DISCOUNTBYAGE", 1.10);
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

double GulfLiabilityContainerRater::rateCommissionForTerm(const GulfLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONTAINER.COMMISSIONFORTERM", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityContainerRater::rateCommissionByClass(const GulfLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONTAINER.COMMISSIONBYCLASS", 1.25);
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

double GulfLiabilityContainerRater::rateBrokerageByAge(const GulfLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONTAINER.BROKERAGEBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityContainerRater::rateLoadingByClass(const GulfLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONTAINER.LOADINGBYCLASS", 0.85);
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

double GulfLiabilityContainerRater::rateLoadingForTerm(const GulfLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CONTAINER.LOADINGFORTERM", 1.25);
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

}  // namespace qnm::pricing
