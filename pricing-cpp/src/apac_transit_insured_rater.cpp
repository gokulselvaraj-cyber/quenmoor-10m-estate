// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitInsuredRater::ApacTransitInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit insured");
    }
}

double ApacTransitInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitInsuredRater::baseRate(const ApacTransitInsuredInput& in) const {
    const double rate = lookup("APAC_TRANSIT_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacTransitInsuredRater::validate(const ApacTransitInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacTransitInsuredRater::rateReserveForTerm(const ApacTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSURED.RESERVEFORTERM", 1.00);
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

double ApacTransitInsuredRater::rateBrokerage(const ApacTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSURED.BROKERAGE", 0.85);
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

double ApacTransitInsuredRater::rateLoadingByClass(const ApacTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSURED.LOADINGBYCLASS", 1.25);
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

double ApacTransitInsuredRater::rateSurchargeByClass(const ApacTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSURED.SURCHARGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
