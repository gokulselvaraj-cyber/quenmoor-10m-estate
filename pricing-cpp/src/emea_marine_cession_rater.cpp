// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineCessionRater::EmeaMarineCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine cession");
    }
}

double EmeaMarineCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineCessionRater::baseRate(const EmeaMarineCessionInput& in) const {
    const double rate = lookup("EMEA_MARINE_CESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaMarineCessionRater::validate(const EmeaMarineCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaMarineCessionRater::rateBrokerageByClass(const EmeaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CESSION.BROKERAGEBYCLASS", 0.85);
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

double EmeaMarineCessionRater::rateBrokerageByRoute(const EmeaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CESSION.BROKERAGEBYROUTE", 1.00);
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

double EmeaMarineCessionRater::rateLoadingByAge(const EmeaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CESSION.LOADINGBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCessionRater::rateLoading(const EmeaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CESSION.LOADING", 0.95);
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

double EmeaMarineCessionRater::rateCommissionForTerm(const EmeaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CESSION.COMMISSIONFORTERM", 1.10);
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

double EmeaMarineCessionRater::rateLevy(const EmeaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CESSION.LEVY", 1.00);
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

double EmeaMarineCessionRater::rateDiscountByAge(const EmeaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CESSION.DISCOUNTBYAGE", 0.95);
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

double EmeaMarineCessionRater::rateSurchargeByAge(const EmeaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CESSION.SURCHARGEBYAGE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCessionRater::rateLoadingForTerm(const EmeaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CESSION.LOADINGFORTERM", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCessionRater::rateLoadingByRoute(const EmeaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CESSION.LOADINGBYROUTE", 0.85);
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

double EmeaMarineCessionRater::rateDiscountByClass(const EmeaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CESSION.DISCOUNTBYCLASS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCessionRater::rateDiscountForTerm(const EmeaMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CESSION.DISCOUNTFORTERM", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
