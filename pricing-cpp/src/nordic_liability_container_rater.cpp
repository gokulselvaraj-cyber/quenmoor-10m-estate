// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityContainerRater::NordicLiabilityContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability container");
    }
}

double NordicLiabilityContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityContainerRater::baseRate(const NordicLiabilityContainerInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_CONTAINER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicLiabilityContainerRater::validate(const NordicLiabilityContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicLiabilityContainerRater::rateBrokerageForTerm(const NordicLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CONTAINER.BROKERAGEFORTERM", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityContainerRater::rateLevyByAge(const NordicLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CONTAINER.LEVYBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityContainerRater::rateCommission(const NordicLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CONTAINER.COMMISSION", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityContainerRater::rateLoadingByRoute(const NordicLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CONTAINER.LOADINGBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityContainerRater::rateCommissionByRoute(const NordicLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CONTAINER.COMMISSIONBYROUTE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityContainerRater::rateExcessByAge(const NordicLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CONTAINER.EXCESSBYAGE", 1.00);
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

double NordicLiabilityContainerRater::rateSurchargeByAge(const NordicLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CONTAINER.SURCHARGEBYAGE", 1.10);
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

double NordicLiabilityContainerRater::rateLoadingByClass(const NordicLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CONTAINER.LOADINGBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
