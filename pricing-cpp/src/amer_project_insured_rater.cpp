// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectInsuredRater::AmerProjectInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project insured");
    }
}

double AmerProjectInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectInsuredRater::baseRate(const AmerProjectInsuredInput& in) const {
    const double rate = lookup("AMER_PROJECT_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerProjectInsuredRater::validate(const AmerProjectInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerProjectInsuredRater::rateSurchargeByClass(const AmerProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSURED.SURCHARGEBYCLASS", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInsuredRater::rateReserveForPeril(const AmerProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSURED.RESERVEFORPERIL", 1.10);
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

double AmerProjectInsuredRater::rateLoadingForPeril(const AmerProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSURED.LOADINGFORPERIL", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInsuredRater::rateLoadingByAge(const AmerProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSURED.LOADINGBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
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
