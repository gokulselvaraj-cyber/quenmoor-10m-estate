// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityBordereauRater::GulfLiabilityBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability bordereau");
    }
}

double GulfLiabilityBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityBordereauRater::baseRate(const GulfLiabilityBordereauInput& in) const {
    const double rate = lookup("GULF_LIABILITY_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfLiabilityBordereauRater::validate(const GulfLiabilityBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double GulfLiabilityBordereauRater::rateCommissionForPeril(const GulfLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_BORDEREAU.COMMISSIONFORPERIL", 1.25);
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

double GulfLiabilityBordereauRater::rateExcessForTerm(const GulfLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_BORDEREAU.EXCESSFORTERM", 1.00);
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

double GulfLiabilityBordereauRater::rateSurchargeForTerm(const GulfLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_BORDEREAU.SURCHARGEFORTERM", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityBordereauRater::rateCommissionForTerm(const GulfLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_BORDEREAU.COMMISSIONFORTERM", 0.95);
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

double GulfLiabilityBordereauRater::rateSurchargeByRoute(const GulfLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_BORDEREAU.SURCHARGEBYROUTE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
