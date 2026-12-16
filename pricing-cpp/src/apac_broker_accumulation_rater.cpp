// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerAccumulationRater::ApacBrokerAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker accumulation");
    }
}

double ApacBrokerAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerAccumulationRater::baseRate(const ApacBrokerAccumulationInput& in) const {
    const double rate = lookup("APAC_BROKER_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacBrokerAccumulationRater::validate(const ApacBrokerAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacBrokerAccumulationRater::rateReserveByClass(const ApacBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ACCUMULATION.RESERVEBYCLASS", 0.95);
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

double ApacBrokerAccumulationRater::rateLevyForPeril(const ApacBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ACCUMULATION.LEVYFORPERIL", 0.95);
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

double ApacBrokerAccumulationRater::rateSurcharge(const ApacBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ACCUMULATION.SURCHARGE", 0.95);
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

double ApacBrokerAccumulationRater::rateLoading(const ApacBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ACCUMULATION.LOADING", 0.95);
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

double ApacBrokerAccumulationRater::rateSurchargeForTerm(const ApacBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ACCUMULATION.SURCHARGEFORTERM", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAccumulationRater::rateSurchargeByClass(const ApacBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ACCUMULATION.SURCHARGEBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAccumulationRater::rateCommission(const ApacBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ACCUMULATION.COMMISSION", 1.00);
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

}  // namespace qnm::pricing
