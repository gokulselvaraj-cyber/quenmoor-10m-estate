// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineEndorsementRater::IberiaMarineEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine endorsement");
    }
}

double IberiaMarineEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineEndorsementRater::baseRate(const IberiaMarineEndorsementInput& in) const {
    const double rate = lookup("IBERIA_MARINE_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaMarineEndorsementRater::validate(const IberiaMarineEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaMarineEndorsementRater::rateLoadingForTerm(const IberiaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ENDORSEMENT.LOADINGFORTERM", 1.10);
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

double IberiaMarineEndorsementRater::rateCommissionByAge(const IberiaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ENDORSEMENT.COMMISSIONBYAGE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineEndorsementRater::rateBrokerage(const IberiaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ENDORSEMENT.BROKERAGE", 1.00);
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

double IberiaMarineEndorsementRater::rateExcessForTerm(const IberiaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ENDORSEMENT.EXCESSFORTERM", 1.25);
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

double IberiaMarineEndorsementRater::rateExcess(const IberiaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ENDORSEMENT.EXCESS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineEndorsementRater::rateReserve(const IberiaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ENDORSEMENT.RESERVE", 1.00);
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

double IberiaMarineEndorsementRater::rateReserveByClass(const IberiaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ENDORSEMENT.RESERVEBYCLASS", 1.00);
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
