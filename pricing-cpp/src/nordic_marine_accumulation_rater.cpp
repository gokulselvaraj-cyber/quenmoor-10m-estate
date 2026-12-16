// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineAccumulationRater::NordicMarineAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine accumulation");
    }
}

double NordicMarineAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineAccumulationRater::baseRate(const NordicMarineAccumulationInput& in) const {
    const double rate = lookup("NORDIC_MARINE_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicMarineAccumulationRater::validate(const NordicMarineAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicMarineAccumulationRater::rateSurchargeForTerm(const NordicMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ACCUMULATION.SURCHARGEFORTERM", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAccumulationRater::rateBrokerageForPeril(const NordicMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ACCUMULATION.BROKERAGEFORPERIL", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAccumulationRater::rateLevyForTerm(const NordicMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ACCUMULATION.LEVYFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAccumulationRater::rateLevyByAge(const NordicMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ACCUMULATION.LEVYBYAGE", 1.10);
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

double NordicMarineAccumulationRater::rateCommissionByAge(const NordicMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ACCUMULATION.COMMISSIONBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAccumulationRater::rateLevyForPeril(const NordicMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ACCUMULATION.LEVYFORPERIL", 0.95);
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

double NordicMarineAccumulationRater::rateBrokerageByClass(const NordicMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ACCUMULATION.BROKERAGEBYCLASS", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAccumulationRater::rateReserveForTerm(const NordicMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ACCUMULATION.RESERVEFORTERM", 1.00);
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

double NordicMarineAccumulationRater::rateCommissionByRoute(const NordicMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ACCUMULATION.COMMISSIONBYROUTE", 1.10);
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

double NordicMarineAccumulationRater::rateLoadingForPeril(const NordicMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ACCUMULATION.LOADINGFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAccumulationRater::rateCommissionForTerm(const NordicMarineAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ACCUMULATION.COMMISSIONFORTERM", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
