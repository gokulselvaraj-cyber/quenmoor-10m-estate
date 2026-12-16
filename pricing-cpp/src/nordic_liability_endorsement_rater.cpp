// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityEndorsementRater::NordicLiabilityEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability endorsement");
    }
}

double NordicLiabilityEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityEndorsementRater::baseRate(const NordicLiabilityEndorsementInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_ENDORSEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicLiabilityEndorsementRater::validate(const NordicLiabilityEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicLiabilityEndorsementRater::rateLoadingByClass(const NordicLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ENDORSEMENT.LOADINGBYCLASS", 0.85);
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

double NordicLiabilityEndorsementRater::rateReserveByAge(const NordicLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ENDORSEMENT.RESERVEBYAGE", 1.10);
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

double NordicLiabilityEndorsementRater::rateSurchargeByClass(const NordicLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ENDORSEMENT.SURCHARGEBYCLASS", 1.25);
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

double NordicLiabilityEndorsementRater::rateCommissionForTerm(const NordicLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ENDORSEMENT.COMMISSIONFORTERM", 1.00);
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

double NordicLiabilityEndorsementRater::rateLoadingByAge(const NordicLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ENDORSEMENT.LOADINGBYAGE", 0.85);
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

double NordicLiabilityEndorsementRater::rateLevyByRoute(const NordicLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ENDORSEMENT.LEVYBYROUTE", 1.00);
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

double NordicLiabilityEndorsementRater::rateSurchargeByRoute(const NordicLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ENDORSEMENT.SURCHARGEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
