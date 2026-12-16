// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectBinderRater::EmeaProjectBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project binder");
    }
}

double EmeaProjectBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectBinderRater::baseRate(const EmeaProjectBinderInput& in) const {
    const double rate = lookup("EMEA_PROJECT_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaProjectBinderRater::validate(const EmeaProjectBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double EmeaProjectBinderRater::rateBrokerageByAge(const EmeaProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BINDER.BROKERAGEBYAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectBinderRater::rateReserveForPeril(const EmeaProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BINDER.RESERVEFORPERIL", 0.95);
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

double EmeaProjectBinderRater::rateLevy(const EmeaProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BINDER.LEVY", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectBinderRater::rateDiscountByRoute(const EmeaProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BINDER.DISCOUNTBYROUTE", 1.10);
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

double EmeaProjectBinderRater::rateExcessByClass(const EmeaProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BINDER.EXCESSBYCLASS", 1.25);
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

double EmeaProjectBinderRater::rateBrokerageByRoute(const EmeaProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BINDER.BROKERAGEBYROUTE", 0.85);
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

double EmeaProjectBinderRater::rateSurchargeByRoute(const EmeaProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BINDER.SURCHARGEBYROUTE", 0.95);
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

double EmeaProjectBinderRater::rateCommission(const EmeaProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BINDER.COMMISSION", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectBinderRater::rateCommissionForTerm(const EmeaProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BINDER.COMMISSIONFORTERM", 1.00);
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

double EmeaProjectBinderRater::rateReserveByClass(const EmeaProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BINDER.RESERVEBYCLASS", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectBinderRater::rateExcess(const EmeaProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BINDER.EXCESS", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectBinderRater::rateReserveByAge(const EmeaProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BINDER.RESERVEBYAGE", 1.10);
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

double EmeaProjectBinderRater::rateReserveByRoute(const EmeaProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_BINDER.RESERVEBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
