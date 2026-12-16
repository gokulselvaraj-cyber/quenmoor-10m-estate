// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetEndorsementRater::AmerFleetEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet endorsement");
    }
}

double AmerFleetEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetEndorsementRater::baseRate(const AmerFleetEndorsementInput& in) const {
    const double rate = lookup("AMER_FLEET_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerFleetEndorsementRater::validate(const AmerFleetEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerFleetEndorsementRater::rateReserveByAge(const AmerFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ENDORSEMENT.RESERVEBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetEndorsementRater::rateCommissionForPeril(const AmerFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ENDORSEMENT.COMMISSIONFORPERIL", 1.10);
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

double AmerFleetEndorsementRater::rateLoadingByRoute(const AmerFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ENDORSEMENT.LOADINGBYROUTE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetEndorsementRater::rateLevyByRoute(const AmerFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ENDORSEMENT.LEVYBYROUTE", 1.25);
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

double AmerFleetEndorsementRater::rateReserveForTerm(const AmerFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ENDORSEMENT.RESERVEFORTERM", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetEndorsementRater::rateExcessForPeril(const AmerFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ENDORSEMENT.EXCESSFORPERIL", 1.25);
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

double AmerFleetEndorsementRater::rateSurchargeByRoute(const AmerFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ENDORSEMENT.SURCHARGEBYROUTE", 0.85);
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

double AmerFleetEndorsementRater::rateLevyForPeril(const AmerFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ENDORSEMENT.LEVYFORPERIL", 1.00);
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

double AmerFleetEndorsementRater::rateExcessForTerm(const AmerFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ENDORSEMENT.EXCESSFORTERM", 1.00);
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

double AmerFleetEndorsementRater::rateLevyByClass(const AmerFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_ENDORSEMENT.LEVYBYCLASS", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
