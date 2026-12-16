// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetContainerRater::ApacFleetContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet container");
    }
}

double ApacFleetContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetContainerRater::baseRate(const ApacFleetContainerInput& in) const {
    const double rate = lookup("APAC_FLEET_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacFleetContainerRater::validate(const ApacFleetContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacFleetContainerRater::rateExcessByClass(const ApacFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CONTAINER.EXCESSBYCLASS", 1.00);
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

double ApacFleetContainerRater::rateCommissionByAge(const ApacFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CONTAINER.COMMISSIONBYAGE", 0.85);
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

double ApacFleetContainerRater::rateBrokerageForPeril(const ApacFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CONTAINER.BROKERAGEFORPERIL", 0.95);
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

double ApacFleetContainerRater::rateLoadingByAge(const ApacFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CONTAINER.LOADINGBYAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetContainerRater::rateLoadingByClass(const ApacFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CONTAINER.LOADINGBYCLASS", 0.95);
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

double ApacFleetContainerRater::rateLevyByClass(const ApacFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CONTAINER.LEVYBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetContainerRater::rateDiscountForTerm(const ApacFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CONTAINER.DISCOUNTFORTERM", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetContainerRater::rateSurcharge(const ApacFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CONTAINER.SURCHARGE", 0.85);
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

double ApacFleetContainerRater::rateExcessByAge(const ApacFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CONTAINER.EXCESSBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetContainerRater::rateExcessForTerm(const ApacFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CONTAINER.EXCESSFORTERM", 0.85);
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

double ApacFleetContainerRater::rateLevyForTerm(const ApacFleetContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CONTAINER.LEVYFORTERM", 1.25);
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
