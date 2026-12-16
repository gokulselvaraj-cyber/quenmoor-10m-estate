// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityRenewalRater::GulfLiabilityRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability renewal");
    }
}

double GulfLiabilityRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityRenewalRater::baseRate(const GulfLiabilityRenewalInput& in) const {
    const double rate = lookup("GULF_LIABILITY_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfLiabilityRenewalRater::validate(const GulfLiabilityRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double GulfLiabilityRenewalRater::rateLoadingByClass(const GulfLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RENEWAL.LOADINGBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityRenewalRater::rateLoading(const GulfLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RENEWAL.LOADING", 1.25);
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

double GulfLiabilityRenewalRater::rateBrokerageByRoute(const GulfLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RENEWAL.BROKERAGEBYROUTE", 0.95);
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

double GulfLiabilityRenewalRater::rateLoadingForPeril(const GulfLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RENEWAL.LOADINGFORPERIL", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityRenewalRater::rateSurchargeByClass(const GulfLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RENEWAL.SURCHARGEBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityRenewalRater::rateReserveForPeril(const GulfLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RENEWAL.RESERVEFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityRenewalRater::rateLoadingForTerm(const GulfLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RENEWAL.LOADINGFORTERM", 0.95);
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

double GulfLiabilityRenewalRater::rateCommissionByClass(const GulfLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RENEWAL.COMMISSIONBYCLASS", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityRenewalRater::rateReserveByAge(const GulfLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RENEWAL.RESERVEBYAGE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityRenewalRater::rateReserve(const GulfLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RENEWAL.RESERVE", 1.25);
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

double GulfLiabilityRenewalRater::rateLevyByRoute(const GulfLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RENEWAL.LEVYBYROUTE", 1.10);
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

}  // namespace qnm::pricing
