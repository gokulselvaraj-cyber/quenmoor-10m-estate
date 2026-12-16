// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityAccumulationRater::EmeaLiabilityAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability accumulation");
    }
}

double EmeaLiabilityAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityAccumulationRater::baseRate(const EmeaLiabilityAccumulationInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_ACCUMULATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaLiabilityAccumulationRater::validate(const EmeaLiabilityAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaLiabilityAccumulationRater::rateSurchargeForTerm(const EmeaLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ACCUMULATION.SURCHARGEFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAccumulationRater::rateReserveByRoute(const EmeaLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ACCUMULATION.RESERVEBYROUTE", 0.85);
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

double EmeaLiabilityAccumulationRater::rateLoadingForPeril(const EmeaLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ACCUMULATION.LOADINGFORPERIL", 0.95);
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

double EmeaLiabilityAccumulationRater::rateLoading(const EmeaLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ACCUMULATION.LOADING", 1.10);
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

double EmeaLiabilityAccumulationRater::rateSurchargeByAge(const EmeaLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ACCUMULATION.SURCHARGEBYAGE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
