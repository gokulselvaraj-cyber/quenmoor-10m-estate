// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineEndorsementRater::NordicMarineEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine endorsement");
    }
}

double NordicMarineEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineEndorsementRater::baseRate(const NordicMarineEndorsementInput& in) const {
    const double rate = lookup("NORDIC_MARINE_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicMarineEndorsementRater::validate(const NordicMarineEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicMarineEndorsementRater::rateExcessForPeril(const NordicMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ENDORSEMENT.EXCESSFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineEndorsementRater::rateReserveForPeril(const NordicMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ENDORSEMENT.RESERVEFORPERIL", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineEndorsementRater::rateReserveByRoute(const NordicMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ENDORSEMENT.RESERVEBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineEndorsementRater::rateSurchargeByAge(const NordicMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ENDORSEMENT.SURCHARGEBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineEndorsementRater::rateExcessByAge(const NordicMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ENDORSEMENT.EXCESSBYAGE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineEndorsementRater::rateReserveByClass(const NordicMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ENDORSEMENT.RESERVEBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineEndorsementRater::rateExcessForTerm(const NordicMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ENDORSEMENT.EXCESSFORTERM", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineEndorsementRater::rateLoadingByClass(const NordicMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ENDORSEMENT.LOADINGBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineEndorsementRater::rateCommission(const NordicMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ENDORSEMENT.COMMISSION", 1.25);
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

double NordicMarineEndorsementRater::rateLevyByAge(const NordicMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ENDORSEMENT.LEVYBYAGE", 1.25);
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

double NordicMarineEndorsementRater::rateDiscountForPeril(const NordicMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ENDORSEMENT.DISCOUNTFORPERIL", 0.85);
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

double NordicMarineEndorsementRater::rateSurchargeForTerm(const NordicMarineEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ENDORSEMENT.SURCHARGEFORTERM", 0.95);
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

}  // namespace qnm::pricing
