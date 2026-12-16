// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandInsuredRater::InlandInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland insured");
    }
}

double InlandInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandInsuredRater::baseRate(const InlandInsuredInput& in) const {
    const double rate = lookup("INLAND_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> InlandInsuredRater::validate(const InlandInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double InlandInsuredRater::rateCommissionForTerm(const InlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSURED.COMMISSIONFORTERM", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInsuredRater::rateSurchargeByClass(const InlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSURED.SURCHARGEBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInsuredRater::rateCommissionForPeril(const InlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSURED.COMMISSIONFORPERIL", 0.95);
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

double InlandInsuredRater::rateDiscountByRoute(const InlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSURED.DISCOUNTBYROUTE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInsuredRater::rateLoadingForPeril(const InlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSURED.LOADINGFORPERIL", 1.00);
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

double InlandInsuredRater::rateLoadingForTerm(const InlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSURED.LOADINGFORTERM", 1.25);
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

double InlandInsuredRater::rateBrokerageByClass(const InlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSURED.BROKERAGEBYCLASS", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInsuredRater::rateCommission(const InlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSURED.COMMISSION", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
