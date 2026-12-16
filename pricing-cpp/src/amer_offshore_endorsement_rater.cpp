// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreEndorsementRater::AmerOffshoreEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore endorsement");
    }
}

double AmerOffshoreEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreEndorsementRater::baseRate(const AmerOffshoreEndorsementInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerOffshoreEndorsementRater::validate(const AmerOffshoreEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerOffshoreEndorsementRater::rateDiscountByRoute(const AmerOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ENDORSEMENT.DISCOUNTBYROUTE", 1.00);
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

double AmerOffshoreEndorsementRater::rateExcessForTerm(const AmerOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ENDORSEMENT.EXCESSFORTERM", 1.00);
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

double AmerOffshoreEndorsementRater::rateExcessByRoute(const AmerOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ENDORSEMENT.EXCESSBYROUTE", 1.25);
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

double AmerOffshoreEndorsementRater::rateReserveByRoute(const AmerOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ENDORSEMENT.RESERVEBYROUTE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreEndorsementRater::rateDiscountByClass(const AmerOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ENDORSEMENT.DISCOUNTBYCLASS", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreEndorsementRater::rateLevyByClass(const AmerOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ENDORSEMENT.LEVYBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreEndorsementRater::rateSurcharge(const AmerOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ENDORSEMENT.SURCHARGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreEndorsementRater::rateLevyForTerm(const AmerOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ENDORSEMENT.LEVYFORTERM", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreEndorsementRater::rateLoading(const AmerOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ENDORSEMENT.LOADING", 1.00);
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

double AmerOffshoreEndorsementRater::rateReserveByClass(const AmerOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ENDORSEMENT.RESERVEBYCLASS", 1.25);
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

double AmerOffshoreEndorsementRater::rateBrokerageByRoute(const AmerOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ENDORSEMENT.BROKERAGEBYROUTE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
