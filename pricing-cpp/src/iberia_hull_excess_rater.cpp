// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullExcessRater::IberiaHullExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull excess");
    }
}

double IberiaHullExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullExcessRater::baseRate(const IberiaHullExcessInput& in) const {
    const double rate = lookup("IBERIA_HULL_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaHullExcessRater::validate(const IberiaHullExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaHullExcessRater::rateReserve(const IberiaHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCESS.RESERVE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExcessRater::rateLevyByClass(const IberiaHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCESS.LEVYBYCLASS", 0.85);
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

double IberiaHullExcessRater::rateSurchargeForPeril(const IberiaHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCESS.SURCHARGEFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExcessRater::rateLoadingByAge(const IberiaHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCESS.LOADINGBYAGE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExcessRater::rateExcessByAge(const IberiaHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCESS.EXCESSBYAGE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExcessRater::rateLoadingByRoute(const IberiaHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCESS.LOADINGBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExcessRater::rateSurcharge(const IberiaHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCESS.SURCHARGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExcessRater::rateExcessByClass(const IberiaHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCESS.EXCESSBYCLASS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExcessRater::rateDiscountByRoute(const IberiaHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCESS.DISCOUNTBYROUTE", 0.85);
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

double IberiaHullExcessRater::rateCommissionByClass(const IberiaHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCESS.COMMISSIONBYCLASS", 1.25);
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

double IberiaHullExcessRater::rateLoadingByClass(const IberiaHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCESS.LOADINGBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExcessRater::rateDiscountByClass(const IberiaHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCESS.DISCOUNTBYCLASS", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExcessRater::rateDiscountForTerm(const IberiaHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXCESS.DISCOUNTFORTERM", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
