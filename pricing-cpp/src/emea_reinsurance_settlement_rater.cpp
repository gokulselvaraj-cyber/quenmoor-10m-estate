// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceSettlementRater::EmeaReinsuranceSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance settlement");
    }
}

double EmeaReinsuranceSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceSettlementRater::baseRate(const EmeaReinsuranceSettlementInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceSettlementRater::validate(const EmeaReinsuranceSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaReinsuranceSettlementRater::rateReserveByAge(const EmeaReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SETTLEMENT.RESERVEBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSettlementRater::rateSurcharge(const EmeaReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SETTLEMENT.SURCHARGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSettlementRater::rateDiscountByClass(const EmeaReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SETTLEMENT.DISCOUNTBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSettlementRater::rateDiscountByRoute(const EmeaReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SETTLEMENT.DISCOUNTBYROUTE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSettlementRater::rateCommissionForTerm(const EmeaReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SETTLEMENT.COMMISSIONFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
