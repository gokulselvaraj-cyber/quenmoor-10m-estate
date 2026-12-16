// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerCommissionRater::GulfBrokerCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker commission");
    }
}

double GulfBrokerCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerCommissionRater::baseRate(const GulfBrokerCommissionInput& in) const {
    const double rate = lookup("GULF_BROKER_COMMISSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfBrokerCommissionRater::validate(const GulfBrokerCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double GulfBrokerCommissionRater::rateCommissionByAge(const GulfBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_COMMISSION.COMMISSIONBYAGE", 0.95);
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

double GulfBrokerCommissionRater::rateLoadingForTerm(const GulfBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_COMMISSION.LOADINGFORTERM", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCommissionRater::rateLevyForPeril(const GulfBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_COMMISSION.LEVYFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCommissionRater::rateExcessByClass(const GulfBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_COMMISSION.EXCESSBYCLASS", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCommissionRater::rateDiscountByClass(const GulfBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_COMMISSION.DISCOUNTBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCommissionRater::rateExcessForTerm(const GulfBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_COMMISSION.EXCESSFORTERM", 1.00);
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
