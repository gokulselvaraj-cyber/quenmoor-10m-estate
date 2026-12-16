// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitRetrocessionRater::GulfTransitRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit retrocession");
    }
}

double GulfTransitRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitRetrocessionRater::baseRate(const GulfTransitRetrocessionInput& in) const {
    const double rate = lookup("GULF_TRANSIT_RETROCESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfTransitRetrocessionRater::validate(const GulfTransitRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfTransitRetrocessionRater::rateBrokerageForPeril(const GulfTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RETROCESSION.BROKERAGEFORPERIL", 1.10);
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

double GulfTransitRetrocessionRater::rateLevyByRoute(const GulfTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RETROCESSION.LEVYBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitRetrocessionRater::rateReserveByAge(const GulfTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RETROCESSION.RESERVEBYAGE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitRetrocessionRater::rateSurchargeForTerm(const GulfTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RETROCESSION.SURCHARGEFORTERM", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitRetrocessionRater::rateLoadingByAge(const GulfTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RETROCESSION.LOADINGBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
