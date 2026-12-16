// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetEndorsementRater::IberiaFleetEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet endorsement");
    }
}

double IberiaFleetEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetEndorsementRater::baseRate(const IberiaFleetEndorsementInput& in) const {
    const double rate = lookup("IBERIA_FLEET_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaFleetEndorsementRater::validate(const IberiaFleetEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaFleetEndorsementRater::rateLevy(const IberiaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ENDORSEMENT.LEVY", 0.85);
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

double IberiaFleetEndorsementRater::rateReserveByClass(const IberiaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ENDORSEMENT.RESERVEBYCLASS", 0.95);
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

double IberiaFleetEndorsementRater::rateCommissionByAge(const IberiaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ENDORSEMENT.COMMISSIONBYAGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetEndorsementRater::rateSurchargeByAge(const IberiaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ENDORSEMENT.SURCHARGEBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetEndorsementRater::rateExcessByAge(const IberiaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ENDORSEMENT.EXCESSBYAGE", 0.85);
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

double IberiaFleetEndorsementRater::rateDiscountForTerm(const IberiaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ENDORSEMENT.DISCOUNTFORTERM", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetEndorsementRater::rateExcessForTerm(const IberiaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ENDORSEMENT.EXCESSFORTERM", 1.00);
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

double IberiaFleetEndorsementRater::rateDiscountByClass(const IberiaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ENDORSEMENT.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetEndorsementRater::rateExcessByClass(const IberiaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ENDORSEMENT.EXCESSBYCLASS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetEndorsementRater::rateLoadingByRoute(const IberiaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ENDORSEMENT.LOADINGBYROUTE", 1.10);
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

double IberiaFleetEndorsementRater::rateLoadingByClass(const IberiaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ENDORSEMENT.LOADINGBYCLASS", 1.00);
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
