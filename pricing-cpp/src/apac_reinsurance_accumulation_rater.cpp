// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceAccumulationRater::ApacReinsuranceAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance accumulation");
    }
}

double ApacReinsuranceAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceAccumulationRater::baseRate(const ApacReinsuranceAccumulationInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacReinsuranceAccumulationRater::validate(const ApacReinsuranceAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacReinsuranceAccumulationRater::rateSurchargeForPeril(const ApacReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ACCUMULATION.SURCHARGEFORPERIL", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAccumulationRater::rateBrokerage(const ApacReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ACCUMULATION.BROKERAGE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAccumulationRater::rateLoadingForTerm(const ApacReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ACCUMULATION.LOADINGFORTERM", 0.85);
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

double ApacReinsuranceAccumulationRater::rateBrokerageByAge(const ApacReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ACCUMULATION.BROKERAGEBYAGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
