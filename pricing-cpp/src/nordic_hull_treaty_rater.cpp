// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullTreatyRater::NordicHullTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull treaty");
    }
}

double NordicHullTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullTreatyRater::baseRate(const NordicHullTreatyInput& in) const {
    const double rate = lookup("NORDIC_HULL_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicHullTreatyRater::validate(const NordicHullTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double NordicHullTreatyRater::rateLoadingByRoute(const NordicHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TREATY.LOADINGBYROUTE", 0.95);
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

double NordicHullTreatyRater::rateBrokerageByClass(const NordicHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TREATY.BROKERAGEBYCLASS", 1.25);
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

double NordicHullTreatyRater::rateDiscountByRoute(const NordicHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TREATY.DISCOUNTBYROUTE", 0.95);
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

double NordicHullTreatyRater::rateBrokerage(const NordicHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TREATY.BROKERAGE", 0.95);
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

double NordicHullTreatyRater::rateLevy(const NordicHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TREATY.LEVY", 0.95);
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

double NordicHullTreatyRater::rateDiscountForPeril(const NordicHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TREATY.DISCOUNTFORPERIL", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullTreatyRater::rateExcessByRoute(const NordicHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TREATY.EXCESSBYROUTE", 1.00);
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

double NordicHullTreatyRater::rateCommissionForTerm(const NordicHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TREATY.COMMISSIONFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullTreatyRater::rateLoadingForPeril(const NordicHullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TREATY.LOADINGFORPERIL", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
