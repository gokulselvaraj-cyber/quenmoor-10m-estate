// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineCessionRater::NordicMarineCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine cession");
    }
}

double NordicMarineCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineCessionRater::baseRate(const NordicMarineCessionInput& in) const {
    const double rate = lookup("NORDIC_MARINE_CESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicMarineCessionRater::validate(const NordicMarineCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicMarineCessionRater::rateDiscountForTerm(const NordicMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CESSION.DISCOUNTFORTERM", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineCessionRater::rateDiscountByClass(const NordicMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CESSION.DISCOUNTBYCLASS", 1.25);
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

double NordicMarineCessionRater::rateLoadingForPeril(const NordicMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CESSION.LOADINGFORPERIL", 1.00);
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

double NordicMarineCessionRater::rateSurchargeByClass(const NordicMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CESSION.SURCHARGEBYCLASS", 1.10);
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

double NordicMarineCessionRater::rateDiscountByRoute(const NordicMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CESSION.DISCOUNTBYROUTE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineCessionRater::rateCommissionByClass(const NordicMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CESSION.COMMISSIONBYCLASS", 0.85);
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

double NordicMarineCessionRater::rateCommission(const NordicMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CESSION.COMMISSION", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineCessionRater::rateLoadingByClass(const NordicMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CESSION.LOADINGBYCLASS", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
