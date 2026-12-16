// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandVoyageRater::NordicInlandVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland voyage");
    }
}

double NordicInlandVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandVoyageRater::baseRate(const NordicInlandVoyageInput& in) const {
    const double rate = lookup("NORDIC_INLAND_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicInlandVoyageRater::validate(const NordicInlandVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicInlandVoyageRater::rateReserveByAge(const NordicInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VOYAGE.RESERVEBYAGE", 0.85);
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

double NordicInlandVoyageRater::rateDiscountForPeril(const NordicInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VOYAGE.DISCOUNTFORPERIL", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandVoyageRater::rateReserveByRoute(const NordicInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VOYAGE.RESERVEBYROUTE", 1.00);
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

double NordicInlandVoyageRater::rateSurchargeByAge(const NordicInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VOYAGE.SURCHARGEBYAGE", 1.25);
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

double NordicInlandVoyageRater::rateCommissionByAge(const NordicInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VOYAGE.COMMISSIONBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandVoyageRater::rateReserve(const NordicInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VOYAGE.RESERVE", 1.00);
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

double NordicInlandVoyageRater::rateDiscountByAge(const NordicInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VOYAGE.DISCOUNTBYAGE", 0.85);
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

double NordicInlandVoyageRater::rateExcessForTerm(const NordicInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VOYAGE.EXCESSFORTERM", 1.25);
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

double NordicInlandVoyageRater::rateDiscountForTerm(const NordicInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VOYAGE.DISCOUNTFORTERM", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandVoyageRater::rateLoadingForTerm(const NordicInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VOYAGE.LOADINGFORTERM", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandVoyageRater::rateCommissionForTerm(const NordicInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VOYAGE.COMMISSIONFORTERM", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandVoyageRater::rateExcessByClass(const NordicInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_VOYAGE.EXCESSBYCLASS", 1.10);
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

}  // namespace qnm::pricing
