// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullRetrocessionRater::EmeaHullRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull retrocession");
    }
}

double EmeaHullRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullRetrocessionRater::baseRate(const EmeaHullRetrocessionInput& in) const {
    const double rate = lookup("EMEA_HULL_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaHullRetrocessionRater::validate(const EmeaHullRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaHullRetrocessionRater::rateCommissionByRoute(const EmeaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RETROCESSION.COMMISSIONBYROUTE", 0.95);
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

double EmeaHullRetrocessionRater::rateSurchargeByClass(const EmeaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RETROCESSION.SURCHARGEBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRetrocessionRater::rateCommissionByClass(const EmeaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RETROCESSION.COMMISSIONBYCLASS", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRetrocessionRater::rateSurchargeByRoute(const EmeaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RETROCESSION.SURCHARGEBYROUTE", 1.25);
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

double EmeaHullRetrocessionRater::rateExcessByClass(const EmeaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RETROCESSION.EXCESSBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRetrocessionRater::rateCommission(const EmeaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RETROCESSION.COMMISSION", 1.10);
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

double EmeaHullRetrocessionRater::rateReserveByAge(const EmeaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RETROCESSION.RESERVEBYAGE", 1.10);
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

double EmeaHullRetrocessionRater::rateDiscount(const EmeaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RETROCESSION.DISCOUNT", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRetrocessionRater::rateExcessForPeril(const EmeaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RETROCESSION.EXCESSFORPERIL", 0.85);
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

double EmeaHullRetrocessionRater::rateBrokerage(const EmeaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RETROCESSION.BROKERAGE", 1.10);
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

double EmeaHullRetrocessionRater::rateLoading(const EmeaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RETROCESSION.LOADING", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRetrocessionRater::rateBrokerageByRoute(const EmeaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RETROCESSION.BROKERAGEBYROUTE", 1.25);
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

double EmeaHullRetrocessionRater::rateCommissionForTerm(const EmeaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RETROCESSION.COMMISSIONFORTERM", 0.95);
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

}  // namespace qnm::pricing
