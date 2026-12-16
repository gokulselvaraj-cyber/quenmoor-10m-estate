// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceLineslipRater::EmeaReinsuranceLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance lineslip");
    }
}

double EmeaReinsuranceLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceLineslipRater::baseRate(const EmeaReinsuranceLineslipInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceLineslipRater::validate(const EmeaReinsuranceLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaReinsuranceLineslipRater::rateLoadingForTerm(const EmeaReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LINESLIP.LOADINGFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLineslipRater::rateExcessForTerm(const EmeaReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LINESLIP.EXCESSFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLineslipRater::rateCommission(const EmeaReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LINESLIP.COMMISSION", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLineslipRater::rateReserve(const EmeaReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LINESLIP.RESERVE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLineslipRater::rateLevyByClass(const EmeaReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LINESLIP.LEVYBYCLASS", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLineslipRater::rateSurcharge(const EmeaReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LINESLIP.SURCHARGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLineslipRater::rateLoading(const EmeaReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LINESLIP.LOADING", 1.10);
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

}  // namespace qnm::pricing
