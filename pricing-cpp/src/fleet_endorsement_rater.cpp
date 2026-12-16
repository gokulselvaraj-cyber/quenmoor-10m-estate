// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetEndorsementRater::FleetEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet endorsement");
    }
}

double FleetEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetEndorsementRater::baseRate(const FleetEndorsementInput& in) const {
    const double rate = lookup("FLEET_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> FleetEndorsementRater::validate(const FleetEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double FleetEndorsementRater::rateLoadingForTerm(const FleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ENDORSEMENT.LOADINGFORTERM", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetEndorsementRater::rateBrokerageForPeril(const FleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ENDORSEMENT.BROKERAGEFORPERIL", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetEndorsementRater::rateSurcharge(const FleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ENDORSEMENT.SURCHARGE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetEndorsementRater::rateExcessForPeril(const FleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ENDORSEMENT.EXCESSFORPERIL", 1.00);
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

double FleetEndorsementRater::rateCommissionForTerm(const FleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ENDORSEMENT.COMMISSIONFORTERM", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetEndorsementRater::rateLevyByRoute(const FleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ENDORSEMENT.LEVYBYROUTE", 0.85);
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

double FleetEndorsementRater::rateSurchargeByAge(const FleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ENDORSEMENT.SURCHARGEBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetEndorsementRater::rateLevyForPeril(const FleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ENDORSEMENT.LEVYFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetEndorsementRater::rateLoadingByAge(const FleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ENDORSEMENT.LOADINGBYAGE", 1.25);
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

double FleetEndorsementRater::rateLevyForTerm(const FleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ENDORSEMENT.LEVYFORTERM", 0.95);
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

double FleetEndorsementRater::rateSurchargeByClass(const FleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ENDORSEMENT.SURCHARGEBYCLASS", 1.10);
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

double FleetEndorsementRater::rateDiscountByAge(const FleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ENDORSEMENT.DISCOUNTBYAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
