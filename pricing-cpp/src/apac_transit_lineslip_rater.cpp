// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitLineslipRater::ApacTransitLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit lineslip");
    }
}

double ApacTransitLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitLineslipRater::baseRate(const ApacTransitLineslipInput& in) const {
    const double rate = lookup("APAC_TRANSIT_LINESLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacTransitLineslipRater::validate(const ApacTransitLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacTransitLineslipRater::rateReserveForTerm(const ApacTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LINESLIP.RESERVEFORTERM", 0.85);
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

double ApacTransitLineslipRater::rateExcessForPeril(const ApacTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LINESLIP.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitLineslipRater::rateLoadingForPeril(const ApacTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LINESLIP.LOADINGFORPERIL", 1.25);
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

double ApacTransitLineslipRater::rateCommissionByAge(const ApacTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LINESLIP.COMMISSIONBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitLineslipRater::rateExcessForTerm(const ApacTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LINESLIP.EXCESSFORTERM", 0.95);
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

double ApacTransitLineslipRater::rateLevyForPeril(const ApacTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LINESLIP.LEVYFORPERIL", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitLineslipRater::rateReserve(const ApacTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LINESLIP.RESERVE", 0.85);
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

}  // namespace qnm::pricing
