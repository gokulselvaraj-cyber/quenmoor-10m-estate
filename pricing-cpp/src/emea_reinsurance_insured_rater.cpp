// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceInsuredRater::EmeaReinsuranceInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance insured");
    }
}

double EmeaReinsuranceInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceInsuredRater::baseRate(const EmeaReinsuranceInsuredInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceInsuredRater::validate(const EmeaReinsuranceInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaReinsuranceInsuredRater::rateLevyByAge(const EmeaReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSURED.LEVYBYAGE", 1.25);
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

double EmeaReinsuranceInsuredRater::rateBrokerageByClass(const EmeaReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSURED.BROKERAGEBYCLASS", 0.85);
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

double EmeaReinsuranceInsuredRater::rateLevyForPeril(const EmeaReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSURED.LEVYFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceInsuredRater::rateReserveByRoute(const EmeaReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSURED.RESERVEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
