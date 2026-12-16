// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetEndorsementRater::ApacFleetEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet endorsement");
    }
}

double ApacFleetEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetEndorsementRater::baseRate(const ApacFleetEndorsementInput& in) const {
    const double rate = lookup("APAC_FLEET_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacFleetEndorsementRater::validate(const ApacFleetEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacFleetEndorsementRater::rateCommissionByClass(const ApacFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ENDORSEMENT.COMMISSIONBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetEndorsementRater::rateDiscountByAge(const ApacFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ENDORSEMENT.DISCOUNTBYAGE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetEndorsementRater::rateCommissionForTerm(const ApacFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ENDORSEMENT.COMMISSIONFORTERM", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetEndorsementRater::rateExcessByAge(const ApacFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ENDORSEMENT.EXCESSBYAGE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetEndorsementRater::rateReserveForPeril(const ApacFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ENDORSEMENT.RESERVEFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetEndorsementRater::rateReserveByClass(const ApacFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ENDORSEMENT.RESERVEBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetEndorsementRater::rateReserveForTerm(const ApacFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ENDORSEMENT.RESERVEFORTERM", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
