// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityInstalmentRater::IberiaLiabilityInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability instalment");
    }
}

double IberiaLiabilityInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityInstalmentRater::baseRate(const IberiaLiabilityInstalmentInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaLiabilityInstalmentRater::validate(const IberiaLiabilityInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaLiabilityInstalmentRater::rateCommissionByRoute(const IberiaLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSTALMENT.COMMISSIONBYROUTE", 0.95);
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

double IberiaLiabilityInstalmentRater::rateBrokerageByClass(const IberiaLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSTALMENT.BROKERAGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInstalmentRater::rateCommissionByClass(const IberiaLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSTALMENT.COMMISSIONBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInstalmentRater::rateLevyByRoute(const IberiaLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSTALMENT.LEVYBYROUTE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInstalmentRater::rateLoadingByRoute(const IberiaLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSTALMENT.LOADINGBYROUTE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInstalmentRater::rateSurchargeByAge(const IberiaLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSTALMENT.SURCHARGEBYAGE", 1.00);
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

double IberiaLiabilityInstalmentRater::rateExcessByAge(const IberiaLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSTALMENT.EXCESSBYAGE", 0.85);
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

double IberiaLiabilityInstalmentRater::rateExcessForTerm(const IberiaLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSTALMENT.EXCESSFORTERM", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
