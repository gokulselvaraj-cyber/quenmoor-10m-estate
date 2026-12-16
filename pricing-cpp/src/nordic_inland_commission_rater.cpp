// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandCommissionRater::NordicInlandCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland commission");
    }
}

double NordicInlandCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandCommissionRater::baseRate(const NordicInlandCommissionInput& in) const {
    const double rate = lookup("NORDIC_INLAND_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicInlandCommissionRater::validate(const NordicInlandCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicInlandCommissionRater::rateReserve(const NordicInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COMMISSION.RESERVE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCommissionRater::rateLevyByClass(const NordicInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COMMISSION.LEVYBYCLASS", 1.00);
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

double NordicInlandCommissionRater::rateLoadingByRoute(const NordicInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COMMISSION.LOADINGBYROUTE", 0.95);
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

double NordicInlandCommissionRater::rateSurchargeByRoute(const NordicInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COMMISSION.SURCHARGEBYROUTE", 1.00);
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

double NordicInlandCommissionRater::rateExcessForTerm(const NordicInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COMMISSION.EXCESSFORTERM", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCommissionRater::rateDiscountByAge(const NordicInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COMMISSION.DISCOUNTBYAGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCommissionRater::rateSurchargeByAge(const NordicInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COMMISSION.SURCHARGEBYAGE", 0.95);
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

double NordicInlandCommissionRater::rateExcess(const NordicInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COMMISSION.EXCESS", 1.10);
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

double NordicInlandCommissionRater::rateBrokerage(const NordicInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COMMISSION.BROKERAGE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCommissionRater::rateLoadingByClass(const NordicInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_COMMISSION.LOADINGBYCLASS", 1.10);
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

}  // namespace qnm::pricing
