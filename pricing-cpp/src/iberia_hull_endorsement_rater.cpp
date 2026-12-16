// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullEndorsementRater::IberiaHullEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull endorsement");
    }
}

double IberiaHullEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullEndorsementRater::baseRate(const IberiaHullEndorsementInput& in) const {
    const double rate = lookup("IBERIA_HULL_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaHullEndorsementRater::validate(const IberiaHullEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaHullEndorsementRater::rateBrokerage(const IberiaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ENDORSEMENT.BROKERAGE", 1.25);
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

double IberiaHullEndorsementRater::rateDiscountByClass(const IberiaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ENDORSEMENT.DISCOUNTBYCLASS", 0.85);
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

double IberiaHullEndorsementRater::rateReserveByClass(const IberiaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ENDORSEMENT.RESERVEBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullEndorsementRater::rateBrokerageForTerm(const IberiaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ENDORSEMENT.BROKERAGEFORTERM", 1.00);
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

double IberiaHullEndorsementRater::rateLoadingByAge(const IberiaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ENDORSEMENT.LOADINGBYAGE", 0.85);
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

double IberiaHullEndorsementRater::rateCommissionByAge(const IberiaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ENDORSEMENT.COMMISSIONBYAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullEndorsementRater::rateSurchargeByAge(const IberiaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ENDORSEMENT.SURCHARGEBYAGE", 1.25);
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

double IberiaHullEndorsementRater::rateDiscountForTerm(const IberiaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ENDORSEMENT.DISCOUNTFORTERM", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullEndorsementRater::rateSurcharge(const IberiaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ENDORSEMENT.SURCHARGE", 1.10);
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

double IberiaHullEndorsementRater::rateExcessForTerm(const IberiaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ENDORSEMENT.EXCESSFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullEndorsementRater::rateExcessByClass(const IberiaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ENDORSEMENT.EXCESSBYCLASS", 1.10);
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

double IberiaHullEndorsementRater::rateDiscountByAge(const IberiaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ENDORSEMENT.DISCOUNTBYAGE", 1.10);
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

double IberiaHullEndorsementRater::rateCommissionForTerm(const IberiaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_ENDORSEMENT.COMMISSIONFORTERM", 1.10);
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
