// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandSettlementRater::ApacInlandSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland settlement");
    }
}

double ApacInlandSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandSettlementRater::baseRate(const ApacInlandSettlementInput& in) const {
    const double rate = lookup("APAC_INLAND_SETTLEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacInlandSettlementRater::validate(const ApacInlandSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacInlandSettlementRater::rateReserve(const ApacInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SETTLEMENT.RESERVE", 1.10);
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

double ApacInlandSettlementRater::rateCommission(const ApacInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SETTLEMENT.COMMISSION", 0.85);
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

double ApacInlandSettlementRater::rateLoadingByClass(const ApacInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SETTLEMENT.LOADINGBYCLASS", 1.10);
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

double ApacInlandSettlementRater::rateCommissionForPeril(const ApacInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SETTLEMENT.COMMISSIONFORPERIL", 1.00);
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

double ApacInlandSettlementRater::rateLoadingByRoute(const ApacInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SETTLEMENT.LOADINGBYROUTE", 1.00);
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

}  // namespace qnm::pricing
