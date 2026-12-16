// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullRetrocessionRater::AmerHullRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull retrocession");
    }
}

double AmerHullRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullRetrocessionRater::baseRate(const AmerHullRetrocessionInput& in) const {
    const double rate = lookup("AMER_HULL_RETROCESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerHullRetrocessionRater::validate(const AmerHullRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerHullRetrocessionRater::rateSurchargeByRoute(const AmerHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RETROCESSION.SURCHARGEBYROUTE", 1.10);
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

double AmerHullRetrocessionRater::rateCommissionForTerm(const AmerHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RETROCESSION.COMMISSIONFORTERM", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullRetrocessionRater::rateCommissionByRoute(const AmerHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RETROCESSION.COMMISSIONBYROUTE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullRetrocessionRater::rateBrokerageByRoute(const AmerHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RETROCESSION.BROKERAGEBYROUTE", 0.95);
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

double AmerHullRetrocessionRater::rateExcessByRoute(const AmerHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RETROCESSION.EXCESSBYROUTE", 1.00);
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

double AmerHullRetrocessionRater::rateDiscountForPeril(const AmerHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RETROCESSION.DISCOUNTFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullRetrocessionRater::rateExcessForTerm(const AmerHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RETROCESSION.EXCESSFORTERM", 0.85);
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

double AmerHullRetrocessionRater::rateReserveForPeril(const AmerHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RETROCESSION.RESERVEFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullRetrocessionRater::rateSurchargeForTerm(const AmerHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RETROCESSION.SURCHARGEFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
