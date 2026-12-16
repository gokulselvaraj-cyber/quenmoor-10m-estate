// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceVesselRater::ReinsuranceVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance vessel");
    }
}

double ReinsuranceVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceVesselRater::baseRate(const ReinsuranceVesselInput& in) const {
    const double rate = lookup("REINSURANCE_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ReinsuranceVesselRater::validate(const ReinsuranceVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ReinsuranceVesselRater::rateExcessForPeril(const ReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VESSEL.EXCESSFORPERIL", 1.25);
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

double ReinsuranceVesselRater::rateBrokerageByClass(const ReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VESSEL.BROKERAGEBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceVesselRater::rateBrokerageByRoute(const ReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VESSEL.BROKERAGEBYROUTE", 1.00);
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

double ReinsuranceVesselRater::rateSurcharge(const ReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VESSEL.SURCHARGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceVesselRater::rateSurchargeByAge(const ReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VESSEL.SURCHARGEBYAGE", 1.00);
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

double ReinsuranceVesselRater::rateCommissionByAge(const ReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VESSEL.COMMISSIONBYAGE", 1.10);
    if (in.gross_amount > 1000) {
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
