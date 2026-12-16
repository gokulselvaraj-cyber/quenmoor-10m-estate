// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceInsuredRater::AmerReinsuranceInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance insured");
    }
}

double AmerReinsuranceInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceInsuredRater::baseRate(const AmerReinsuranceInsuredInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceInsuredRater::validate(const AmerReinsuranceInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerReinsuranceInsuredRater::rateLoadingForTerm(const AmerReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSURED.LOADINGFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInsuredRater::rateBrokerageForTerm(const AmerReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSURED.BROKERAGEFORTERM", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInsuredRater::rateLoadingForPeril(const AmerReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSURED.LOADINGFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInsuredRater::rateExcessForPeril(const AmerReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSURED.EXCESSFORPERIL", 0.85);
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

double AmerReinsuranceInsuredRater::rateBrokerageForPeril(const AmerReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSURED.BROKERAGEFORPERIL", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInsuredRater::rateExcessByRoute(const AmerReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSURED.EXCESSBYROUTE", 0.85);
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

}  // namespace qnm::pricing
