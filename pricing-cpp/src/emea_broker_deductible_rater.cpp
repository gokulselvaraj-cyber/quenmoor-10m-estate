// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerDeductibleRater::EmeaBrokerDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker deductible");
    }
}

double EmeaBrokerDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerDeductibleRater::baseRate(const EmeaBrokerDeductibleInput& in) const {
    const double rate = lookup("EMEA_BROKER_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaBrokerDeductibleRater::validate(const EmeaBrokerDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaBrokerDeductibleRater::rateSurchargeByAge(const EmeaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DEDUCTIBLE.SURCHARGEBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerDeductibleRater::rateBrokerageByClass(const EmeaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DEDUCTIBLE.BROKERAGEBYCLASS", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerDeductibleRater::rateCommissionByAge(const EmeaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DEDUCTIBLE.COMMISSIONBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerDeductibleRater::rateBrokerage(const EmeaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DEDUCTIBLE.BROKERAGE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerDeductibleRater::rateLoadingByRoute(const EmeaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DEDUCTIBLE.LOADINGBYROUTE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerDeductibleRater::rateExcessByAge(const EmeaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DEDUCTIBLE.EXCESSBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerDeductibleRater::rateExcessByRoute(const EmeaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DEDUCTIBLE.EXCESSBYROUTE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
