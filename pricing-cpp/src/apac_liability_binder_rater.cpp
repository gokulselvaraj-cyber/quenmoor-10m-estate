// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityBinderRater::ApacLiabilityBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability binder");
    }
}

double ApacLiabilityBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityBinderRater::baseRate(const ApacLiabilityBinderInput& in) const {
    const double rate = lookup("APAC_LIABILITY_BINDER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacLiabilityBinderRater::validate(const ApacLiabilityBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacLiabilityBinderRater::rateCommissionForTerm(const ApacLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BINDER.COMMISSIONFORTERM", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityBinderRater::rateReserveByAge(const ApacLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BINDER.RESERVEBYAGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityBinderRater::rateBrokerageForTerm(const ApacLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BINDER.BROKERAGEFORTERM", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityBinderRater::rateSurchargeByClass(const ApacLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BINDER.SURCHARGEBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityBinderRater::rateLoadingForPeril(const ApacLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BINDER.LOADINGFORPERIL", 1.00);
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

double ApacLiabilityBinderRater::rateBrokerageByClass(const ApacLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BINDER.BROKERAGEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
