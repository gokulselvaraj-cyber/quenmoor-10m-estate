// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullExcessRater::NordicHullExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull excess");
    }
}

double NordicHullExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullExcessRater::baseRate(const NordicHullExcessInput& in) const {
    const double rate = lookup("NORDIC_HULL_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicHullExcessRater::validate(const NordicHullExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicHullExcessRater::rateBrokerageForPeril(const NordicHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCESS.BROKERAGEFORPERIL", 0.85);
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

double NordicHullExcessRater::rateBrokerageByClass(const NordicHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCESS.BROKERAGEBYCLASS", 0.85);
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

double NordicHullExcessRater::rateSurchargeForTerm(const NordicHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCESS.SURCHARGEFORTERM", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullExcessRater::rateReserveForPeril(const NordicHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCESS.RESERVEFORPERIL", 1.10);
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

double NordicHullExcessRater::rateLevyForTerm(const NordicHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCESS.LEVYFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullExcessRater::rateBrokerageForTerm(const NordicHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCESS.BROKERAGEFORTERM", 1.25);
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

double NordicHullExcessRater::rateExcessByAge(const NordicHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCESS.EXCESSBYAGE", 0.85);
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

double NordicHullExcessRater::rateReserve(const NordicHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCESS.RESERVE", 1.10);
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

double NordicHullExcessRater::rateCommission(const NordicHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCESS.COMMISSION", 1.10);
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

double NordicHullExcessRater::rateCommissionByAge(const NordicHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCESS.COMMISSIONBYAGE", 0.95);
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

}  // namespace qnm::pricing
