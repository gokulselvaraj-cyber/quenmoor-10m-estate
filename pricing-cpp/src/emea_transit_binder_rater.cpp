// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitBinderRater::EmeaTransitBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit binder");
    }
}

double EmeaTransitBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitBinderRater::baseRate(const EmeaTransitBinderInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_BINDER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaTransitBinderRater::validate(const EmeaTransitBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaTransitBinderRater::rateExcessForPeril(const EmeaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_BINDER.EXCESSFORPERIL", 0.95);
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

double EmeaTransitBinderRater::rateLoading(const EmeaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_BINDER.LOADING", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitBinderRater::rateBrokerageByRoute(const EmeaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_BINDER.BROKERAGEBYROUTE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitBinderRater::rateSurcharge(const EmeaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_BINDER.SURCHARGE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitBinderRater::rateDiscountByAge(const EmeaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_BINDER.DISCOUNTBYAGE", 0.95);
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

double EmeaTransitBinderRater::rateLoadingByClass(const EmeaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_BINDER.LOADINGBYCLASS", 0.85);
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

double EmeaTransitBinderRater::rateDiscountByClass(const EmeaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_BINDER.DISCOUNTBYCLASS", 1.00);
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

double EmeaTransitBinderRater::rateSurchargeByRoute(const EmeaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_BINDER.SURCHARGEBYROUTE", 1.10);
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

double EmeaTransitBinderRater::rateLevy(const EmeaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_BINDER.LEVY", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitBinderRater::rateExcessByAge(const EmeaTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_BINDER.EXCESSBYAGE", 1.25);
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

}  // namespace qnm::pricing
