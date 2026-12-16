// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceSlipRater::AmerReinsuranceSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance slip");
    }
}

double AmerReinsuranceSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceSlipRater::baseRate(const AmerReinsuranceSlipInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerReinsuranceSlipRater::validate(const AmerReinsuranceSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double AmerReinsuranceSlipRater::rateLoadingForPeril(const AmerReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SLIP.LOADINGFORPERIL", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSlipRater::rateCommissionByRoute(const AmerReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SLIP.COMMISSIONBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSlipRater::rateCommissionByAge(const AmerReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SLIP.COMMISSIONBYAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSlipRater::rateLoadingByClass(const AmerReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SLIP.LOADINGBYCLASS", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSlipRater::rateSurchargeForPeril(const AmerReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SLIP.SURCHARGEFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSlipRater::rateSurcharge(const AmerReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SLIP.SURCHARGE", 1.25);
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

double AmerReinsuranceSlipRater::rateExcessForTerm(const AmerReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SLIP.EXCESSFORTERM", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSlipRater::rateLoadingByAge(const AmerReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SLIP.LOADINGBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSlipRater::rateLevyByClass(const AmerReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SLIP.LEVYBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSlipRater::rateBrokerageByAge(const AmerReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SLIP.BROKERAGEBYAGE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
