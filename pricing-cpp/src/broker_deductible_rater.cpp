// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerDeductibleRater::BrokerDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker deductible");
    }
}

double BrokerDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerDeductibleRater::baseRate(const BrokerDeductibleInput& in) const {
    const double rate = lookup("BROKER_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> BrokerDeductibleRater::validate(const BrokerDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double BrokerDeductibleRater::rateSurchargeForTerm(const BrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DEDUCTIBLE.SURCHARGEFORTERM", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerDeductibleRater::rateCommissionByAge(const BrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DEDUCTIBLE.COMMISSIONBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerDeductibleRater::rateReserveForPeril(const BrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DEDUCTIBLE.RESERVEFORPERIL", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerDeductibleRater::rateBrokerageByRoute(const BrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DEDUCTIBLE.BROKERAGEBYROUTE", 0.95);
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
