// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityReserveRater::NordicLiabilityReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability reserve");
    }
}

double NordicLiabilityReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityReserveRater::baseRate(const NordicLiabilityReserveInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicLiabilityReserveRater::validate(const NordicLiabilityReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicLiabilityReserveRater::rateReserveByAge(const NordicLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RESERVE.RESERVEBYAGE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityReserveRater::rateReserveForTerm(const NordicLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RESERVE.RESERVEFORTERM", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityReserveRater::rateSurchargeByAge(const NordicLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RESERVE.SURCHARGEBYAGE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityReserveRater::rateExcessByClass(const NordicLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RESERVE.EXCESSBYCLASS", 1.10);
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

double NordicLiabilityReserveRater::rateLoadingForPeril(const NordicLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RESERVE.LOADINGFORPERIL", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
