// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullPerilRater::AmerHullPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull peril");
    }
}

double AmerHullPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullPerilRater::baseRate(const AmerHullPerilInput& in) const {
    const double rate = lookup("AMER_HULL_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerHullPerilRater::validate(const AmerHullPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerHullPerilRater::rateLoadingByClass(const AmerHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PERIL.LOADINGBYCLASS", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPerilRater::rateLoadingForTerm(const AmerHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PERIL.LOADINGFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPerilRater::rateCommissionByClass(const AmerHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PERIL.COMMISSIONBYCLASS", 1.25);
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

double AmerHullPerilRater::rateLoadingForPeril(const AmerHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PERIL.LOADINGFORPERIL", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullPerilRater::rateSurchargeForTerm(const AmerHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_PERIL.SURCHARGEFORTERM", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
