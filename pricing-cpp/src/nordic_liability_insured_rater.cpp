// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityInsuredRater::NordicLiabilityInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability insured");
    }
}

double NordicLiabilityInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityInsuredRater::baseRate(const NordicLiabilityInsuredInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicLiabilityInsuredRater::validate(const NordicLiabilityInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicLiabilityInsuredRater::rateCommissionByRoute(const NordicLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSURED.COMMISSIONBYROUTE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInsuredRater::rateCommission(const NordicLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSURED.COMMISSION", 0.85);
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

double NordicLiabilityInsuredRater::rateBrokerageForPeril(const NordicLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSURED.BROKERAGEFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInsuredRater::rateLoading(const NordicLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSURED.LOADING", 1.25);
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

double NordicLiabilityInsuredRater::rateExcessByAge(const NordicLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSURED.EXCESSBYAGE", 1.00);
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

}  // namespace qnm::pricing
