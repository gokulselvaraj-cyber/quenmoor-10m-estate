// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityBinderRater::EmeaLiabilityBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability binder");
    }
}

double EmeaLiabilityBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityBinderRater::baseRate(const EmeaLiabilityBinderInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaLiabilityBinderRater::validate(const EmeaLiabilityBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaLiabilityBinderRater::rateLevyByClass(const EmeaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BINDER.LEVYBYCLASS", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityBinderRater::rateBrokerageByRoute(const EmeaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BINDER.BROKERAGEBYROUTE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityBinderRater::rateCommissionForPeril(const EmeaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BINDER.COMMISSIONFORPERIL", 1.00);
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

double EmeaLiabilityBinderRater::rateBrokerageForTerm(const EmeaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BINDER.BROKERAGEFORTERM", 1.00);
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

double EmeaLiabilityBinderRater::rateSurchargeByClass(const EmeaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BINDER.SURCHARGEBYCLASS", 1.10);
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

double EmeaLiabilityBinderRater::rateSurchargeForTerm(const EmeaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BINDER.SURCHARGEFORTERM", 1.10);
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

double EmeaLiabilityBinderRater::rateDiscount(const EmeaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BINDER.DISCOUNT", 1.25);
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

double EmeaLiabilityBinderRater::rateLoadingByRoute(const EmeaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BINDER.LOADINGBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityBinderRater::rateExcessForPeril(const EmeaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BINDER.EXCESSFORPERIL", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityBinderRater::rateLoading(const EmeaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BINDER.LOADING", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityBinderRater::rateLoadingForTerm(const EmeaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BINDER.LOADINGFORTERM", 1.25);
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

double EmeaLiabilityBinderRater::rateCommissionForTerm(const EmeaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_BINDER.COMMISSIONFORTERM", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
