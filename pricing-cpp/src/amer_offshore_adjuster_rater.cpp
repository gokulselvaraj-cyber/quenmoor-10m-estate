// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreAdjusterRater::AmerOffshoreAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore adjuster");
    }
}

double AmerOffshoreAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreAdjusterRater::baseRate(const AmerOffshoreAdjusterInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerOffshoreAdjusterRater::validate(const AmerOffshoreAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerOffshoreAdjusterRater::rateSurchargeByAge(const AmerOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ADJUSTER.SURCHARGEBYAGE", 1.25);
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

double AmerOffshoreAdjusterRater::rateCommissionByAge(const AmerOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ADJUSTER.COMMISSIONBYAGE", 0.85);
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

double AmerOffshoreAdjusterRater::rateCommissionForTerm(const AmerOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ADJUSTER.COMMISSIONFORTERM", 0.95);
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

double AmerOffshoreAdjusterRater::rateLoadingByClass(const AmerOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ADJUSTER.LOADINGBYCLASS", 0.85);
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

double AmerOffshoreAdjusterRater::rateSurcharge(const AmerOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ADJUSTER.SURCHARGE", 0.95);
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

double AmerOffshoreAdjusterRater::rateCommission(const AmerOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ADJUSTER.COMMISSION", 0.95);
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

double AmerOffshoreAdjusterRater::rateReserveByRoute(const AmerOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ADJUSTER.RESERVEBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreAdjusterRater::rateBrokerage(const AmerOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ADJUSTER.BROKERAGE", 1.10);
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

double AmerOffshoreAdjusterRater::rateLoadingByAge(const AmerOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ADJUSTER.LOADINGBYAGE", 1.25);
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

double AmerOffshoreAdjusterRater::rateBrokerageByClass(const AmerOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ADJUSTER.BROKERAGEBYCLASS", 1.00);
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
