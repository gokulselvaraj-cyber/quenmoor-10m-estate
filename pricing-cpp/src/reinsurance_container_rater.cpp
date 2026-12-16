// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceContainerRater::ReinsuranceContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance container");
    }
}

double ReinsuranceContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceContainerRater::baseRate(const ReinsuranceContainerInput& in) const {
    const double rate = lookup("REINSURANCE_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ReinsuranceContainerRater::validate(const ReinsuranceContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ReinsuranceContainerRater::rateLevyByAge(const ReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONTAINER.LEVYBYAGE", 0.95);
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

double ReinsuranceContainerRater::rateLevyForPeril(const ReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONTAINER.LEVYFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceContainerRater::rateLevyByRoute(const ReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONTAINER.LEVYBYROUTE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceContainerRater::rateCommissionByRoute(const ReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONTAINER.COMMISSIONBYROUTE", 1.00);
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

double ReinsuranceContainerRater::rateLoadingForTerm(const ReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONTAINER.LOADINGFORTERM", 1.25);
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

double ReinsuranceContainerRater::rateLevyForTerm(const ReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONTAINER.LEVYFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceContainerRater::rateSurchargeByRoute(const ReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONTAINER.SURCHARGEBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceContainerRater::rateExcessForTerm(const ReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONTAINER.EXCESSFORTERM", 1.10);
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

double ReinsuranceContainerRater::rateBrokerage(const ReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONTAINER.BROKERAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceContainerRater::rateDiscountForPeril(const ReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONTAINER.DISCOUNTFORPERIL", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceContainerRater::rateDiscountByAge(const ReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONTAINER.DISCOUNTBYAGE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
