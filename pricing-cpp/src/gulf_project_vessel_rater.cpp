// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectVesselRater::GulfProjectVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project vessel");
    }
}

double GulfProjectVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectVesselRater::baseRate(const GulfProjectVesselInput& in) const {
    const double rate = lookup("GULF_PROJECT_VESSEL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfProjectVesselRater::validate(const GulfProjectVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double GulfProjectVesselRater::rateBrokerageByClass(const GulfProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_VESSEL.BROKERAGEBYCLASS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectVesselRater::rateLoading(const GulfProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_VESSEL.LOADING", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectVesselRater::rateExcess(const GulfProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_VESSEL.EXCESS", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectVesselRater::rateSurchargeForPeril(const GulfProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_VESSEL.SURCHARGEFORPERIL", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectVesselRater::rateBrokerage(const GulfProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_VESSEL.BROKERAGE", 1.10);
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

double GulfProjectVesselRater::rateCommissionByRoute(const GulfProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_VESSEL.COMMISSIONBYROUTE", 0.95);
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

}  // namespace qnm::pricing
