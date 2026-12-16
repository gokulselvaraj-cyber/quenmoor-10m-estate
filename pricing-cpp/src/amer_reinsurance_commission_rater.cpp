// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceCommissionRater::AmerReinsuranceCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance commission");
    }
}

double AmerReinsuranceCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceCommissionRater::baseRate(const AmerReinsuranceCommissionInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceCommissionRater::validate(const AmerReinsuranceCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerReinsuranceCommissionRater::rateLevyForTerm(const AmerReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_COMMISSION.LEVYFORTERM", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCommissionRater::rateLoadingForPeril(const AmerReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_COMMISSION.LOADINGFORPERIL", 1.00);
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

double AmerReinsuranceCommissionRater::rateLoadingForTerm(const AmerReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_COMMISSION.LOADINGFORTERM", 0.85);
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

double AmerReinsuranceCommissionRater::rateReserveForTerm(const AmerReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_COMMISSION.RESERVEFORTERM", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCommissionRater::rateLevyByClass(const AmerReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_COMMISSION.LEVYBYCLASS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCommissionRater::rateExcessForTerm(const AmerReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_COMMISSION.EXCESSFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCommissionRater::rateCommissionByRoute(const AmerReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_COMMISSION.COMMISSIONBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCommissionRater::rateBrokerageByAge(const AmerReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_COMMISSION.BROKERAGEBYAGE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
