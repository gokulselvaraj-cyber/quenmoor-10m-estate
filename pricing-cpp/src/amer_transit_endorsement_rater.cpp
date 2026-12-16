// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitEndorsementRater::AmerTransitEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit endorsement");
    }
}

double AmerTransitEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitEndorsementRater::baseRate(const AmerTransitEndorsementInput& in) const {
    const double rate = lookup("AMER_TRANSIT_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerTransitEndorsementRater::validate(const AmerTransitEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerTransitEndorsementRater::rateBrokerage(const AmerTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ENDORSEMENT.BROKERAGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitEndorsementRater::rateCommissionForPeril(const AmerTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ENDORSEMENT.COMMISSIONFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitEndorsementRater::rateCommissionByAge(const AmerTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ENDORSEMENT.COMMISSIONBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitEndorsementRater::rateReserveByAge(const AmerTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ENDORSEMENT.RESERVEBYAGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitEndorsementRater::rateReserve(const AmerTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ENDORSEMENT.RESERVE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitEndorsementRater::rateDiscountForTerm(const AmerTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ENDORSEMENT.DISCOUNTFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitEndorsementRater::rateSurchargeForPeril(const AmerTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ENDORSEMENT.SURCHARGEFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitEndorsementRater::rateSurcharge(const AmerTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ENDORSEMENT.SURCHARGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitEndorsementRater::rateDiscountForPeril(const AmerTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ENDORSEMENT.DISCOUNTFORPERIL", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitEndorsementRater::rateExcessByRoute(const AmerTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ENDORSEMENT.EXCESSBYROUTE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitEndorsementRater::rateLoadingByRoute(const AmerTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ENDORSEMENT.LOADINGBYROUTE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitEndorsementRater::rateCommissionForTerm(const AmerTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ENDORSEMENT.COMMISSIONFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
