// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineEndorsementRater::EmeaMarineEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine endorsement");
    }
}

double EmeaMarineEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineEndorsementRater::baseRate(const EmeaMarineEndorsementInput& in) const {
    const double rate = lookup("EMEA_MARINE_ENDORSEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaMarineEndorsementRater::validate(const EmeaMarineEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaMarineEndorsementRater::rateReserveByRoute(const EmeaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ENDORSEMENT.RESERVEBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineEndorsementRater::rateSurchargeForTerm(const EmeaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ENDORSEMENT.SURCHARGEFORTERM", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineEndorsementRater::rateCommissionForTerm(const EmeaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ENDORSEMENT.COMMISSIONFORTERM", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineEndorsementRater::rateLevyForTerm(const EmeaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ENDORSEMENT.LEVYFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineEndorsementRater::rateExcessForTerm(const EmeaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ENDORSEMENT.EXCESSFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineEndorsementRater::rateBrokerage(const EmeaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ENDORSEMENT.BROKERAGE", 1.00);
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

double EmeaMarineEndorsementRater::rateCommissionByAge(const EmeaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ENDORSEMENT.COMMISSIONBYAGE", 1.25);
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

double EmeaMarineEndorsementRater::rateSurchargeByRoute(const EmeaMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ENDORSEMENT.SURCHARGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
