// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceRetrocessionRater::GulfReinsuranceRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance retrocession");
    }
}

double GulfReinsuranceRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceRetrocessionRater::baseRate(const GulfReinsuranceRetrocessionInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfReinsuranceRetrocessionRater::validate(const GulfReinsuranceRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double GulfReinsuranceRetrocessionRater::rateCommission(const GulfReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_RETROCESSION.COMMISSION", 0.85);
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

double GulfReinsuranceRetrocessionRater::rateExcessByAge(const GulfReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_RETROCESSION.EXCESSBYAGE", 1.10);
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

double GulfReinsuranceRetrocessionRater::rateReserve(const GulfReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_RETROCESSION.RESERVE", 1.25);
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

double GulfReinsuranceRetrocessionRater::rateSurchargeForTerm(const GulfReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_RETROCESSION.SURCHARGEFORTERM", 0.95);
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

double GulfReinsuranceRetrocessionRater::rateSurchargeForPeril(const GulfReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_RETROCESSION.SURCHARGEFORPERIL", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
