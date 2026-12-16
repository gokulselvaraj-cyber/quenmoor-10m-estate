// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetEndorsementRater::NordicFleetEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet endorsement");
    }
}

double NordicFleetEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetEndorsementRater::baseRate(const NordicFleetEndorsementInput& in) const {
    const double rate = lookup("NORDIC_FLEET_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicFleetEndorsementRater::validate(const NordicFleetEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicFleetEndorsementRater::rateCommissionByClass(const NordicFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ENDORSEMENT.COMMISSIONBYCLASS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetEndorsementRater::rateLevyByClass(const NordicFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ENDORSEMENT.LEVYBYCLASS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetEndorsementRater::rateLoadingByClass(const NordicFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ENDORSEMENT.LOADINGBYCLASS", 1.25);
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

double NordicFleetEndorsementRater::rateLoadingByRoute(const NordicFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ENDORSEMENT.LOADINGBYROUTE", 1.25);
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

double NordicFleetEndorsementRater::rateExcess(const NordicFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ENDORSEMENT.EXCESS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetEndorsementRater::rateDiscountForPeril(const NordicFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ENDORSEMENT.DISCOUNTFORPERIL", 0.95);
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

double NordicFleetEndorsementRater::rateReserveForTerm(const NordicFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ENDORSEMENT.RESERVEFORTERM", 1.25);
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

double NordicFleetEndorsementRater::rateBrokerage(const NordicFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ENDORSEMENT.BROKERAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetEndorsementRater::rateLevyForPeril(const NordicFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ENDORSEMENT.LEVYFORPERIL", 1.00);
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

double NordicFleetEndorsementRater::rateCommissionByAge(const NordicFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ENDORSEMENT.COMMISSIONBYAGE", 1.25);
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

double NordicFleetEndorsementRater::rateCommissionForTerm(const NordicFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ENDORSEMENT.COMMISSIONFORTERM", 0.95);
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

}  // namespace qnm::pricing
