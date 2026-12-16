// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectInsuredRater::ApacProjectInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project insured");
    }
}

double ApacProjectInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectInsuredRater::baseRate(const ApacProjectInsuredInput& in) const {
    const double rate = lookup("APAC_PROJECT_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacProjectInsuredRater::validate(const ApacProjectInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacProjectInsuredRater::rateCommissionByClass(const ApacProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSURED.COMMISSIONBYCLASS", 1.00);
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

double ApacProjectInsuredRater::rateBrokerageByRoute(const ApacProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSURED.BROKERAGEBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectInsuredRater::rateReserveForTerm(const ApacProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSURED.RESERVEFORTERM", 1.25);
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

double ApacProjectInsuredRater::rateSurchargeForTerm(const ApacProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSURED.SURCHARGEFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectInsuredRater::rateDiscountForTerm(const ApacProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSURED.DISCOUNTFORTERM", 0.95);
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

double ApacProjectInsuredRater::rateCommissionForPeril(const ApacProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSURED.COMMISSIONFORPERIL", 1.00);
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

double ApacProjectInsuredRater::rateLoadingByClass(const ApacProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSURED.LOADINGBYCLASS", 0.85);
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

double ApacProjectInsuredRater::rateSurchargeByAge(const ApacProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSURED.SURCHARGEBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
