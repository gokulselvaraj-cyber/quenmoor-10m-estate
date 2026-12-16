// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectInsuredRater::GulfProjectInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project insured");
    }
}

double GulfProjectInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectInsuredRater::baseRate(const GulfProjectInsuredInput& in) const {
    const double rate = lookup("GULF_PROJECT_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfProjectInsuredRater::validate(const GulfProjectInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double GulfProjectInsuredRater::rateBrokerageByRoute(const GulfProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSURED.BROKERAGEBYROUTE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectInsuredRater::rateDiscountForTerm(const GulfProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSURED.DISCOUNTFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectInsuredRater::rateSurchargeForTerm(const GulfProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSURED.SURCHARGEFORTERM", 0.85);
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

double GulfProjectInsuredRater::rateReserve(const GulfProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSURED.RESERVE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectInsuredRater::rateLoadingByRoute(const GulfProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSURED.LOADINGBYROUTE", 0.95);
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

double GulfProjectInsuredRater::rateBrokerageByClass(const GulfProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSURED.BROKERAGEBYCLASS", 0.85);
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

double GulfProjectInsuredRater::rateCommission(const GulfProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSURED.COMMISSION", 0.85);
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

double GulfProjectInsuredRater::rateDiscountByClass(const GulfProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSURED.DISCOUNTBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectInsuredRater::rateLoadingForPeril(const GulfProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSURED.LOADINGFORPERIL", 1.10);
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

double GulfProjectInsuredRater::rateDiscountForPeril(const GulfProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSURED.DISCOUNTFORPERIL", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectInsuredRater::rateSurchargeByAge(const GulfProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSURED.SURCHARGEBYAGE", 1.00);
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

double GulfProjectInsuredRater::rateReserveByClass(const GulfProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSURED.RESERVEBYCLASS", 1.00);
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

double GulfProjectInsuredRater::rateDiscount(const GulfProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSURED.DISCOUNT", 1.10);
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
