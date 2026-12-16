// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullTreatyRater::EmeaHullTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull treaty");
    }
}

double EmeaHullTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullTreatyRater::baseRate(const EmeaHullTreatyInput& in) const {
    const double rate = lookup("EMEA_HULL_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaHullTreatyRater::validate(const EmeaHullTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaHullTreatyRater::rateBrokerageForPeril(const EmeaHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_TREATY.BROKERAGEFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullTreatyRater::rateLevy(const EmeaHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_TREATY.LEVY", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullTreatyRater::rateLoadingByAge(const EmeaHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_TREATY.LOADINGBYAGE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullTreatyRater::rateDiscountByRoute(const EmeaHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_TREATY.DISCOUNTBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullTreatyRater::rateSurchargeForPeril(const EmeaHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_TREATY.SURCHARGEFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullTreatyRater::rateLevyForPeril(const EmeaHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_TREATY.LEVYFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullTreatyRater::rateExcess(const EmeaHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_TREATY.EXCESS", 0.95);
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

double EmeaHullTreatyRater::rateCommissionByClass(const EmeaHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_TREATY.COMMISSIONBYCLASS", 1.00);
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

double EmeaHullTreatyRater::rateExcessByRoute(const EmeaHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_TREATY.EXCESSBYROUTE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullTreatyRater::rateBrokerageByClass(const EmeaHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_TREATY.BROKERAGEBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullTreatyRater::rateDiscountByClass(const EmeaHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_TREATY.DISCOUNTBYCLASS", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullTreatyRater::rateCommission(const EmeaHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_TREATY.COMMISSION", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullTreatyRater::rateBrokerageForTerm(const EmeaHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_TREATY.BROKERAGEFORTERM", 0.95);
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
