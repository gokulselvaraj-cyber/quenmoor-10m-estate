// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreInsuredRater::AmerOffshoreInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore insured");
    }
}

double AmerOffshoreInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreInsuredRater::baseRate(const AmerOffshoreInsuredInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerOffshoreInsuredRater::validate(const AmerOffshoreInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerOffshoreInsuredRater::rateExcessByClass(const AmerOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSURED.EXCESSBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreInsuredRater::rateSurchargeForPeril(const AmerOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSURED.SURCHARGEFORPERIL", 1.10);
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

double AmerOffshoreInsuredRater::rateCommission(const AmerOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSURED.COMMISSION", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreInsuredRater::rateExcess(const AmerOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSURED.EXCESS", 0.85);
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

double AmerOffshoreInsuredRater::rateSurchargeForTerm(const AmerOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSURED.SURCHARGEFORTERM", 0.95);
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

double AmerOffshoreInsuredRater::rateLevyForPeril(const AmerOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSURED.LEVYFORPERIL", 1.25);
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

double AmerOffshoreInsuredRater::rateLevyByClass(const AmerOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSURED.LEVYBYCLASS", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreInsuredRater::rateBrokerageForTerm(const AmerOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSURED.BROKERAGEFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreInsuredRater::rateDiscountForPeril(const AmerOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSURED.DISCOUNTFORPERIL", 0.95);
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

double AmerOffshoreInsuredRater::rateSurchargeByClass(const AmerOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSURED.SURCHARGEBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreInsuredRater::rateCommissionByRoute(const AmerOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSURED.COMMISSIONBYROUTE", 1.10);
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

}  // namespace qnm::pricing
