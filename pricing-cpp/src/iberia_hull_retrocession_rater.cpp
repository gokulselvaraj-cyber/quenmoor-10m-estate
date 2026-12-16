// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullRetrocessionRater::IberiaHullRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull retrocession");
    }
}

double IberiaHullRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullRetrocessionRater::baseRate(const IberiaHullRetrocessionInput& in) const {
    const double rate = lookup("IBERIA_HULL_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaHullRetrocessionRater::validate(const IberiaHullRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaHullRetrocessionRater::rateSurchargeByClass(const IberiaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RETROCESSION.SURCHARGEBYCLASS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRetrocessionRater::rateSurcharge(const IberiaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RETROCESSION.SURCHARGE", 1.10);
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

double IberiaHullRetrocessionRater::rateReserveByRoute(const IberiaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RETROCESSION.RESERVEBYROUTE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRetrocessionRater::rateLevyByClass(const IberiaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RETROCESSION.LEVYBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRetrocessionRater::rateCommissionForPeril(const IberiaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RETROCESSION.COMMISSIONFORPERIL", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRetrocessionRater::rateLoadingForTerm(const IberiaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RETROCESSION.LOADINGFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRetrocessionRater::rateDiscountForPeril(const IberiaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RETROCESSION.DISCOUNTFORPERIL", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRetrocessionRater::rateCommissionByAge(const IberiaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RETROCESSION.COMMISSIONBYAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRetrocessionRater::rateBrokerageByRoute(const IberiaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RETROCESSION.BROKERAGEBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRetrocessionRater::rateExcessByAge(const IberiaHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RETROCESSION.EXCESSBYAGE", 1.10);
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

}  // namespace qnm::pricing
